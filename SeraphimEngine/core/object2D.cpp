
#include "object2D.h"

#include <stdexcept>
#include <cmath>

namespace SeraphimEngine
{

	Object2D::Object2D(SeraphimEngine::Geometery2D::Point position, std::unique_ptr<SeraphimEngine::Shape::BaseClass> shape, const Color& color)
		: m_Shape(std::move(shape)),
		  m_Position(position),
		  m_Rotation(0.0f),
		  m_RotationOffset{ 0.0f, 0.0f },
		  m_DoCircumcircle(false),
		  m_Color(color)
	{
		m_TrisMesh = CalculateTrisMesh();
	}

	SeraphimEngine::Geometery2D::Point Object2D::GetPosition() const
	{ return m_Position; }

	void Object2D::SetPosition(const float x, const float y)
	{ SetPosition(SeraphimEngine::Geometery2D::Point{x,y}); }

	void Object2D::SetPosition(const SeraphimEngine::Geometery2D::Point& position)
	{ m_Position = position; }

	void Object2D::IncrementPosition(const SeraphimEngine::Geometery2D::Vector& deltaPosition)
	{ m_Position += deltaPosition; }

	const std::vector<SeraphimEngine::Geometery2D::Point>& Object2D::GetVerticesLocal() const
	{ return m_Shape->GetVertices(); }

	std::vector<SeraphimEngine::Geometery2D::Point> Object2D::GetVerticesGlobal() const
	{
		const std::vector< SeraphimEngine::Geometery2D::Point>& localVertices = GetVerticesLocal();

		std::vector<SeraphimEngine::Geometery2D::Point> globalVertices;
		globalVertices.reserve(localVertices.size());

		for (size_t i = 0; i < localVertices.size(); ++i)
		{
			globalVertices.emplace_back(GetVertexGlobal(i));
		}

		return globalVertices;
	
	}
	
	const SeraphimEngine::Geometery2D::Point& Object2D::GetVertexLocal(std::size_t index) const
	{
		if(index < 0 || index >= m_Shape->GetVertexCount())
		{ throw std::out_of_range("Index out of bounds"); }

		return m_Shape->GetVertex(index);
	}

	const SeraphimEngine::Geometery2D::Point& Object2D::GetVertexGlobal(std::size_t index) const
	{
		const auto& localVertex = GetVertexLocal(index);
		
		// Apply rotation and translation to the vertex
		const float x = localVertex.GetX() - m_RotationOffset.GetX();
		const float y = localVertex.GetY() - m_RotationOffset.GetY();

		const float rotatedX = x * cos(m_Rotation) - y * sin(m_Rotation);
		const float rotatedY = x * sin(m_Rotation) + y * cos(m_Rotation);

		static SeraphimEngine::Geometery2D::Point globalVertex;
		
		globalVertex.SetX(m_Position.GetX() + m_RotationOffset.GetX() + rotatedX);
		globalVertex.SetY(m_Position.GetY() + m_RotationOffset.GetY() + rotatedY);
		
		return globalVertex;
	}

	std::vector<SeraphimEngine::Tris> Object2D::CalculateTrisMesh() const
	{
		std::vector<SeraphimEngine::Tris> trisMesh;
		const int vertexCount = m_Shape->GetVertexCount();
		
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

	const SeraphimEngine::Geometery2D::Vector& Object2D::GetRotationOffset() const
	{ return m_RotationOffset; }

	void Object2D::SetRotationOffset(const SeraphimEngine::Geometery2D::Vector& offset)
	{ m_RotationOffset = offset; }

	void Object2D::IncrementRotationOffset(const SeraphimEngine::Geometery2D::Vector& deltaOffset)
	{ m_RotationOffset += deltaOffset; }

	const SeraphimEngine::Color& Object2D::GetColor() const
	{ return m_Color; }

	bool Object2D::DoCircumcircle() const
	{ return m_DoCircumcircle; }

	void Object2D::SetDoCircumcircle(bool doCircumcircle)
	{ m_DoCircumcircle = doCircumcircle; }

	SeraphimEngine::Geometery2D::Vector Object2D::CalculateVector(float magnitude) const
	{ return SeraphimEngine::Geometery2D::Vector::CalculateVector(m_Rotation, magnitude); }

}

