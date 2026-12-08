

#pragma once

#include "core/object2D.h"
#include "core/collider.h"

namespace MazeGame
{
	class Wall : public SeraphimEngine::Object2D
	{
		public:

			//Wall();

			Wall(SeraphimEngine::Vector2D pointA, SeraphimEngine::Vector2D pointB, float thickness = 5.0f, SeraphimEngine::Color color = SeraphimEngine::Color{ 1.0f, 0.0f, 0.0f, 1.0f });

			~Wall() = default;

			//const SeraphimEngine::Vector2D& GetPointA() const;
			//const SeraphimEngine::Vector2D& GetPointB() const;
			float GetThickness() const;

	private:

		std::vector<SeraphimEngine::Vector2D> MakeWallVertices(SeraphimEngine::Vector2D pointA, SeraphimEngine::Vector2D pointB, float thickness);

	private:

		float m_Thickness;

		SeraphimEngine::Collider m_Collider;
	};
}