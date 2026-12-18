

#include "geometery_2D_vector.h"

#include <cmath>

namespace SeraphimEngine::Geometery2D
{

	Vector::Vector() : m_X(0.0f), m_Y(0.0f) {}

	Vector::Vector(float x, float y) : m_X(x), m_Y(y) {}



	float Vector::GetX() const
	{ return m_X; }

	float Vector::GetY() const
	{ return m_Y; }


	void Vector::SetX(float x)
	{ m_X = x; }

	void Vector::SetY(float y)
	{ m_Y = y; }

	void Vector::Set(float x, float y)
	{ m_X = x;   m_Y = y; }


	void Vector::TranslateX(float x)
	{ m_X += x; }

	void Vector::TranslateY(float y)
	{ m_Y += y; }

	void Vector::Translate(const Vector& vector)
	{ m_X += vector.GetX(); m_Y += vector.GetY(); }


	Vector Vector::operator + (const Vector& vector) const
	{ return Vector(m_X + vector.GetX(), m_Y + vector.GetY()); }

	Vector Vector::operator - (const Vector& vector) const
	{ return Vector(m_X - vector.GetX(), m_Y - vector.GetY()); }

	Vector Vector::operator * (float scalar) const
	{ return Vector(m_X * scalar, m_Y * scalar); }

	Vector Vector::operator += (const Vector& vector)
	{ m_X += vector.GetX(); m_Y += vector.GetY(); return *this; }

	Vector Vector::operator -= (const Vector& vector)
	{ m_X -= vector.GetX(); m_Y -= vector.GetY(); return *this; }

	bool Vector::operator == (const Vector& vector) const
	{ return (m_X == vector.GetX() && m_Y == vector.GetY()); }

	bool Vector::operator != (const Vector& vector) const
	{ return (m_X != vector.GetX() || m_Y != vector.GetY()); }


	Vector Vector::CalculateVector(float angle, float magnitude, bool isRadians)
	{
		if (!isRadians)
		{ angle = angle * (3.14159265358979323846f / 180.0f); }
		
		float x = magnitude * std::cos(angle);
		float y = magnitude * std::sin(angle);
	
		return Vector(x, y);
	}

	float Vector::GetMagnitude() const
	{ return std::sqrt((m_X * m_X) + (m_Y * m_Y)); }

	void Vector::SetMagnatude(float magnitude)
	{
		const float currentMagnitude = GetMagnitude();

		if(currentMagnitude == 0.0f)
		{ return; }

		const float scale = magnitude / currentMagnitude;

		m_X *= scale;
		m_Y *= scale;

	}


	float Vector::GetAngleInRadians() const
	{ return std::atan2(m_Y, m_X); }

	float Vector::GetAngleInDegrees() const
	{ return GetAngleInRadians() * (180.0f / 3.14159265358979323846f); }

}
