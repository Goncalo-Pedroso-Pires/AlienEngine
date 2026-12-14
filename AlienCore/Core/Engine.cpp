#include "Core/Engine.h"

namespace Alien {

EngineInfo GetEngineInfo() {
    return EngineInfo{
        .name = "AlienEngine",
        .majorVersion = 0,
        .minorVersion = 1
    };
}

} // namespace Alien
