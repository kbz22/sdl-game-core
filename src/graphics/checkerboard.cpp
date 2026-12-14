#include "sgc/graphics/checkerboard.hpp"

using   sgc::graphics::Checkerboard,
        sgc::graphics::PixelPosition2D,
        sgc::graphics::PixelSize2D,
        sgc::graphics::Color;

Checkerboard::Checkerboard(int x, int y, int width, int height, int cellWidth, int cellHeight) :
    m_position{x, y},
    m_size{width, height},
    m_cellSize{cellWidth, cellHeight}
{
    m_rectangle.SetFilled(true);
}

Checkerboard::Checkerboard(PixelPosition2D position, PixelSize2D size, PixelSize2D cellSize) :
    m_position{position},
    m_size{size},
    m_cellSize{cellSize}
{
    m_rectangle.SetFilled(true);
}

PixelPosition2D Checkerboard::GetPosition() const
{
    return m_position;
}

PixelSize2D Checkerboard::GetSize() const
{
    return m_size;
}

uint8_t Checkerboard::GetAlpha() const
{
    return m_colors[0].a;   
}

Color Checkerboard::GetPrimaryColor() const
{
    return m_colors[0];
}

Color Checkerboard::GetSecondaryColor() const
{
    return m_colors[1];
}

PixelSize2D Checkerboard::GetCellSize() const
{
    return m_cellSize;
}

void Checkerboard::SetPosition(PixelPosition2D position)
{
    m_position = position;
}

void Checkerboard::SetSize(PixelSize2D size)
{
    m_size = size;
}

void Checkerboard::SetAlpha(uint8_t alpha)
{
    m_colors[0].a = alpha;
    m_colors[1].a = alpha;
}

void Checkerboard::SetColor(Color primary, Color secondary)
{
    m_colors[0] = primary;
    m_colors[1] = secondary;
}

void Checkerboard::SetPrimaryColor(Color color)
{
    m_colors[0] = color;
}

void Checkerboard::SetSecondaryColor(Color color)
{
    m_colors[1] = color;
}

void Checkerboard::SetCellSize(PixelSize2D cellSize)
{
    m_cellSize = cellSize;
}

void Checkerboard::Draw(const RenderContext& context)
{
    using namespace sgc::math;

    m_rectangle.SetSize(m_cellSize);

    uval lineCount = 0;
    uval boxCount = 0;

    for(ival _y = 0; _y < m_size.y; _y += m_cellSize.y)
    {
        for(ival _x = 0; _x < m_size.x; _x += m_cellSize.x)
        {            
            auto currentColorIndex = (boxCount + (lineCount % 2)) % 2;
            auto currentMove = PixelPosition2D{_x, _y};
            auto deltaX = m_size.x - currentMove.x;

            m_rectangle.SetColor(m_colors[currentColorIndex]);
            m_rectangle.SetPosition(m_position + currentMove);

            m_rectangle.Draw(context);
            boxCount++;
        }
        
        lineCount++;
        boxCount = 0;
    }
}
