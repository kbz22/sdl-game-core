#pragma once

#include "sgc/graphics/image.hpp"

namespace sgc::graphics
{
    struct SurfaceDeleter {
        void operator()(SDL_Surface* p) const noexcept;
    };

    using SurfacePtr = std::unique_ptr<SDL_Surface, SurfaceDeleter>;

    class ImageResource
    {
        private:
            SurfacePtr m_surface = nullptr;
            TextureFilterMode m_filterMode = TextureFilterMode::Nearest;

            void SetTexture(TexturePtr, TextureFilterMode filterMode = TextureFilterMode::Nearest);

        public: 
            ImageResource() = default;

            PixelSize2D GetSize() const;

            bool LoadTexture(std::filesystem::path, TextureFilterMode filterMode = TextureFilterMode::Nearest);
            bool LoadTexture(const std::vector<uint8_t>&, TextureFilterMode filterMode = TextureFilterMode::Nearest);

            std::shared_ptr<Image> CreateImage(SDL_Renderer*) const;
    };
}