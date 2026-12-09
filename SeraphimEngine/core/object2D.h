
#pragma once

#include "renderer_structs.h" // Rect & Color

#include <vector>
#include <cstdint>

namespace SeraphimEngine
{
	class Object2D
	{
		// Properties
		protected:

			// world-space position
			SeraphimEngine::Vector2D m_Position; 
			
			// world-space rotation in radians
			float m_Rotation; 

			// world-space rotation offset, reative to m_Position, used for rotation pivot point
			SeraphimEngine::Vector2D m_RotationOffset; 
			
			// local-space points, at least 3
			std::vector<Vector2D> m_Vertices; 
			
			// local-space indices, at least 3
			std::vector<Tris> m_TrisMesh;

			Color m_Color;

		// Functions
		public :

			virtual ~Object2D() = default;

			SeraphimEngine::Vector2D GetPosition() const;
			
			void SetPosition(const float x, const float y);
			void SetPosition(const SeraphimEngine::Vector2D& position);

			void IncrementPosition(const SeraphimEngine::Vector2D& deltaPosition);

			const std::vector<SeraphimEngine::Vector2D>& GetVerticesLocal() const;

			std::vector<SeraphimEngine::Vector2D> GetVerticesGlobal() const;

			const SeraphimEngine::Vector2D& GetVertex(std::size_t index) const;

			const std::vector<SeraphimEngine::Tris>& GetTrisMesh() const;


			float GetRotationRadians() const;
			float GetRotationDegrees() const;

			void SetRotationRadians(float rotation);
			void SetRotationDegrees(float rotation);

			void IncrementRotationRadians(float deltaRotation);
			void IncrementRotationDegrees(float deltaRotation);

			const SeraphimEngine::Vector2D& GetRotationOffset() const;
			void SetRotationOffset(const SeraphimEngine::Vector2D& offset);
			void IncrementRotationOffset(const SeraphimEngine::Vector2D& deltaOffset);

			const SeraphimEngine::Color& GetColor() const;

			SeraphimEngine::Vector2D CalculateVector(float deltaMove) const;

		protected:

			Object2D(const SeraphimEngine::Vector2D& position, const std::vector<SeraphimEngine::Vector2D>& vertices, const SeraphimEngine::Color& color = {0.1f,0.0f,0.0f,0.1f});

			std::vector<SeraphimEngine::Tris> CalculateTrisMesh() const;

	};
}

