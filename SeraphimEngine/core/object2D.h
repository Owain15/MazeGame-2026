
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

			const std::vector<SeraphimEngine::Vector2D>& GetVertices() const;
			const SeraphimEngine::Vector2D& GetVertex(std::size_t index) const;

			const std::vector<SeraphimEngine::Tris>& GetTrisMesh() const;

			const SeraphimEngine::Color& GetColor() const;

		protected:

			Object2D(const SeraphimEngine::Vector2D& position, const std::vector<SeraphimEngine::Vector2D>& vertices, const SeraphimEngine::Color& color = {0.1f,0.0f,0.0f,0.1f});

			std::vector<SeraphimEngine::Tris> CalculateTrisMesh() const;

	};
}

