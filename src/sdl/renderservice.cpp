#include "sgc/sdl/renderservice.hpp"
#include "sgc/sdl/sdl.hpp"

using sgc::sdl::RenderService, sgc::sdl::ClippedRenderService;

#ifdef _WIN32

#include "sgc/sdl/sdl_win32.hpp"

bool RenderService::InitWin32(HWND hwnd)
{
    if(m_initialized)
    {
        return true;
    }

    m_window = CreateWindowWin32(hwnd, 32, 32);

    if (m_window == nullptr)
    {
        return false;
    }

    m_context.renderer = CreateRenderer(m_window);
    if (m_context.renderer == nullptr)
    {
        DestroyWindow(m_window);
        m_window = nullptr;
        return false;
    }

    m_initialized = true;

    return true;
}

#endif

bool RenderService::Init(const std::string &title)
{
    if(m_initialized)
    {
        return true;
    }

    m_window = CreateWindow(title.c_str(), 32, 32);

    if (m_window == nullptr)
    {
        return false;
    }

    m_context.renderer = CreateRenderer(m_window);
    if (m_context.renderer == nullptr) 
    {
        DestroyWindow(m_window);
        m_window = nullptr;
        return false;
    }

    m_initialized = true;

    return true;
}

SDL_Renderer* RenderService::GetRenderer() const
{
    return m_context.renderer;
}

void RenderService::Render(std::function<void()> drawFun) const
{
    if(drawFun)
    {
        drawFun();
    }

    sgc::sdl::Render(m_context);
}

void RenderService::Clear() const
{
    sgc::sdl::Clear(m_context, m_clearColor);
}

void RenderService::SetClearColor(const sgc::graphics::Color &color)
{
    m_clearColor = color;
}

void ClippedRenderService::SetClippedArea(const sgc::math::vec4 &area)
{
    m_area = {
        static_cast<int>(area.x),
        static_cast<int>(area.y),
        static_cast<int>(area.z),
        static_cast<int>(area.w)
    };
}

sgc::math::vec4 ClippedRenderService::GetClippedArea() const
{
    return sgc::math::vec4{
        static_cast<sgc::math::ival>(m_area.x),
        static_cast<sgc::math::ival>(m_area.y),
        static_cast<sgc::math::ival>(m_area.w),
        static_cast<sgc::math::ival>(m_area.h)
    };
}

void ClippedRenderService::Render(std::function<void()> drawFun) const
{
    auto renderer = GetRenderer();

    SDL_SetRenderClipRect(renderer, &m_area);

    if(drawFun)
    {
        drawFun();
    }

    SDL_SetRenderClipRect(renderer, nullptr);
    SDL_RenderPresent(renderer);
}