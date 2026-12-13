#include "sgc/graphics/image.hpp"
#include "sgc/debug/log.hpp"
#include <SDL3_image/SDL_image.h>

using sgc::graphics::Image;

bool Image::LoadTexture(SDL_Renderer* renderer, std::filesystem::path path, TextureFilterMode filterMode)
{    
    using namespace sgc;
    sgc::graphics::TexturePtr texture(IMG_LoadTexture(renderer, path.string().c_str()));

    if (!texture) {
        debug::log(debug::LogMessage("Failed to load image: " + std::string(SDL_GetError())));
        return false;
    }

    float width = 0.0f;
    float height = 0.0f;
    if (!SDL_GetTextureSize(texture.get(), &width, &height)) {
        debug::log(debug::LogMessage("Failed to get texture size: " + std::string(SDL_GetError())));
        return false;
    }

    m_width = static_cast<math::ival>(width);
    m_height = static_cast<math::ival>(height);
    
    SetTexture(std::move(texture), filterMode);
    
    return true;
}

bool Image::LoadTexture(SDL_Renderer* renderer, std::vector<uint8_t> data, TextureFilterMode filterMode)
{    
    SDL_IOStream* stream = SDL_IOFromConstMem(data.data(), data.size());

    sgc::graphics::TexturePtr texture(IMG_LoadTexture_IO(renderer, stream, true));

    if (!texture) {
        debug::log(debug::LogMessage("Failed to load image: " + std::string(SDL_GetError())));
        return false;
    }

    float width = 0.0f;
    float height = 0.0f;
    if (!SDL_GetTextureSize(texture.get(), &width, &height)) {
        debug::log(debug::LogMessage("Failed to get texture size: " + std::string(SDL_GetError())));
        return false;
    }

    m_width = static_cast<math::ival>(width);
    m_height = static_cast<math::ival>(height);

    SetTexture(std::move(texture), filterMode);

    return true;
}

void Image::SetTexture(TexturePtr texture, TextureFilterMode filterMode)
{
    SDL_SetTextureScaleMode(texture.get(), static_cast<SDL_ScaleMode>(filterMode));
    m_texture = std::move(texture);
}

sgc::graphics::PixelSize2D Image::GetSize() const
{
    return { m_width, m_height };
}

void sgc::graphics::TextureDeleter::operator()(SDL_Texture* p) const noexcept
{
    if (p) {
        SDL_DestroyTexture(p);
    }
}

SDL_Texture* Image::GetTexture() const
{
    return m_texture.get();
}