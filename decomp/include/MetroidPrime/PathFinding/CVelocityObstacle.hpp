#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// The velocities, relative to something round, that lead into it within some time: a disc and the shadow behind it. Its
// edge is a part of the circle and the two tangents through the origin.
class CVelocityObstacle {
public:
  // The names are guesses.
  struct SEdgePoint {
    CVector2f mPoint;
    CVector2f mNormal; // points out of it
  };

  CVelocityObstacle(const CVector2f& position, float radius, float time);
  ~CVelocityObstacle();

  rstl::optional_object< SEdgePoint > CalculateClosestEdgePoint(const CVector2f& velocity) const;

private:
  // How many there are: 0, 1 (both are set) or 2.
  int CalculateTangentPoints(CVector2f& first, CVector2f& second) const;
  SEdgePoint CalculateClosestEdgePointWithSingleTangent(const CVector2f& velocity, const CVector2f& tangentPoint) const;
  SEdgePoint CalculateClosestEdgePointWithDoubleTangent(const CVector2f& velocity, const CVector2f& first,
                                                        const CVector2f& second) const;
  CVector2f GetDiscPosition() const;
  float GetDiscRadius() const;
  bool IsOverlapping() const;

  CVector2f mPosition; // the names of the fields are guesses
  float mRadius;
  float mTime;
};
CHECK_SIZEOF(CVelocityObstacle, 0x10);
