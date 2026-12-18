

#pragma once

#include "core/object2D.h"
#include "core/collider.h"

namespace MazeGame
{
	class Wall : public SeraphimEngine::Object2D
	{
		public:

			//Wall();

			Wall(SeraphimEngine::Geometery2D::Point pointA, SeraphimEngine::Geometery2D::Point pointB, float thickness = 5.0f, SeraphimEngine::Color color = SeraphimEngine::Color{ 1.0f, 0.0f, 0.0f, 1.0f });

			//~Wall() = default;

			//const SeraphimEngine::Geometery2D::Point& GetPointA() const;
			//const SeraphimEngine::Geometery2D::Point& GetPointB() const;

	private:

		static std::unique_ptr<SeraphimEngine::Shape::Square> InitShape(SeraphimEngine::Geometery2D::Point pointA, SeraphimEngine::Geometery2D::Point pointB, float thickness);
		
	private:

		SeraphimEngine::Collider m_Collider;
	};
}