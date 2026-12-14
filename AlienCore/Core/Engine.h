#pragma once

namespace Alien {

struct EngineInfo {
    const char* name;
    int majorVersion;
    int minorVersion;
};

EngineInfo GetEngineInfo();

} // namespace Alien
