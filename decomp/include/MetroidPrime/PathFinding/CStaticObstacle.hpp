#pragma once

#include "Kyoto/Math/CPlane2D.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// An edge of the navigation mesh, seen from something that moves near it.
class CStaticObstacle {
public:
  struct SCAEdge {
    inline SCAEdge(const CVector3f& start, const CVector3f& end, int startNode, int endNode)
    : mStart(start), mEnd(end), mStartNode(startNode), mEndNode(endNode) {}

    CVector3f mStart;
    CVector3f mEnd;
    int mStartNode; // in the area's file; the names are guesses
    int mEndNode;
  };

  CStaticObstacle(const SCAEdge& edge, const CVector2f& position, float radius, float time);
  ~CStaticObstacle();

  // The velocities that keep it away from the edge for as long. False when there is no such line.
  bool CalculateEdgeHalfPlane(CPlane2D& plane) const;

private:
  CVector2f mStart; // from the position
  CVector2f mEnd;
  CVector2f x10_;
  CVector2f x18_;
  float mRadius;
  float mTime;
};
CHECK_SIZEOF(CStaticObstacle::SCAEdge, 0x20);
CHECK_SIZEOF(CStaticObstacle, 0x28);
