
#pragma once

#include "renderer_structs.h" // Rect & Color
#include "object2D.h"

#include <vector>

namespace SeraphimEngine
{
	class Collider
	{
		public:

			static bool Intersects(const SeraphimEngine::Vector2D& LineA_Point1, const SeraphimEngine::Vector2D& LineA_Point2,
				                   const SeraphimEngine::Vector2D& LineB_Point1, const SeraphimEngine::Vector2D& LineB_Point2);

			static bool Intersects(const std::vector<SeraphimEngine::Vector2D>& ShapeA, const std::vector<SeraphimEngine::Vector2D>& ShapeB);

			static bool Intersects(const SeraphimEngine::Object2D& objectA, const SeraphimEngine::Object2D& objectB);



		private:


	};
}

