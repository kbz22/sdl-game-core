#pragma once

#include "sgc/math/vector.hpp"
#include "sgc/graphics/color.hpp"
#include "sgc/graphics/rendercontext.hpp"
#include <SDL3/SDL.h>
#include <string>
#include <functional>

#ifdef _WIN32
#include "sgc/sdl/forward_win32.hpp"
#endif

namespace sgc::sdl
{
    using sgc::graphics::RenderContext, sgc::graphics::Color;

    class RenderService
    {
        private:
            bool m_initialized = false;
            SDL_Window* m_window;
            RenderContext m_context;
            Color m_clearColor = {64, 64, 64, 255};

        public:
            bool Init(const std::string&);

        #ifdef _WIN32
            bool InitWin32(HWND);
        #endif

            void SetClearColor(const Color&);

            SDL_Renderer* GetRenderer() const;
            Color GetClearColor() const;

            virtual void Render(std::function<void()>) const;
            virtual void Clear() const;
    };

    class ClippedRenderService : public RenderService
    {
        protected:
            SDL_Rect m_area = {0,0,0,0};

        public:
            void SetClippedArea(const sgc::math::vec4&);
            sgc::math::vec4 GetClippedArea() const;

            virtual void Render(std::function<void()>) const override;
    };
}