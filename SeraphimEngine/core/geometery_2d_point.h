
#pragma once 

#include "geometery_2D_vector.h"

namespace SeraphimEngine::Geometery2D
{

	class Point
	{

		private:

			float m_X;
			float m_Y;
		
		public:

			Point();
			Point(float x, float y);

			virtual ~Point() = default;
		

			float GetX() const;
			float GetY() const;
			
			
			void SetX(float x);
			void SetY(float y);
			void Set(float x, float y);


			void TranslateX(float x);
			void TranslateY(float y);
			void Translate(float x, float y);
			void Translate(const Vector& vector);
	

			bool operator == (const Point&) const;
			bool operator != (const Point&) const;

			Point operator  + (const Vector&) const;
			Point operator  - (const Vector&) const;
			Point operator += (const Vector&);
			Point operator -= (const Vector&);


	};

}