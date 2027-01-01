#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CStateManager;
class CTransform4f;
class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptSpiderBallWaypointMP1 : public CEntityMP1 {
public:
  CScriptSpiderBallWaypointMP1(const CEntityInfoMP1& info, const CTransform4f& xf, uint flags);
  ~CScriptSpiderBallWaypointMP1() override;
  void GetClosestPointAlongWaypoints(CStateManager& mgr, const CVector3f& ballCenter, float maxPointToBallDist,
                                     const CScriptSpiderBallWaypointMP1** closestWaypoint, CVector3f& closestPoint,
                                     CVector3f& deltaBetweenPoints, float deltaBetweenInterpDist,
                                     CVector3f& interpDeltaBetweenPoints) const;

private:
  char x20_[0x220];
};
CHECK_SIZEOF(CScriptSpiderBallWaypointMP1, 0x240);
