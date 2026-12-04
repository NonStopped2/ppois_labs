#include "Console.hpp"

#include <iostream>

// Передаёт управление консоли и связывает её с системными потоками.
int main() {
    lab4::runConsole(std::cin, std::cout);
}
