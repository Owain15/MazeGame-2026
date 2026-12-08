
#include "wall.h"

#include <cmath>
#include <stdexcept>
#include <vector>

namespace MazeGame
{

	Wall::Wall(SeraphimEngine::Vector2D pointA, SeraphimEngine::Vector2D pointB, float thickness, SeraphimEngine::Color color)
		: Object2D(pointA, MakeWallVertices(pointA, pointB, thickness), color),
		m_Collider(),
		m_Thickness(thickness)
	{}



	//const SeraphimEngine::Vector2D& Wall::GetPointA() const
	//{ return m_Point.A; }

	//const SeraphimEngine::Vector2D& Wall::GetPointB() const
	//{ return m_Point.B; }

	float Wall::GetThickness() const
	{ return m_Thickness; }

	std::vector<SeraphimEngine::Vector2D> Wall::MakeWallVertices(SeraphimEngine::Vector2D pointA, SeraphimEngine::Vector2D pointB, float thickness)
	{
		const float dx = pointB.x - pointA.x;
		const float dy = pointB.y - pointA.y;
		const float length = std::hypot(dx, dy);

		if (length == 0.0f || thickness <= 0.0f)
		{ throw std::invalid_argument("Wall endpoints cannot be the same point and thickness must be positive."); }
		
		const float halfThickness = thickness / 2.0f;
		const float offsetX = -dy / length * halfThickness;
		const float offsetY =  dx / length * halfThickness;

		return {  
				 {      offsetX,      offsetY },
				 { dx + offsetX, dy + offsetY },
				 { dx - offsetX, dy - offsetY },
				 {    - offsetX,    - offsetY }
			   };
	}


}