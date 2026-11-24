
#pragma once

#include "renderer_structs.h" // Rect & Color

namespace SeraphimEngine
{
	class Collider
	{
		public:

			explicit Collider(Rect localBounds) : m_LocalBounds(localBounds)
			{}

			Rect GetWorldBounds(const Rect& ownerBounds) const;

			static bool Intersects(const Rect& a, const Rect& b);

		private:

			Rect m_LocalBounds{};

	};
}

