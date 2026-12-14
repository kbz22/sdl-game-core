#pragma once

#include "sgc/graphics/image.hpp"
#include "sgc/graphics/idrawable.hpp"
#include "sgc/graphics/rendercontext.hpp"
#include "sgc/math/vector.hpp"
#include "sgc/graphics/color.hpp"
#include <memory>

namespace sgc::graphics {

    class Rectangle : public IDrawable {
        private:            
            SDL_FRect m_rect;            
            graphics::Color m_color{ 255, 255, 255, 255 };
            bool m_filled = false;

        public:
            Rectangle(int x, int y, int width, int height);
            Rectangle(PixelPosition2D position, PixelSize2D size);            

            PixelPosition2D GetPosition() const;
            PixelSize2D GetSize() const;
            uint8_t GetAlpha() const;
            graphics::Color GetColor() const;
            bool GetFilled() const;

            void SetPosition(PixelPosition2D position);
            void SetSize(PixelSize2D size);
            void SetAlpha(uint8_t alpha);
            void SetColor(graphics::Color color);
            void SetFilled(bool);
            
            void Draw(const RenderContext& context) override;
    };

}

