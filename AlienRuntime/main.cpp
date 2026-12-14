#include <iostream>
#include "Core/Engine.h"

int main() {
    const auto info = Alien::GetEngineInfo();
    std::cout << "[AlienRuntime] Linked " << info.name
              << " v" << info.majorVersion << "." << info.minorVersion << "\n";
    return 0;
}
