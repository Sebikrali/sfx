#include "sfx/AssetManager.hpp"

#include "../assets/shaders/basic.vert.h"
#include "../assets/shaders/basic.frag.h"
#include "../assets/shaders/default.vert.h"
#include "../assets/shaders/default.frag.h"
#include "../assets/shaders/lighting.vert.h"
#include "../assets/shaders/lighting.frag.h"
#include "../assets/shaders/text.frag.h"
#include "../assets/shaders/texture.frag.h"
#include "../assets/shaders/texture.vert.h"
#include "../assets/shaders/text.vert.h"
#include "../assets/shaders/universal.frag.h"
#include "../assets/shaders/universal.vert.h"

#include "../assets/fonts/arial.ttf.h"

std::span<uint8_t> AssetManager::getShader(std::string_view name) {
    if (name == "basic.vert") {
        return { basic_vert, basic_vert_len };
    } else if (name == "basic.frag") {
        return { basic_frag, basic_frag_len };
    } else if (name == "default.vert") {
        return { default_vert, default_vert_len };
    } else if (name == "default.frag") {
        return { default_frag, default_frag_len };
    } else if (name == "lighting.vert") {
        return { lighting_vert, lighting_vert_len };
    } else if (name == "lighting.frag") {
        return { lighting_frag, lighting_frag_len };
    } else if (name == "text.vert") {
        return { text_vert, text_vert_len };
    } else if (name == "text.frag") {
        return { text_frag, text_frag_len };
    } else if (name == "texture.vert") {
        return { texture_vert, texture_vert_len };
    } else if (name == "texture.frag") {
        return { texture_frag, texture_frag_len };
    } else if (name == "universal.vert") {
        return { universal_vert, universal_vert_len };
    } else if (name == "universal.frag") {
        return { universal_frag, universal_frag_len };
    }

    return {};
}

std::span<uint8_t> AssetManager::getFont(std::string_view name) {
    if (name == "arial.ttf") {
        return { arial_ttf, arial_ttf_len };
    }

    return {};
}

