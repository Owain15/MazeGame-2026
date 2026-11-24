
#include "collider.h"

namespace SeraphimEngine
{

	Rect Collider::GetWorldBounds(const Rect& ownerBounds) const
	{
		return{
				ownerBounds.x + m_LocalBounds.x,
				ownerBounds.y + m_LocalBounds.y,
				m_LocalBounds.width,
				m_LocalBounds.height
		      };
	}

	bool Collider::Intersects(const Rect& a, const Rect& b)
	{
		return (a.x < b.x + b.width)  && (a.x + a.width > b.x)  &&
			   (a.y < b.y + b.height) && (a.y + a.height > b.y) ;
	}

}

