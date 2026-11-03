// auto does NOT copy are top-level const and reference qualifiers

#include <iostream>
#include <string>

int main() {
    const std::string customerName = "Akira";
    auto copy = customerName;   // deduced as std::string, NOT const std::string

    copy = "Priya";   // legal: copy is a plain std::string
    std::cout << "Original: " << customerName << std::endl;
    std::cout << "Copy: " << copy << std::endl;
    return 0;
}

/* 
 *****
std::string& getCustomerName();   // returns a reference

int main() {
    auto name = getCustomerName();   // deduced as std::string (not std::string&)
    // name is a fresh copy. Modifying it does not affect the original.
    return 0;
}
**********/
