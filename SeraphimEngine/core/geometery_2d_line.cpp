
#include "geometery_2D_line.h"

namespace SeraphimEngine::Geometery2D
{

	Line::Line(const Point& start, const Point& end) : m_PointA(start),m_PointB(end) {}


	const Point& Line::GetPointA() const
	{ return m_PointA; }

	const Point& Line::GetPointB() const
	{ return m_PointB; }


	void Line::SetPointA(const Point& point)
	{ m_PointA = point; }

	void Line::SetPointB(const Point& point)
	{ m_PointB = point; }

	void Line::Set(const Point& pointA, const Point& pointB)
	{ m_PointA = pointA; m_PointB = pointB; }


	void Line::TranslatePointA(float x, float y)
	{ m_PointA.Translate(x, y); }

	void Line::TranslatePointA(const Vector& point)
	{ m_PointA.Translate(point); }

	void Line::TranslatePointB(float x, float y)
	{ m_PointB.Translate(x, y); }

	void Line::TranslatePointB(const Vector& point)
	{ m_PointB.Translate(point); }

	void Line::Translate(float x, float y)
	{ m_PointA.Translate(x, y); m_PointB.Translate(x, y); }

	void Line::Translate(float x1, float y1, float x2, float y2)
	{ m_PointA.Translate(x1, y1); m_PointB.Translate(x2, y2); }

	void Line::Translate(const Vector& point)
	{ m_PointA.Translate(point); m_PointB.Translate(point); }

	void Line::Translate(const Vector& pointA, const Vector& pointB)
	{ m_PointA.Translate(pointA); m_PointB.Translate(pointB); }

}


