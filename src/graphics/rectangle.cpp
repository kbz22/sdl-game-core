#include "sgc/graphics/rectangle.hpp"
#include "sgc/coordinates/screenworld.hpp"

using   sgc::graphics::Rectangle,
        sgc::graphics::PixelPosition2D,
        sgc::graphics::PixelSize2D,
        sgc::graphics::Color;

Rectangle::Rectangle(int x, int y, int width, int height) :
    m_rect{
        static_cast<float>(x),
        static_cast<float>(y),
        static_cast<float>(width),
        static_cast<float>(height)
    }
{}

Rectangle::Rectangle(PixelPosition2D position, PixelSize2D size) :
    m_rect{
        static_cast<float>(position.x),
        static_cast<float>(position.y),
        static_cast<float>(size.x),
        static_cast<float>(size.y)
    }    
{}

PixelPosition2D Rectangle::GetPosition() const
{
    return PixelPosition2D{
        static_cast<sgc::math::ival>(m_rect.x),
        static_cast<sgc::math::ival>(m_rect.y)
    };
}

PixelSize2D Rectangle::GetSize() const
{
    return PixelSize2D{
        static_cast<sgc::math::ival>(m_rect.w),
        static_cast<sgc::math::ival>(m_rect.h)
    };
}

uint8_t Rectangle::GetAlpha() const
{
    return m_color.a;
}

Color Rectangle::GetColor() const
{
    return m_color;
}

bool Rectangle::GetFilled() const
{
    return m_filled;
}

void Rectangle::SetPosition(PixelPosition2D position)
{
    m_rect.x = static_cast<float>(position.x);
    m_rect.y = static_cast<float>(position.y);
}

void Rectangle::SetSize(PixelSize2D size)
{
    m_rect.w = static_cast<float>(size.x);
    m_rect.h = static_cast<float>(size.y);
}

void Rectangle::SetAlpha(uint8_t alpha)
{
    m_color.a = alpha;
}

void Rectangle::SetColor(Color color)
{
    m_color = color;
}

void Rectangle::SetFilled(bool filled)
{
    m_filled = filled;
}

void Rectangle::Draw(const RenderContext& context)
{
    if (!context.renderer)
        return;

    SDL_SetRenderDrawColor(
        context.renderer,
        m_color.r,
        m_color.g,
        m_color.b,
        m_color.a
    );

    auto position = coordinates::ToScreen(
        {m_rect.x, m_rect.y},
        context.view
    );

    auto size = coordinates::ToScreen(
        {m_rect.x + m_rect.w, m_rect.y + m_rect.h},
        context.view
    );

    SDL_FRect screenRect{
        position.x,
        position.y,
        size.x - position.x,
        size.y - position.y
    };

    if(m_filled)
    {
        SDL_RenderFillRect(context.renderer, &screenRect);
    }
    else
    {
        SDL_RenderRect(context.renderer, &screenRect);
    }
}

    