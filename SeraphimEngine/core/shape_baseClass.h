

#pragma once

#include "geometery.h"
#include <stdexcept>
#include <vector>

namespace SeraphimEngine::Shape
{
	class BaseClass
	{

		protected:

			std::vector<SeraphimEngine::Geometery2D::Point> m_Vertices;

		
			float m_CircumRadius;
			SeraphimEngine::Geometery2D::Point m_Center;
	
		public:

			BaseClass() = default;
			virtual ~BaseClass() = default;

			const std::vector<SeraphimEngine::Geometery2D::Point>& GetVertices() const noexcept
			{ return m_Vertices; }

			const SeraphimEngine::Geometery2D::Point& GetVertex(std::size_t index) const
			{
				if (index < 0 || index >= m_Vertices.size())
				{ throw std::out_of_range("Index is out of bounds"); }
				return m_Vertices.at(index);
			}

			int GetVertexCount() const noexcept
			{
				return static_cast<int>(m_Vertices.size());
			}
	
		protected:


			//// //// Center Point
			float GetCenterX() const { return m_Center.GetX(); }
			float GetCenterY() const { return m_Center.GetY(); }

			SeraphimEngine::Geometery2D::Point GetCenter() const { return m_Center; }

			SeraphimEngine::Geometery2D::Point& GetCenterByRefference() { return m_Center; }
			//// ////

			//// //// Circumradius
			float GetCircumRadius() { return m_CircumRadius; }
			//// ////



	};

}