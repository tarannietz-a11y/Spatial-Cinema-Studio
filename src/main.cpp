#include "scs/core/project.hpp"

#include <iostream>

int main() {
    std::cout << "Spatial Cinema Studio " << scs::core::version() << '\n';
    std::cout << "Core scaffold is ready. Audio engine implementation is next.\n";
    return 0;
}
