

#pragma once

#include "shape_square.h"

#include <cmath>
#include <stdexcept>

// public
namespace SeraphimEngine::Shape
{

    Square::Square(float size)
        : BaseClass(), m_Width(size), m_Height(size)
    { CalculateVertacies(); }

    Square::Square(float width, float height)
    : BaseClass(), m_Width(width), m_Height(height)
    { CalculateVertacies(); }



    float Square::GetWidth()
    { return m_Width; }

    float Square::GetHeight()
    { return m_Height; }

    void Square::SetWidth(const float width)
    {
        m_Width = width;
        CalculateVertacies();
    }

    void Square::SetHeight(const float height)
    {
        m_Height = height;
        CalculateVertacies();
    }

    void Square::SetWidthAndHeight(const float size)
    {
        m_Width = size;
        m_Height = size;
        CalculateVertacies();
    }

    void Square::SetWidthAndHeight(const float width, const float height)
    {
        m_Width = width;
        m_Height = height;
        CalculateVertacies();
    }

}

// private
namespace SeraphimEngine::Shape
{

    void Square::CalculateVertacies()
    {
        if (!std::isfinite(m_Width) || m_Width <= 0.0f)
        { throw std::invalid_argument("Square width must be finite and positive."); }

        if (!std::isfinite(m_Height) || m_Height <= 0.0f)
        { throw std::invalid_argument("Square height must be finite and posative."); }


        const float halfWidth = m_Width * 0.5f;
        const float halfHeight = m_Height * 0.5f;


        m_Vertices = {
            { -halfWidth, -halfHeight },
            {  halfWidth, -halfHeight },
            {  halfWidth,  halfHeight },
            { -halfWidth,  halfHeight }
        };

        m_CircumRadius = std::hypot(halfWidth, halfHeight);

    }

}
