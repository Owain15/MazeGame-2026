

#pragma once

namespace SeraphimEngine::Geometery2D
{
	class Vector
	{

		private:

			float m_X;
			float m_Y;

		public:

			Vector();
			Vector(float x, float y);

			virtual ~Vector() = default;


			float GetX() const;
			float GetY() const;


			void SetX(float x);
			void SetY(float y);
			void Set(float x, float y);


			void TranslateX(float x);
			void TranslateY(float y);
			void Translate(const Vector& vector);


			Vector operator  +  (const Vector& vector) const;
			Vector operator  -  (const Vector& vector) const;
			Vector operator  *  (float scalar) const;
			Vector operator  += (const Vector& vector);
			Vector operator  -= (const Vector& vector);
			bool operator  == (const Vector& vector) const;
			bool operator  != (const Vector& vector) const;


			static Vector CalculateVector(float angle, float magnitude, bool isRadians = true);

			float GetMagnitude() const;
			void SetMagnatude(float magnitude);

			float GetAngleInRadians() const;
			float GetAngleInDegrees() const;

	};

}
