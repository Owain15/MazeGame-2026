
#pragma once

#include <cstdint>

namespace SeraphimEngine
{

	struct Tris
	{

		// Tris: Standard shorthand for triangles in 3D modeling
		//     - struct hold the vetecies by index to form a triangle.
		//     - index values can be used to look up vertice data when rendering an object

		uint32_t PointA;
		uint32_t PointB;
		uint32_t PointC;


		Tris(uint32_t pointA, uint32_t pointB, uint32_t pointC)
			: PointA(pointA), PointB(pointB), PointC(pointC){}
	};

	struct Vector2D
	{
		float x = 0.0f;
		float y = 0.0f;

		Vector2D operator + (const Vector2D& other) const
		{ return { x + other.x, y + other.y }; }

		Vector2D& operator += (const Vector2D& other) 
		{ x += other.x; y += other.y; return *this; }

	};

	struct Camera2D
	{
		float x = 0.0f;
		float y = 0.0f;
		float zoom = 1.0f;
	};

	struct Color 
	{ float red, green, blue, alpha; };
	
	struct Rect2D 
	{ 
		Vector2D position;
		float width;
		float height; 
	};


} // namespace SeraphimEngine