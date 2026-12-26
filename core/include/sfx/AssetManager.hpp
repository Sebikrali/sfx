#pragma once

#include "pch.h"

class AssetManager {
    public:
        static std::span<uint8_t> getShader(std::string_view name);
        static std::span<uint8_t> getFont(std::string_view name);
};

