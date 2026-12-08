
#include "object2D.h"

#include <stdexcept>

namespace SeraphimEngine
{

	Object2D::Object2D(const SeraphimEngine::Vector2D& position, const std::vector<SeraphimEngine::Vector2D>& vertices, const SeraphimEngine::Color& color)
		: m_Position(position), m_Vertices(vertices), m_TrisMesh(CalculateTrisMesh()), m_Color(color){}
	
	SeraphimEngine::Vector2D Object2D::GetPosition() const
	{ return m_Position; }

	void Object2D::SetPosition(const float x, const float y)
	{ SetPosition(SeraphimEngine::Vector2D{x,y}); }

	void Object2D::SetPosition(const SeraphimEngine::Vector2D& position)
	{ m_Position = position; }

	void Object2D::IncrementPosition(const SeraphimEngine::Vector2D& deltaPosition)
	{
		m_Position.x += deltaPosition.x;
		m_Position.y += deltaPosition.y;
	}

	const std::vector<SeraphimEngine::Vector2D>& Object2D::GetVertices() const
	{ return m_Vertices; }
	
	const SeraphimEngine::Vector2D& Object2D::GetVertex(std::size_t index) const
	{ return m_Vertices.at(index); }

	const SeraphimEngine::Color& Object2D::GetColor() const
	{ return m_Color; }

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

}

