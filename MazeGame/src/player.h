

#pragma once

#include "core/object2D.h"
#include "core/kinematic_body_2D.h"
#include "core/collider.h"

namespace MazeGame
{
	class Player 
		: public SeraphimEngine::Object2D, 
		  public SeraphimEngine::Physics::KinematicBody2D
	{
	
		private:
		// Propertie

			SeraphimEngine::Collider m_Collider;


		public:
		// Functions	
			
			Player(SeraphimEngine::Geometery2D::Point position, float width, float height, SeraphimEngine::Color color = SeraphimEngine::Color{ 0.0f, 0.0f, 1.0f, 1.0f });
			
			//~Player() = default;

			void Update(float deltaRotation,
						float deltaMove,
						float frictionDeltaVelocity,
						float frictionDeltaRotation);

	};
}