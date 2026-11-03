// =============================================================================
//  CONSISTENT HASHING  (C++17)
// =============================================================================
//
//  WHY IS CONSISTENT HASHING NEEDED?
//  ---------------------------------
//  Imagine a distributed cache or database spread over N servers. For every
//  key we must decide which server owns it. The naive approach is:
//
//        server = hash(key) % N
//
//  This works until N changes (a server crashes, or you add one to handle
//  more load). Because N is in the formula, almost EVERY key suddenly maps
//  to a different server. Going from 4 to 5 servers remaps roughly 80% of the
//  keys. In a cache, that means a wave of cache misses hitting your database
//  (a "thundering herd"); in a database, it means massive data migration.
//
//  Consistent hashing fixes this. Instead of "hash % N", both servers and keys
//  are hashed onto the same circular space (the "ring"). A key belongs to the
//  first server found walking clockwise from the key's position. When a
//  server is added or removed, only the keys in the slice of the ring next to
//  it move: roughly 1/N of all keys instead of nearly all of them.
//
//  Result: adding/removing nodes causes minimal data movement, which gives
//  us scalability and fault tolerance. Used by DynamoDB, Cassandra, Memcached
//  clients, CDNs, load balancers, etc.
//
//  VIRTUAL NODES
//  -------------
//  If each server gets just ONE point on the ring, the arcs between points are
//  uneven, so some servers own far more keys than others. To fix this, each
//  physical server is placed on the ring many times ("virtual nodes"), with
//  names like "server-A#0", "server-A#1", ... The many small arcs average out,
//  giving an even load. Virtual nodes also mean that when a server leaves, its
//  load is spread across ALL remaining servers, not dumped on one neighbour.
//
//  Build: g++ -std=c++17 -O2 -Wall -Wextra consistent_hashing.cpp -o consistent_hashing
//  Run:   ./consistent_hashing
// =============================================================================

#include <algorithm>      // std::min
#include <cstdint>        // std::uint64_t
#include <iomanip>        // std::setw, std::setprecision (pretty printing)
#include <iostream>
#include <map>            // std::map: sorted container, our "ring"
#include <set>
#include <stdexcept>      // std::runtime_error
#include <string>
#include <unordered_map>
#include <vector>

// -----------------------------------------------------------------------------
//  ConsistentHashRing
//
//  The ring is a sorted map:   hash position (0 .. 2^64-1)  ->  physical node
//
//  Because std::map keeps keys sorted, "find the next position clockwise" is
//  simply lower_bound(), an O(log M) lookup where M = total virtual nodes.
//  The ring is circular: if we run off the end of the map, we wrap to begin().
// -----------------------------------------------------------------------------
class ConsistentHashRing {
public:
    // `virtualNodes` = how many points each physical server gets on the ring.
    // Higher -> more even distribution, but more memory and slower add/remove.
    // 100-200 is a common choice in practice.
    explicit ConsistentHashRing(std::size_t virtualNodes = 150)
        : vnodes_(virtualNodes) {}

    // -------------------------------------------------------------------------
    //  addNode: put a physical server on the ring.
    //
    //  We create `vnodes_` virtual nodes by hashing "<name>#0", "<name>#1", ...
    //  Each hash becomes a point on the ring that maps back to the real server.
    //  Keys that previously belonged to the next clockwise point now belong to
    //  the new points that land just before them, so only those keys move.
    // -------------------------------------------------------------------------
    void addNode(const std::string& node) {
        if (nodes_.count(node)) return;   // already present, nothing to do
        nodes_.insert(node);

        for (std::size_t i = 0; i < vnodes_; ++i) {
            // Unique label per virtual node, so each hashes to a different spot.
            std::uint64_t position = hash(node + "#" + std::to_string(i));
            ring_[position] = node;       // point on ring -> owning server
        }
    }

    // -------------------------------------------------------------------------
    //  removeNode: take a server off the ring (crash, decommission, ...).
    //
    //  We recompute the same virtual-node hashes and erase them. Keys that
    //  belonged to this server now fall through to the next clockwise point,
    //  which belongs to some other server. Only this server's keys move.
    // -------------------------------------------------------------------------
    void removeNode(const std::string& node) {
        if (!nodes_.erase(node)) return;  // unknown node, nothing to do

        for (std::size_t i = 0; i < vnodes_; ++i) {
            auto it = ring_.find(hash(node + "#" + std::to_string(i)));

            // Extra safety: in the (very unlikely) event two different virtual
            // nodes hashed to the same position, only erase if it is ours.
            if (it != ring_.end() && it->second == node) {
                ring_.erase(it);
            }
        }
    }

    // -------------------------------------------------------------------------
    //  getNode: which server owns `key`?
    //
    //  1. Hash the key to get its position on the ring.
    //  2. Walk clockwise to the first virtual node at or after that position.
    //     lower_bound() gives exactly that: the first entry >= the hash.
    //  3. If we passed the largest position, wrap around to the smallest.
    // -------------------------------------------------------------------------
    const std::string& getNode(const std::string& key) const {
        if (ring_.empty()) throw std::runtime_error("ring is empty");

        auto it = ring_.lower_bound(hash(key));   // first point >= hash(key)
        if (it == ring_.end()) {
            it = ring_.begin();                   // wrap around the circle
        }
        return it->second;                        // the physical server
    }

    // -------------------------------------------------------------------------
    //  getNodes: return up to `n` DISTINCT servers for `key` (for replication).
    //
    //  Data stores keep several copies of each key for fault tolerance. The
    //  usual scheme: the first owner is the primary, and the next distinct
    //  servers clockwise hold the replicas. We must skip virtual nodes that
    //  belong to a server we already picked, otherwise all "replicas" could
    //  land on the same machine.
    // -------------------------------------------------------------------------
    std::vector<std::string> getNodes(const std::string& key, std::size_t n) const {
        std::vector<std::string> result;
        if (ring_.empty()) return result;

        n = std::min(n, nodes_.size());           // cannot exceed server count

        std::set<std::string> seen;               // servers already chosen
        auto it = ring_.lower_bound(hash(key));   // start at the key's position

        // Walk clockwise at most one full lap around the ring.
        for (std::size_t steps = 0; steps < ring_.size() && result.size() < n; ++steps) {
            if (it == ring_.end()) it = ring_.begin();   // wrap around

            // insert().second is true only if the server was NOT seen before.
            if (seen.insert(it->second).second) {
                result.push_back(it->second);
            }
            ++it;
        }
        return result;
    }

    std::size_t nodeCount() const { return nodes_.size(); }  // physical servers
    std::size_t ringSize()  const { return ring_.size(); }   // virtual nodes

private:
    // -------------------------------------------------------------------------
    //  hash: map a string to a 64-bit position on the ring.
    //
    //  Step 1: FNV-1a, a simple, fast hash. It XORs in each byte, then
    //          multiplies by a prime.
    //  Step 2: splitmix64 finalizer. FNV-1a on very similar strings
    //          ("node#1", "node#2") produces clustered outputs, which would
    //          hurt balance. The finalizer scrambles the bits so nearby inputs
    //          land far apart on the ring.
    //
    //  Note: std::hash is NOT used because its output is unspecified and may
    //  differ between compilers/machines. A distributed system needs every
    //  client to compute the SAME position for the same key.
    // -------------------------------------------------------------------------
    static std::uint64_t hash(const std::string& s) {
        std::uint64_t h = 14695981039346656037ULL;   // FNV offset basis
        for (unsigned char c : s) {
            h ^= c;                                  // mix in the byte
            h *= 1099511628211ULL;                   // FNV prime
        }
        // splitmix64 finalizer: spread the bits evenly.
        h ^= h >> 30; h *= 0xbf58476d1ce4e5b9ULL;
        h ^= h >> 27; h *= 0x94d049bb133111ebULL;
        h ^= h >> 31;
        return h;
    }

    std::size_t vnodes_;                              // virtual nodes per server
    std::map<std::uint64_t, std::string> ring_;       // position -> physical server
    std::set<std::string> nodes_;                     // set of physical servers
};

// =============================================================================
//  Demo helpers
// =============================================================================

// Record which server owns each key, so we can compare before/after a change.
static std::unordered_map<std::string, std::string>
assignAll(const ConsistentHashRing& ring, const std::vector<std::string>& keys) {
    std::unordered_map<std::string, std::string> m;
    for (const auto& k : keys) m[k] = ring.getNode(k);
    return m;
}

// Show how many keys each server holds (checks that load is balanced).
static void printDistribution(const ConsistentHashRing& ring,
                              const std::vector<std::string>& keys,
                              const std::string& title) {
    std::map<std::string, int> counts;
    for (const auto& k : keys) ++counts[ring.getNode(k)];

    std::cout << title << "\n";
    for (const auto& [node, c] : counts) {
        std::cout << "  " << std::left << std::setw(10) << node << std::right
                  << std::setw(7) << c << "  ("
                  << std::fixed << std::setprecision(1)
                  << 100.0 * c / keys.size() << "%)\n";
    }
}

// Percentage of keys whose owner differs between two snapshots.
// This is the number consistent hashing is designed to keep small.
static double movedPercent(const std::unordered_map<std::string, std::string>& a,
                           const std::unordered_map<std::string, std::string>& b) {
    std::size_t moved = 0;
    for (const auto& [k, v] : a) {
        if (b.at(k) != v) ++moved;
    }
    return 100.0 * moved / a.size();
}

// =============================================================================
//  main: demonstrate distribution, minimal key movement, and replication.
// =============================================================================
int main() {
    ConsistentHashRing ring(150);   // 150 virtual nodes per server

    // Start with four servers.
    for (const char* n : {"server-A", "server-B", "server-C", "server-D"})
        ring.addNode(n);

    // Create 100,000 sample keys to test with.
    std::vector<std::string> keys;
    for (int i = 0; i < 100000; ++i) keys.push_back("key-" + std::to_string(i));

    std::cout << "Nodes: " << ring.nodeCount()
              << ", ring points: " << ring.ringSize() << "\n\n";

    // Ideal: each of 4 servers holds ~25% of the keys.
    printDistribution(ring, keys, "Distribution with 4 nodes:");
    auto before = assignAll(ring, keys);

    // --- Scale out: add a fifth server. -------------------------------------
    // Ideal: ~1/5 = 20% of keys move, all of them ONTO the new server.
    // (With hash % N, about 80% would move.)
    ring.addNode("server-E");
    auto afterAdd = assignAll(ring, keys);
    std::cout << "\nAdded server-E -> " << movedPercent(before, afterAdd)
              << "% of keys moved (ideal ~20%)\n";
    printDistribution(ring, keys, "Distribution with 5 nodes:");

    // --- Failure / scale in: remove a server. -------------------------------
    // Ideal: only the removed server's keys (~20%) move, and they are spread
    // across all remaining servers thanks to virtual nodes.
    ring.removeNode("server-B");
    auto afterRemove = assignAll(ring, keys);
    std::cout << "\nRemoved server-B -> " << movedPercent(afterAdd, afterRemove)
              << "% of keys moved (ideal ~20%)\n";
    printDistribution(ring, keys, "Distribution with 4 nodes:");

    // --- Replication: 3 distinct servers hold copies of this key. -----------
    std::cout << "\nReplicas for \"user:42\": ";
    for (const auto& n : ring.getNodes("user:42", 3)) std::cout << n << " ";
    std::cout << "\n";

    return 0;
}