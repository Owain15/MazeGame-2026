
#pragma once

#include "renderer_structs.h" // Rect & Color

#include "shapes.h"

#include <vector>
#include <cstdint>
#include <memory>

namespace SeraphimEngine
{
	
	class Object2D
	{
		
		protected:
		// Properties
		// 
			// shape data, in local-space
			std::unique_ptr<SeraphimEngine::Shape::BaseClass> m_Shape;

			// world-space position
			SeraphimEngine::Geometery2D::Point m_Position; 
			
			// world-space rotation in radians
			float m_Rotation; 

			// world-space rotation offset, reative to m_Position, used for rotation pivot point
			SeraphimEngine::Geometery2D::Vector m_RotationOffset; 
			
			// Run an circumcircle test on the object, if true, then m_CircumRadius is used for collision detection
			bool m_DoCircumcircle;

			// local-space indices, at least 3
			std::vector<Tris> m_TrisMesh;

			Color m_Color;

	
		public :
		// Functions

			Object2D(SeraphimEngine::Geometery2D::Point position, std::unique_ptr<SeraphimEngine::Shape::BaseClass> shape,
				     const Color& color = { 0.1f, 0.0f, 0.0f, 0.1f });

			Object2D(const Object2D&) = delete;
			Object2D& operator = (const Object2D&) = delete;
			Object2D(Object2D&&) noexcept = default;
			Object2D& operator = (Object2D&&) noexcept = default;

			virtual ~Object2D() = default;

			SeraphimEngine::Geometery2D::Point GetPosition() const;
			
			void SetPosition(const float x, const float y);
			void SetPosition(const SeraphimEngine::Geometery2D::Point& position);

			void IncrementPosition(const SeraphimEngine::Geometery2D::Vector& deltaPosition);

			const SeraphimEngine::Geometery2D::Point& GetVertexLocal(std::size_t index) const;
			const SeraphimEngine::Geometery2D::Point& GetVertexGlobal(std::size_t index) const;
			
			
			const std::vector<SeraphimEngine::Geometery2D::Point>& GetVerticesLocal() const;
			std::vector<SeraphimEngine::Geometery2D::Point> GetVerticesGlobal() const;
			

			const std::vector<SeraphimEngine::Tris>& GetTrisMesh() const;


			float GetRotationRadians() const;
			float GetRotationDegrees() const;

			void SetRotationRadians(float rotation);
			void SetRotationDegrees(float rotation);

			void IncrementRotationRadians(float deltaRotation);
			void IncrementRotationDegrees(float deltaRotation);

			const SeraphimEngine::Geometery2D::Vector& GetRotationOffset() const;
			void SetRotationOffset(const SeraphimEngine::Geometery2D::Vector& offset);
			void IncrementRotationOffset(const SeraphimEngine::Geometery2D::Vector& deltaOffset);

			const SeraphimEngine::Color& GetColor() const;

			bool DoCircumcircle() const;
			void SetDoCircumcircle(bool doCircumcircle);

			SeraphimEngine::Geometery2D::Vector CalculateVector(float magnitude) const;

		protected:

			std::vector<SeraphimEngine::Tris> CalculateTrisMesh() const;

	};
}

