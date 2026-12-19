

#include "kinematic_body_2D.h"

#include "object2D.h"

namespace SeraphimEngine::Physics
{

	KinematicBody2D::KinematicBody2D()
	: m_Velocity{ 0.0f, 0.0f }, m_MaxVelocityMagnitude{ 100.0f }, m_RotationVelocity{ 0.0f }, m_MaxRotationVelocity{ 0.1f }
	{}

	KinematicBody2D::KinematicBody2D(float maxVelocityMagnitude, float maxRotationVelocity)
	: m_Velocity{ 0.0f, 0.0f }, m_MaxVelocityMagnitude{ maxVelocityMagnitude }, m_RotationVelocity{ 0.0f }, m_MaxRotationVelocity{ maxRotationVelocity }
	{}

	KinematicBody2D::KinematicBody2D(float setVelocityMagnitude, float maxVelocityMagnitude, float setRotationVelocity, float maxRotationVelocity)
	: m_Velocity{ setVelocityMagnitude, 0.0f }, m_MaxVelocityMagnitude{ maxVelocityMagnitude }, m_RotationVelocity{ setRotationVelocity }, m_MaxRotationVelocity{ maxRotationVelocity }
	{}



	SeraphimEngine::Geometery2D::Vector& KinematicBody2D::GetVelocity()
	{ return m_Velocity; }

	void KinematicBody2D::SetVelocity(const SeraphimEngine::Geometery2D::Vector& velocity)
	{ m_Velocity = velocity; }

	void KinematicBody2D::IncrementVelocity(const SeraphimEngine::Geometery2D::Vector& deltaVelocity)
	{
		m_Velocity += deltaVelocity;
		const float velocityMagnitude = m_Velocity.GetMagnitude();

		if (velocityMagnitude > m_MaxVelocityMagnitude)
		{
			m_Velocity.SetMagnatude(m_MaxVelocityMagnitude);
		}
		else
			if (velocityMagnitude < -m_MaxVelocityMagnitude)
			{
				m_Velocity.SetMagnatude(-m_MaxVelocityMagnitude);
			}
	}


	float KinematicBody2D::GetMaxVelocity() const
	{ return m_MaxVelocityMagnitude; }

	void KinematicBody2D::SetMaxVelocity(float maxVelocity)
	{ m_MaxVelocityMagnitude = maxVelocity; }



	float KinematicBody2D::GetRotationVelocity() const
	{ return m_RotationVelocity; }

	void KinematicBody2D::SetRotationVelocity(float rotationVelocity)
	{ m_RotationVelocity = rotationVelocity; }

	void KinematicBody2D::IncrementRotationVelocity(float deltaRotationVelocity)
	{
		m_RotationVelocity += deltaRotationVelocity;
		if (m_RotationVelocity > m_MaxRotationVelocity)
		{
			m_RotationVelocity = m_MaxRotationVelocity;
		}
		else
			if (m_RotationVelocity < -m_MaxRotationVelocity)
			{
				m_RotationVelocity = -m_MaxRotationVelocity;
			}
	}



	float KinematicBody2D::GetMaxRotationVelocity() const
	{ return m_MaxRotationVelocity; }

	void KinematicBody2D::SetMaxRotationVelocity(float maxRotationVelocity)
	{ m_MaxRotationVelocity = maxRotationVelocity; }



	void KinematicBody2D::Update(SeraphimEngine::Object2D& object, float deltaRotation, float deltaMove, float frictionDeltaVelocity, float frictionDeltaRotation)
	{
		//update player velocitys
		IncrementRotationVelocity(deltaRotation);
		const auto deltaVector = SeraphimEngine::Geometery2D::Vector::CalculateVector(object.GetRotationRadians(), deltaMove);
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

		const  auto reducedRotationSpeed = (rotationSpeed > frictionDeltaRotation) ? rotationSpeed - frictionDeltaRotation
			: (rotationSpeed < -frictionDeltaRotation) ? rotationSpeed + frictionDeltaRotation
			: 0.0f;

		SetRotationVelocity(reducedRotationSpeed);


		//update player position and rotation
		object.IncrementRotationRadians(GetRotationVelocity());
		object.IncrementPosition(GetVelocity());

	}
}
