#include "ConsoleApplication.hpp"
#include <iostream>

// Передаёт управление консоли и связывает её с системными потоками.
int main(int argc, char** argv) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    return shop::ui::runProgram(arguments, std::cin, std::cout, std::cerr);
}
