

#pragma once

#include "core/object2D.h"
#include "core/collider.h"

namespace MazeGame
{
	class Player : public SeraphimEngine::Object2D
	{
		public:
			
			
			Player(SeraphimEngine::Vector2D position, float width, float height, SeraphimEngine::Color color = SeraphimEngine::Color{ 0.0f, 0.0f, 1.0f, 1.0f });
			
			~Player() = default;

			SeraphimEngine::Rect2D GetRect() const;


		private:

			float m_width;
			float m_height;

			SeraphimEngine::Collider m_Collider;

	};
}