
#pragma once

#include "collider.h"
#include "object2D.h"
#include "geometery.h"

#include <utility>
#include <vector>

namespace SeraphimEngine::Physics
{


	class ColliderVec
	{
		public:

			using ColliderPair = std::pair<const SeraphimEngine::Object2D*, const SeraphimEngine::Object2D*>;

			void Add(const SeraphimEngine::Object2D& object);
			void Clear();

			std::vector<ColliderPair> GetCollisions() const;

			SeraphimEngine::Geometery2D::Point ResolvePosition(const SeraphimEngine::Object2D& movingObject) const;

		private:

			std::vector<const SeraphimEngine::Object2D*> m_Objects;
		
	};
}

