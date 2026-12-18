
#include "wall.h"

#include <cmath>
#include <stdexcept>
#include <vector>

namespace MazeGame
{

	Wall::Wall(SeraphimEngine::Geometery2D::Point pointA, SeraphimEngine::Geometery2D::Point pointB, float thickness, SeraphimEngine::Color color)
		: Object2D({((pointA.GetX() + pointB.GetX()) * 0.5f),((pointA.GetY() + pointB.GetY()) * 0.5f)},
			       InitShape(pointA, pointB, thickness), 
			       color),
		m_Collider()
	{
		SetRotationRadians(std::atan2(pointB.GetY() - pointA.GetY(),pointB.GetX() - pointA.GetX()));
	}



	//const SeraphimEngine::Geometery2D::Point& Wall::GetPointA() const
	//{ return m_Point.A; }

	//const SeraphimEngine::Geometery2D::Point& Wall::GetPointB() const
	//{ return m_Point.B; }


	std::unique_ptr<SeraphimEngine::Shape::Square> Wall::InitShape(SeraphimEngine::Geometery2D::Point pointA, SeraphimEngine::Geometery2D::Point pointB, float thickness)
	{
		const float dx = pointB.GetX() - pointA.GetX();
		const float dy = pointB.GetY() - pointA.GetY();
		const float length = std::hypot(dx, dy);

		if (!std::isfinite(length) || length <= 0.0f ||
			!std::isfinite(thickness) || thickness <= 0.0f)
			throw std::invalid_argument("Wall length and thickness must be finite and positive.");

		return std::make_unique<SeraphimEngine::Shape::Square>(length, thickness);
	}

}