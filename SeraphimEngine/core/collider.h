
#pragma once

#include "object2D.h"
#include "geometery.h"

#include <optional>


namespace SeraphimEngine::Physics
{

	struct CollisionManifold
	{
		SeraphimEngine::Geometery2D::Vector Normal;
		float PenetrationDepth;
	};

	class Collider
	{
		public:

			static bool Intersects(const SeraphimEngine::Geometery2D::Point& LineA_Point1, const SeraphimEngine::Geometery2D::Point& LineA_Point2,
				                   const SeraphimEngine::Geometery2D::Point& LineB_Point1, const SeraphimEngine::Geometery2D::Point& LineB_Point2);

			static bool Intersects(const SeraphimEngine::Geometery2D::Line& LineA, const SeraphimEngine::Geometery2D::Line& LineB);
			
			static bool Intersects(const std::vector<SeraphimEngine::Geometery2D::Point>& ShapeA, const std::vector<SeraphimEngine::Geometery2D::Point>& ShapeB);

			static bool Intersects(const SeraphimEngine::Object2D& objectA, const SeraphimEngine::Object2D& objectB);


			static std::optional<CollisionManifold> GetCollision(const std::vector<SeraphimEngine::Geometery2D::Point>& ShapeA, const std::vector<SeraphimEngine::Geometery2D::Point>& ShapeB);

			static std::optional<CollisionManifold> GetCollision(const SeraphimEngine::Object2D& objectA, const SeraphimEngine::Object2D& objectB);


		private:


	};

}

