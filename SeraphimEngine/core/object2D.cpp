
#include "object2D.h"

#include <stdexcept>
#include <cmath>

namespace SeraphimEngine
{

	Object2D::Object2D(const SeraphimEngine::Vector2D& position, const std::vector<SeraphimEngine::Vector2D>& vertices, const SeraphimEngine::Color& color)
		: m_Position(position), m_Rotation(0.0f), m_RotationOffset({0.0f, 0.0f}), m_Vertices(vertices), m_TrisMesh(CalculateTrisMesh()), m_Color(color) { }
	
	SeraphimEngine::Vector2D Object2D::GetPosition() const
	{ return m_Position; }

	void Object2D::SetPosition(const float x, const float y)
	{ SetPosition(SeraphimEngine::Vector2D{x,y}); }

	void Object2D::SetPosition(const SeraphimEngine::Vector2D& position)
	{ m_Position = position; }

	void Object2D::IncrementPosition(const SeraphimEngine::Vector2D& deltaPosition)
	{ m_Position += deltaPosition; }

	const std::vector<SeraphimEngine::Vector2D>& Object2D::GetVerticesLocal() const
	{ return m_Vertices; }

	std::vector<SeraphimEngine::Vector2D> Object2D::GetVerticesGlobal() const
	{
		std::vector<SeraphimEngine::Vector2D> globalVertices;
		globalVertices.reserve(m_Vertices.size());
		for (const auto& vertex : m_Vertices)
		{
			// Apply rotation and translation to each vertex
			const float x = vertex.x - m_RotationOffset.x;
			const float y = vertex.y - m_RotationOffset.y;
			
			const float rotatedX = x * cos(m_Rotation) - y * sin(m_Rotation);
			const float rotatedY = x * sin(m_Rotation) + y * cos(m_Rotation);
			
			globalVertices.emplace_back(
										 m_Position.x + m_RotationOffset.x + rotatedX, 
										 m_Position.y + m_RotationOffset.y + rotatedY
			                           );
		}
		return globalVertices;
	}
	
	const SeraphimEngine::Vector2D& Object2D::GetVertex(std::size_t index) const
	{ return m_Vertices.at(index); }

	std::vector<SeraphimEngine::Tris> Object2D::CalculateTrisMesh() const
	{
		std::vector<SeraphimEngine::Tris> trisMesh;
		const std::size_t vertexCount = m_Vertices.size();
		
		if (vertexCount < 3)
		{ throw std::invalid_argument("Object2D requires at least three vertices"); }
		
		uint32_t pointA = 0;
		uint32_t pointB = 0;
		uint32_t pointC = 1;

		for (std::size_t i = 0; i < vertexCount - 2; ++i)
		{
			pointB = (pointB + 1) % vertexCount;
			pointC = (pointC + 1) % vertexCount;
			
			trisMesh.emplace_back(SeraphimEngine::Tris(pointA, pointB, pointC));
		}
		
		return trisMesh;
	}

	const std::vector<SeraphimEngine::Tris>& Object2D::GetTrisMesh() const
	{
		return m_TrisMesh;
	}

	float Object2D::GetRotationRadians() const
	{ return m_Rotation; }

	float Object2D::GetRotationDegrees() const
	{ return m_Rotation * (180.0f / 3.14159265358979323846f); }

	void Object2D::SetRotationRadians(float rotation)
	{ m_Rotation = rotation; }

	void Object2D::SetRotationDegrees(float rotation)
	{ m_Rotation = rotation * (3.14159265358979323846f / 180.0f); }

	void Object2D::IncrementRotationRadians(float deltaRotation)
	{ m_Rotation += deltaRotation; }

	void Object2D::IncrementRotationDegrees(float deltaRotation)
	{ m_Rotation += deltaRotation * (3.14159265358979323846f / 180.0f); }

	const SeraphimEngine::Vector2D& Object2D::GetRotationOffset() const
	{ return m_RotationOffset; }

	void Object2D::SetRotationOffset(const SeraphimEngine::Vector2D& offset)
	{ m_RotationOffset = offset; }

	void Object2D::IncrementRotationOffset(const SeraphimEngine::Vector2D& deltaOffset)
	{ m_RotationOffset += deltaOffset; }

	const SeraphimEngine::Color& Object2D::GetColor() const
	{ return m_Color; }

	SeraphimEngine::Vector2D Object2D::CalculateVector(float distance) const
	{
		return SeraphimEngine::Vector2D{
										  distance * std::cos(m_Rotation),
										  distance * std::sin(m_Rotation)
									   };
	}

}

