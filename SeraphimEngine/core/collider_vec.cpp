
#include "collider_vec.h"

#include <algorithm>
#include <cmath>

namespace SeraphimEngine::Physics
{

	void ColliderVec::Add(const SeraphimEngine::Object2D& object)
	{ m_Objects.push_back(&object); }

	void ColliderVec::Clear()
	{ m_Objects.clear(); }

	std::vector<ColliderVec::ColliderPair> ColliderVec::GetCollisions() const
	{
		std::vector<ColliderPair> collisions;
		
		for(size_t i = 0; i < m_Objects.size(); i++)
		for(size_t j = i + 1; j < m_Objects.size(); j++)
		{
			const auto* objA = m_Objects[i];
			const auto* objB = m_Objects[j];

			if(SeraphimEngine::Physics::Collider::Intersects(*objA, *objB))
			{
				collisions.emplace_back(objA, objB);
			}

		}
		
		return collisions;
	}

	SeraphimEngine::Geometery2D::Point ColliderVec::ResolvePosition(const SeraphimEngine::Object2D& movingObject) const
	{
		constexpr float skin = 0.01f;
		constexpr int maxPasses = 4;

		auto verticies = movingObject.GetVerticesGlobal();
		auto position = movingObject.GetPosition();

		for (int pass = 0; pass < maxPasses; pass++)
		{
			bool corrected = false;

			for(const auto* otherObject : m_Objects)
			{
				if (&movingObject == otherObject)
				{ continue; }

				const auto collition = SeraphimEngine::Physics::Collider::GetCollision(verticies, otherObject->GetVerticesGlobal());

				if (!collition)
				{ continue; }

				const auto offset = collition->Normal * (collition->PenetrationDepth + skin);

				for (auto& vertex : verticies)
				{
					vertex += offset;
				}

				position += offset;
				corrected = true;
			}

			if (!corrected)
			{ break; }

		}

		return position;
	}

}

