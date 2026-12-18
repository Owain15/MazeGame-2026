
#include "endpoint.h"


namespace MazeGame
{

	Endpoint::Endpoint(SeraphimEngine::Geometery2D::Point position, float width, float height, SeraphimEngine::Color color)
		: Object2D(position, std::make_unique<SeraphimEngine::Shape::Square>(width, height), color),
		m_Collider()
	{}

}