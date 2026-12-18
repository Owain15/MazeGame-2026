
#include "collider.h"

#include <algorithm>
#include <cmath>

namespace SeraphimEngine
{

	bool Collider::Intersects(const SeraphimEngine::Geometery2D::Point& LineA_Point1, const SeraphimEngine::Geometery2D::Point& LineA_Point2,
		                      const SeraphimEngine::Geometery2D::Point& LineB_Point1, const SeraphimEngine::Geometery2D::Point& LineB_Point2)
	{
		constexpr float epsilon = 1e-6f;

		const auto cross = [](const SeraphimEngine::Geometery2D::Point& p,
			const SeraphimEngine::Geometery2D::Point& q,
			const SeraphimEngine::Geometery2D::Point& r)
			{
				return (q.GetX() - p.GetX()) * (r.GetY() - p.GetY())
					 - (q.GetY() - p.GetY()) * (r.GetX() - p.GetX());
			};

		const auto onSegment = [epsilon](const SeraphimEngine::Geometery2D::Point& p,
			const SeraphimEngine::Geometery2D::Point& q,
			const SeraphimEngine::Geometery2D::Point& r)
			{
				return q.GetX() >= (std::min)(p.GetX(), r.GetX()) - epsilon
					&& q.GetX() <= (std::max)(p.GetX(), r.GetX()) + epsilon
					&& q.GetY() >= (std::min)(p.GetY(), r.GetY()) - epsilon
					&& q.GetY() <= (std::max)(p.GetY(), r.GetY()) + epsilon;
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

	bool Collider::Intersects(const SeraphimEngine::Geometery2D::Line& LineA, const SeraphimEngine::Geometery2D::Line& LineB)
	{ return Intersects(LineA.GetPointA(), LineA.GetPointB(), LineB.GetPointA(), LineB.GetPointB()); }

	bool Collider::Intersects(const std::vector<SeraphimEngine::Geometery2D::Point>& ShapeA, const std::vector<SeraphimEngine::Geometery2D::Point>& ShapeB)
	{
		if (ShapeA.size() < 2 || ShapeB.size() < 2)
		{ return false; }

		for(size_t indexA = 0; indexA < ShapeA.size(); indexA++)
		{ 
			const auto lineA_Point1 = (ShapeA[ indexA ]);
			const auto lineA_Point2 = (ShapeA[(indexA + 1) % ShapeA.size()]);

			for (size_t indexB = 0; indexB < ShapeB.size(); indexB++)
			{
				const auto lineB_Point1 = (ShapeB[ indexB ]);
				const auto lineB_Point2 = (ShapeB[(indexB + 1) % ShapeB.size()]);

				if (Intersects(lineA_Point1, lineA_Point2, lineB_Point1, lineB_Point2))
				{ return true; }
			}
		}

		// no intersect found
		return false;
	}

	bool Collider::Intersects(const SeraphimEngine::Object2D& objectA, const SeraphimEngine::Object2D& objectB)
	{ return Intersects(objectA.GetVerticesGlobal(), objectB.GetVerticesGlobal()); }




}

