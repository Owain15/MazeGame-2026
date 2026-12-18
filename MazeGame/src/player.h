

#pragma once

#include "core/object2D.h"
#include "core/collider.h"

namespace MazeGame
{
	class Player : public SeraphimEngine::Object2D
	{
	
		private:
		// Properties

			SeraphimEngine::Geometery2D::Vector m_volocity;
			float m_maxVelocityMagnatude;

			float m_RotationVelocity;
			float m_MaxRotationVelocity;

			SeraphimEngine::Collider m_Collider;


		public:
		// Functions	
			
			Player(SeraphimEngine::Geometery2D::Point position, float width, float height, SeraphimEngine::Color color = SeraphimEngine::Color{ 0.0f, 0.0f, 1.0f, 1.0f });
			
			//~Player() = default;

			SeraphimEngine::Geometery2D::Vector& GetVelocity();
			void SetVelocity(const SeraphimEngine::Geometery2D::Vector& velocity);
			void IncrementVelocity(const SeraphimEngine::Geometery2D::Vector& deltaVelocity);

			float GetMaxVelocity() const;
			void SetMaxVelocity(float maxVelocity);
			
			float GetRotationVelocity() const;
			void SetRotationVelocity(float rotationVelocity);
			void IncrementRotationVelocity(float deltaRotationVelocity);

			float GetMaxRotationVelocity() const;
			void SetMaxRotationVelocity(float maxRotationVelocity);


			void Update(float deltaRotation,
						float deltaMove,
						float frictionDeltaVelocity,
						float frictionDeltaRotation);

	};
}