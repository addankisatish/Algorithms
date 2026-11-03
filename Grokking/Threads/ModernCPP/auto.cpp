#include <iostream>
#include <string>

std::string makeProductName() {
    return "Mechanical Keyboard";   // returns an rvalue
}

int main() {
    std::string existing = "USB Cable";

    auto&& a = existing;            // existing is an lvalue, so a is std::string&
    auto&& b = makeProductName();   // rvalue, so b is std::string&& bound to the temporary

    a += " (sale)";
    std::cout << "a: " << a << std::endl;
    std::cout << "b: " << b << std::endl;
    std::cout << "existing: " << existing << std::endl;
    return 0;
}

// a: USB Cable (sale)
// b: Mechanical Keyboard
// existing: USB Cable (sale)