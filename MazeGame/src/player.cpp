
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
		m_volocity({ 0.0f,0.0f }),
		m_maxVelocity(100.0f)
	{
		SetRotationDegrees(-90.0f);
		SetRotationOffset({(width / 2.0f),(height / 2.0f)});
	}

	SeraphimEngine::Vector2D& Player::GetVelocity()
	{ return m_volocity; }

}
