#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A corner of a track for the Spider Ball.
class CScriptSpiderBallWaypointMP1 : public CActorMP1 {
public:
  enum ECheckActiveWaypoint { kCAW_Check, kCAW_SkipCheck };

  CScriptSpiderBallWaypointMP1(const CEntityInfoMP1& info, const CTransform4f& xf, uint flags);
  ~CScriptSpiderBallWaypointMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;

  void BuildWaypointListAndBounds(CStateManager& mgr);
  void Reset();
  void AddPreviousWaypoint(TUniqueId id);
  void AddPointToTouchBounds(const CVector3f& point);
  TUniqueId NextWaypoint(const CStateManager& mgr, ECheckActiveWaypoint check) const;
  TUniqueId PreviousWaypoint(const CStateManager& mgr, ECheckActiveWaypoint check) const;
  void GetClosestPointAlongWaypoints(CStateManager& mgr, const CVector3f& ballCenter, float maxPointToBallDist,
                                     const CScriptSpiderBallWaypointMP1** closestWaypoint, CVector3f& closestPoint,
                                     CVector3f& deltaBetweenPoints, float deltaBetweenInterpDist,
                                     CVector3f& interpDeltaBetweenPoints) const;

private:
  uint mFlags;
  rstl::vector< TUniqueId > mPreviousWaypoints;
  rstl::optional_object< CAABox > mTouchBounds;

  friend struct SScriptSpiderBallWaypointMP1Layout;
};
struct SScriptSpiderBallWaypointMP1Layout {
  CHECK_OFFSETOF(CScriptSpiderBallWaypointMP1, mPreviousWaypoints, 0x1f0);
  CHECK_OFFSETOF(CScriptSpiderBallWaypointMP1, mTouchBounds, 0x200);
};
CHECK_SIZEOF(CScriptSpiderBallWaypointMP1, 0x240);
