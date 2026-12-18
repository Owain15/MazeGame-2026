

#pragma once

#include "core/object2D.h"
#include "core/collider.h"

namespace MazeGame
{
	class Endpoint : public SeraphimEngine::Object2D
	{
		public:

			//Endpoint();

			Endpoint(SeraphimEngine::Geometery2D::Point position, float width, float height, SeraphimEngine::Color color = SeraphimEngine::Color{ 0.0f, 1.0f, 1.0f, 1.0f });

			//~Endpoint() = default;

		private:

	
		private:

			SeraphimEngine::Collider m_Collider;
	};
}