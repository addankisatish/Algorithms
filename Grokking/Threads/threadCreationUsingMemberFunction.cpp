#include <iostream>
#include <thread>
#include <string>

// The second argument, &resizer, becomes the this pointer inside resize. 
// Anything after that is forwarded as the method's regular arguments. 
// You can also pass the object itself instead of a pointer, and the thread will operate on a copy.
class ImageResizer {
public:
    void resize(const std::string& file) {
        std::cout << "Resizing " << file << std::endl;
    }
};

int main() {
    ImageResizer resizer;
    std::thread t(&ImageResizer::resize, &resizer, "product-42.jpg");
    t.join();
    return 0;
}