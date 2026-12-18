

#pragma once

#include "shape_baseClass.h"

namespace SeraphimEngine::Shape
{
	class Square : public SeraphimEngine::Shape::BaseClass
	{

		private:

			float m_Width;
			float m_Height;
		
		public:
			Square(float size);
			Square(float width, float height);
			
			virtual ~Square() = default;

			float GetWidth();
			float GetHeight();

			void SetWidth(const float width);
			void SetHeight(const float height);

			void SetWidthAndHeight(const float size);
			void SetWidthAndHeight(const float width, const float height);

		private:

			void CalculateVertacies();



	};
}