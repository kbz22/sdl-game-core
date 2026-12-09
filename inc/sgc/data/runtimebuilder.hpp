#pragma once

#include "sgc/asset/assets.hpp"
#include "sgc/asset/assetruntimes.hpp"

namespace sgc::data {

    struct RuntimeBuilderContext
    {
        SDL_Renderer *renderer;
    };

    template<typename AssetT>
    struct RuntimeBuilder
    {
        static std::shared_ptr<void> Build(const AssetT&, const RuntimeBuilderContext&);
    };

}