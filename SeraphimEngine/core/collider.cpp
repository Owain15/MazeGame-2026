
#include "collider.h"

#include <algorithm>
#include <cmath>

namespace SeraphimEngine
{

	bool Collider::Intersects(const SeraphimEngine::Vector2D& LineA_Point1, const SeraphimEngine::Vector2D& LineA_Point2,
		                      const SeraphimEngine::Vector2D& LineB_Point1, const SeraphimEngine::Vector2D& LineB_Point2)
	{
		constexpr float epsilon = 1e-6f;

		const auto cross = [](const SeraphimEngine::Vector2D& p,
			const SeraphimEngine::Vector2D& q,
			const SeraphimEngine::Vector2D& r)
			{
				return (q.x - p.x) * (r.y - p.y)
					 - (q.y - p.y) * (r.x - p.x);
			};

		const auto onSegment = [epsilon](const SeraphimEngine::Vector2D& p,
			const SeraphimEngine::Vector2D& q,
			const SeraphimEngine::Vector2D& r)
			{
				return q.x >= (std::min)(p.x, r.x) - epsilon
					&& q.x <= (std::max)(p.x, r.x) + epsilon
					&& q.y >= (std::min)(p.y, r.y) - epsilon
					&& q.y <= (std::max)(p.y, r.y) + epsilon;
			};

		const float o1 = cross(LineA_Point1, LineA_Point2, LineB_Point1);
		const float o2 = cross(LineA_Point1, LineA_Point2, LineB_Point2);
		const float o3 = cross(LineB_Point1, LineB_Point2, LineA_Point1);
		const float o4 = cross(LineB_Point1, LineB_Point2, LineA_Point2);

		// Segments cross properly.
		if (((o1 > epsilon && o2 < -epsilon) || (o1 < -epsilon && o2 > epsilon))
		 && ((o3 > epsilon && o4 < -epsilon) || (o3 < -epsilon && o4 > epsilon)))
		{ return true; }

		// Collinear or endpoint-touching cases.
		return (std::fabs(o1) <= epsilon && onSegment(LineA_Point1, LineB_Point1, LineA_Point2))
			|| (std::fabs(o2) <= epsilon && onSegment(LineA_Point1, LineB_Point2, LineA_Point2))
			|| (std::fabs(o3) <= epsilon && onSegment(LineB_Point1, LineA_Point1, LineB_Point2))
			|| (std::fabs(o4) <= epsilon && onSegment(LineB_Point1, LineA_Point2, LineB_Point2));

	}

	bool Collider::Intersects(const std::vector<SeraphimEngine::Vector2D>& ShapeA, const SeraphimEngine::Vector2D PositionA,
		const std::vector<SeraphimEngine::Vector2D>& ShapeB, const SeraphimEngine::Vector2D PositionB)
	{
		if (ShapeA.size() < 2 || ShapeB.size() < 2)
		{ return false; }

		for(size_t indexA = 0; indexA < ShapeA.size(); indexA++)
		{ 
			const auto lineA_Point1 = (PositionA + ShapeA[ indexA ]);
			const auto lineA_Point2 = (PositionA + ShapeA[(indexA + 1) % ShapeA.size()]);

			for (size_t indexB = 0; indexB < ShapeB.size(); indexB++)
			{
				const auto lineB_Point1 = (PositionB + ShapeB[ indexB ]);
				const auto lineB_Point2 = (PositionB + ShapeB[(indexB + 1) % ShapeB.size()]);

				if (Intersects(lineA_Point1, lineA_Point2, lineB_Point1, lineB_Point2))
				{ return true; }
			}
		}

		// no intersect found
		return false;
	}

	bool Collider::Intersects(const SeraphimEngine::Object2D& objectA, const SeraphimEngine::Object2D& objectB)
	{
		return Intersects(objectA.GetVertices(), objectA.GetPosition(),
		                  objectB.GetVertices(), objectB.GetPosition());
	}

	bool Collider::Intersects(const std::vector<SeraphimEngine::Vector2D>& ShapeA, const SeraphimEngine::Vector2D PositionA,
		                      const SeraphimEngine::Object2D& objectB)
	{
		return Intersects(ShapeA, PositionA,
			              objectB.GetVertices(), objectB.GetPosition());
	}


}

