
#include "player.h"

#include <memory>

namespace MazeGame
{

	Player::Player(SeraphimEngine::Geometery2D::Point position, float width, float height, SeraphimEngine::Color color)
		: Object2D(position, std::make_unique<SeraphimEngine::Shape::Square>(width, height),color),
		SeraphimEngine::Physics::KinematicBody2D(100.0f, 0.1f)
	{
		SetRotationDegrees(-90.0f);
		//SetRotationOffset({(width / 2.0f),(height / 2.0f)});
	}


	void Player::Update(float deltaRotation, float deltaMove, 
						float frictionDeltaVelocity, float frictionDeltaRotation)
	{
		SeraphimEngine::Physics::KinematicBody2D::Update(
			*this, deltaRotation, deltaMove,
			frictionDeltaVelocity, frictionDeltaRotation);
	}

}
