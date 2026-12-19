
#pragma once

#include "geometery_2d_vector.h"

namespace SeraphimEngine { class Object2D; }

namespace SeraphimEngine::Physics
{

	class KinematicBody2D
	{
	
		protected:
		// Properties

			SeraphimEngine::Geometery2D::Vector m_Velocity{0.0f,0.0f};
			float m_MaxVelocityMagnitude{25.0f};

			float m_RotationVelocity{0.0f};
			float m_MaxRotationVelocity{0.1f};

		public:
		// Functions

			KinematicBody2D();
			KinematicBody2D(float maxVelocityMagnitude, float maxRotationVelocity);
			KinematicBody2D(float setVelocityMagnitude, float maxVelocityMagnitude, float setRotationVelocity, float maxRotationVelocity);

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


			void Update(SeraphimEngine::Object2D& object,
						float deltaRotation,
				        float deltaMove,
				        float frictionDeltaVelocity,
				        float frictionDeltaRotation);


	};

}