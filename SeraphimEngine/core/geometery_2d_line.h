
#pragma once

#include "geometery_2d_point.h"
#include "geometery_2d_vector.h"

namespace SeraphimEngine::Geometery2D
{

	class Line
	{
	
		private:
		// Properties

			Point m_PointA;
			Point m_PointB;
	
		public:
		// Functions

			Line(const Point& start, const Point& end);
			virtual ~Line() = default;


			const Point& GetPointA() const;
			const Point& GetPointB() const;


			void SetPointA(const Point& point);
			void SetPointB(const Point& point);
			void Set(const Point& pointA, const Point& pointB);

			void TranslatePointA(float x, float y);
			void TranslatePointA(const Vector& point);

			void TranslatePointB(float x, float y);
			void TranslatePointB(const Vector& point);

			void Translate(float x, float y);
			void Translate(float x1, float y1, float x2, float y2);
			void Translate(const Vector& point);
			void Translate(const Vector& pointA, const Vector& pointB);

			float Length() const;

			float AngleRadians() const;
			float AngleDegrees() const;

	};

}