#pragma once
#include <memory>
#include <string>
#include <optional>
#include <functional>
#include <vector>
#include <queue>
#include <cstdint>
#include <stdexcept>
#include <raylib.h>

namespace zappy::core {
    using Position = Vector3;
    using Size = Vector2;
    using PlayerId = std::uint32_t;
    using EggId = std::uint32_t;
    using TeamName = std::string;
    
    enum Direction : std::uint8_t {
        North = 1,
        East = 2,
        South = 3,
        West = 4
    };
    
    enum ResourceType : std::uint8_t {
        Food = 0,
        Linemate = 1,
        Deraumere = 2,
        Sibur = 3,
        Mendiane = 4,
        Phiras = 5,
        Thystame = 6
    };
    
    constexpr float CELL_SIZE = 1.0f;
}