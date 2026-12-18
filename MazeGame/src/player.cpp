
#include "player.h"

#include <memory>

namespace MazeGame
{

	Player::Player(SeraphimEngine::Geometery2D::Point position, float width, float height, SeraphimEngine::Color color)
		: Object2D(position, std::make_unique<SeraphimEngine::Shape::Square>(width, height),color),
		m_volocity({ 0.0f,0.0f }),
		m_maxVelocityMagnatude(100.0f),
		m_RotationVelocity(0.0f),
		m_MaxRotationVelocity(0.1f)
	{
		SetRotationDegrees(-90.0f);
		//SetRotationOffset({(width / 2.0f),(height / 2.0f)});
	}



	SeraphimEngine::Geometery2D::Vector& Player::GetVelocity()
	{ return m_volocity; }

	void Player::SetVelocity(const SeraphimEngine::Geometery2D::Vector& velocity)
	{ m_volocity = velocity; }

	void Player::IncrementVelocity(const SeraphimEngine::Geometery2D::Vector& deltaVelocity)
	{ 
		m_volocity += deltaVelocity; 

		const float velocityMagnitude = m_volocity.GetMagnitude();
		
		if(velocityMagnitude > m_maxVelocityMagnatude)
		{ m_volocity.SetMagnatude(m_maxVelocityMagnatude); }
		else
		if(velocityMagnitude < - m_maxVelocityMagnatude)
		{ m_volocity.SetMagnatude( - m_maxVelocityMagnatude); }

	}



	float Player::GetMaxVelocity() const
	{ return m_maxVelocityMagnatude; }

	void Player::SetMaxVelocity(float maxVelocity)
	{ m_maxVelocityMagnatude = maxVelocity; }



	float Player::GetRotationVelocity() const
	{ return m_RotationVelocity; }

	void Player::SetRotationVelocity(float rotationVelocity)
	{ m_RotationVelocity = rotationVelocity; }

	void Player::IncrementRotationVelocity(float deltaRotationVelocity)
	{
		m_RotationVelocity += deltaRotationVelocity;
	
		if(m_RotationVelocity > m_MaxRotationVelocity)
		{  m_RotationVelocity = m_MaxRotationVelocity; }
		else
		if(m_RotationVelocity < - m_MaxRotationVelocity)
		{  m_RotationVelocity = - m_MaxRotationVelocity; }

	}


	float Player::GetMaxRotationVelocity() const
	{ return m_MaxRotationVelocity; }

	void Player::SetMaxRotationVelocity(float maxRotationVelocity)
	{ m_MaxRotationVelocity = maxRotationVelocity; }

	void Player::Update(float deltaRotation, float deltaMove, 
						float frictionDeltaVelocity, float frictionDeltaRotation)
	{
		//update player velocitys
		IncrementRotationVelocity(deltaRotation);
		const auto deltaVector = SeraphimEngine::Geometery2D::Vector::CalculateVector(GetRotationRadians(), deltaMove);
		IncrementVelocity(deltaVector);


		// Apply friction to vector magnitude
		const auto speed = GetVelocity().GetMagnitude();
		if (speed > 0.0f)
		{
			const auto reducedSpeed = (speed > frictionDeltaVelocity) ? speed - frictionDeltaVelocity : 0.0f;
			GetVelocity().SetMagnatude(reducedSpeed);
		}

		// Apply friction to rotation velocity
		const auto rotationSpeed = GetRotationVelocity();
		
		const  auto reducedRotationSpeed = (rotationSpeed >   frictionDeltaRotation) ? rotationSpeed - frictionDeltaRotation
			                             : (rotationSpeed < - frictionDeltaRotation) ? rotationSpeed + frictionDeltaRotation
			                             : 0.0f;

		if (reducedRotationSpeed != 0.0f)
		{
			SetRotationVelocity(reducedRotationSpeed);
		}


		//update player position and rotation
		IncrementRotationRadians(GetRotationVelocity());
		IncrementPosition(GetVelocity());



		
	}

}
