

#pragma once

#include "core/object.h"
#include "core/collider.h"

namespace MazeGame
{
	class Wall :public SeraphimEngine::Object
	{
		public:
			Wall(SeraphimEngine::Rect bounds, SeraphimEngine::Color color)
			: Object(bounds, color),
			m_Collider({ 0.0f,0.0f,bounds.width, bounds.height })
				{}

				SeraphimEngine::Rect GetCollisionBounds() const
				{
					return m_Collider.GetWorldBounds(this->GetRect());
				}

	private:

		SeraphimEngine::Collider m_Collider;
	};
}