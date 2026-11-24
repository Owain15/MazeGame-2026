

#pragma once

#include "core/object.h"
#include "core/collider.h"

namespace MazeGame
{
	class Player :public SeraphimEngine::Object
	{
		public:
			
			Player(SeraphimEngine::Rect bounds, SeraphimEngine::Color color)
				: Object(bounds, color),
				m_Collider({ 0.0f,0.0f,bounds.width, bounds.height })
			    {}

			SeraphimEngine::Rect GetCollisionBounds(const SeraphimEngine::Rect& ownersBounds) const
			{
				return m_Collider.GetWorldBounds(ownersBounds);
			}

		private:

			SeraphimEngine::Collider m_Collider;

	};
}