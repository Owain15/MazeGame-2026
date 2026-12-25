
#include "collider.h"

#include <algorithm>
#include <limits>
#include <cmath>

namespace SeraphimEngine::Physics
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
	{ return Collider::GetCollision(ShapeA, ShapeB).has_value(); }

	bool Collider::Intersects(const SeraphimEngine::Object2D& objectA, const SeraphimEngine::Object2D& objectB)
	{ return Collider::GetCollision(objectA, objectB).has_value(); }


	std::optional<CollisionManifold> Collider::GetCollision(const std::vector<SeraphimEngine::Geometery2D::Point>& ShapeA, const std::vector<SeraphimEngine::Geometery2D::Point>& ShapeB)
	{
		using Point = SeraphimEngine::Geometery2D::Point;
		using Vector = SeraphimEngine::Geometery2D::Vector;

		if(ShapeA.size() < 3 || ShapeB.size() < 3)
		{ return std::nullopt; }

		float  minDepth = std::numeric_limits<float>::max();
		Vector minNormal{ 0.0f, 0.0f };

		const auto testAxies = [&](const std::vector<Point>& source)
			{
				for (size_t i = 0; i < source.size(); i++)
				{
					const auto& start = source[i];
					const auto& end = source[(i + 1) % source.size()];
					const float edgeX = end.GetX() - start.GetX();
					const float edgeY = end.GetY() - start.GetY();
					const float edgeLength = std::hypot(edgeX, edgeY);

					if (edgeLength < 1e-6f)
					{
						continue;
					}

					const float axisX = -edgeY / edgeLength;
					const float axisY = edgeX / edgeLength;

					const auto project = [axisX, axisY](const std::vector<Point>& shape)
						{
							float minium = shape[0].GetX() * axisX + shape[0].GetY() * axisY;
							float maximum = minium;

							for (const auto& point : shape)
							{
								const float projection = point.GetX() * axisX + point.GetY() * axisY;
								minium = std::min(minium, projection);
								maximum = std::max(maximum, projection);
							}

							return std::make_pair(minium, maximum);
						};

					const auto [minA, maxA] = project(ShapeA);
					const auto [minB, maxB] = project(ShapeB);

					if (maxA <= minB || maxB <= minA)
					{
						return false;
					}

					// Calculate penetration depth along this axis
					const float movePosative = maxB - minA;
					const float moveNegative = maxA - minB;
					const float depth = std::min(movePosative, moveNegative);

					if (depth < minDepth)
					{
						minDepth = depth;
						minNormal = (movePosative < moveNegative) ? Vector{ axisX,  axisY }
						: Vector{ -axisX, -axisY };
					}
				}

				return true;
			};

		if(!testAxies(ShapeA) || !testAxies(ShapeB))
		{ return std::nullopt; }

		return CollisionManifold{ minNormal, minDepth };
	}


	std::optional<CollisionManifold> Collider::GetCollision(const SeraphimEngine::Object2D& objectA, const SeraphimEngine::Object2D& objectB)
	{ return GetCollision(objectA.GetVerticesGlobal(), objectB.GetVerticesGlobal()); }
}

