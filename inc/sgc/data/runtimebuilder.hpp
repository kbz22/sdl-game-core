#pragma once

#include <SDL3/SDL.h>

namespace sgc::data 
{
    class ResourceManager;

    struct RuntimeBuilderContext
    {
        ResourceManager *manager = nullptr;
        SDL_Renderer *renderer = nullptr;
    };

    template<typename AssetT>
    struct RuntimeBuilder
    {
        static std::shared_ptr<void> Build(const AssetT&, const RuntimeBuilderContext&);
    };

}