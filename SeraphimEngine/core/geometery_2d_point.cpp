

#include "geometery_2D_point.h"

namespace SeraphimEngine::Geometery2D
{
	Point::Point() : m_X(0.0f), m_Y(0.0f) {}

	Point::Point(float x, float y) : m_X(x), m_Y(y) {}


	float Point::GetX() const
	{ return m_X; }

	float Point::GetY() const
	{ return m_Y; }
	


	void Point::SetX(float x)
	{ m_X = x; }
	
	void Point::SetY(float y)
	{ m_Y = y; }
	
	void Point::Set(float x, float y)
	{ m_X = x; m_Y = y; }



	void Point::TranslateX(float x)
	{ m_X += x; }

	void Point::TranslateY(float y)
	{ m_Y += y; }

	void Point::Translate(float x, float y)
	{ m_X += x; m_Y += y; }

	void Point::Translate(const Vector& vector)
	{ m_X += vector.GetX(); m_Y += vector.GetY(); }



	bool Point::operator == (const Point& other) const
	{ return (m_X == other.GetX()) && (m_Y == other.GetY()); }

	bool Point::operator != (const Point& other) const
	{ return !(*this == other); }

	Point Point::operator + (const Vector& vector) const
	{ return Point(m_X + vector.GetX(), m_Y + vector.GetY()); }

	Point Point::operator - (const Vector& vector) const
	{ return Point(m_X - vector.GetX(), m_Y - vector.GetY()); }

	Point Point::operator += (const Vector& vector) 
	{ m_X += vector.GetX(); m_Y += vector.GetY(); return *this; }

	Point Point::operator -= (const Vector& vector) 
	{ m_X -= vector.GetX(); m_Y -= vector.GetY(); return *this; }

}