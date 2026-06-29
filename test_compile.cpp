#include <iostream>
#include <optional>

int main() {
    // std::optional is a C++17 feature
    std::optional<int> value = 42;
    if (value.has_value()) {
        std::cout << "C++17 works! Value: " << value.value() << std::endl;
    }
    return 0;
}