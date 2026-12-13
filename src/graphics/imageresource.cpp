#include "sgc/graphics/imageresource.hpp"
#include "sgc/debug/log.hpp"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

using   sgc::graphics::ImageResource, sgc::graphics::SurfacePtr, sgc::graphics::PixelSize2D,
        sgc::graphics::SurfaceDeleter;

bool ImageResource::LoadTexture(std::filesystem::path path, TextureFilterMode filterMode)
{
    SurfacePtr surface(IMG_Load(path.string().c_str()));

    if(!surface) 
    {
        debug::log(debug::LogMessage("Failed to load image: " + std::string(SDL_GetError())));
        return false;
    }

    m_surface = std::move(surface);
    m_filterMode = filterMode;
    
    return true;
}

bool ImageResource::LoadTexture(const std::vector<uint8_t> &data, TextureFilterMode filterMode)
{    
    SDL_IOStream* stream = SDL_IOFromConstMem(data.data(), data.size());

    SurfacePtr surface(IMG_Load_IO(stream, true));

    if(!surface)
    {
        debug::log(debug::LogMessage("Failed to load image: " + std::string(SDL_GetError())));
        return false;
    }

    m_surface = std::move(surface);
    m_filterMode = filterMode;

    return true;
}

PixelSize2D ImageResource::GetSize() const
{
    return PixelSize2D{
        m_surface->w,
        m_surface->h
    };
}

std::shared_ptr<sgc::graphics::Image> ImageResource::CreateImage(SDL_Renderer *renderer) const
{
    auto image = std::make_shared<Image>();

    TexturePtr texture{SDL_CreateTextureFromSurface(renderer, m_surface.get())};
    image->m_texture = std::move(texture);
    image->m_width = static_cast<sgc::math::ival>(m_surface->w);
    image->m_height = static_cast<sgc::math::ival>(m_surface->h);

    return image;
}

void SurfaceDeleter::operator()(SDL_Surface* p) const noexcept
{
    if(p) 
    {
        SDL_DestroySurface(p);
    }
}