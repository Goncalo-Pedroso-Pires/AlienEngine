#include <iostream>
#include <imgui.h>
#include "Core/Engine.h"

int main() {
    const auto info = Alien::GetEngineInfo();
    std::cout << "[AlienEditor] Linked " << info.name
              << " v" << info.majorVersion << "." << info.minorVersion
              << " | ImGui " << IMGUI_VERSION << "\n";
    return 0;
}
