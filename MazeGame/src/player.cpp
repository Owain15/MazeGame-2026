
#include "player.h"

namespace MazeGame
{

	Player::Player(SeraphimEngine::Vector2D position, float width, float height, SeraphimEngine::Color color)
		: Object2D(position,
			{
				{ 0.0f,0.0f },{ width,0.0f },
				{ width,height },{ 0.0f,height }
			},
			color), 
		m_width(width), 
		m_height(height)
	{}

	SeraphimEngine::Rect2D Player::GetRect() const
	{ return SeraphimEngine::Rect2D{ {m_Position},m_width, m_height }; }

}
