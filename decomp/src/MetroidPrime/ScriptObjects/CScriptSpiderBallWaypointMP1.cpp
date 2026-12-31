#include "MetroidPrime/ScriptObjects/CScriptSpiderBallWaypointMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptSpiderBallWaypointMP1::CScriptSpiderBallWaypointMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                                           uint flags)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(), kInvalidUniqueId)
, mFlags(flags) {}

CScriptSpiderBallWaypointMP1::~CScriptSpiderBallWaypointMP1() {}

void* CScriptSpiderBallWaypointMP1::TypesMatch(int type) const {
  return type == kTI_CScriptSpiderBallWaypointMP1 ? const_cast< CScriptSpiderBallWaypointMP1* >(this)
                                                  : CActorMP1::TypesMatch(type);
}

void CScriptSpiderBallWaypointMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_InitializedInArea:
    BuildWaypointListAndBounds(mgr);
    break;
  case kSM_Arrived:
    if (GetActive()) {
      SendScriptMsgs(kSS_Arrived, mgr, kSM_None);
    }
    break;
  default:
    break;
  }
}

void CScriptSpiderBallWaypointMP1::BuildWaypointListAndBounds(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  int numNext = 0;
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Next, true)) {
      continue;
    }
    const TUniqueId id = logic.GetIdForScript(it->GetTarget());
    if (id != kInvalidUniqueId) {
      static_cast< CScriptSpiderBallWaypointMP1* >(logic.ObjectById(id))->AddPreviousWaypoint(GetUniqueId());
      ++numNext;
    }
  }
  if (numNext == 0) {
    AddPointToTouchBounds(GetTranslation());
    return;
  }

  // The last one of the track has the bounds of it all.
  CScriptSpiderBallWaypointMP1* last = this;
  while (last->NextWaypoint(mgr, kCAW_SkipCheck) != kInvalidUniqueId) {
    last = static_cast< CScriptSpiderBallWaypointMP1* >(logic.ObjectById(last->NextWaypoint(mgr, kCAW_SkipCheck)));
  }
  last->AddPointToTouchBounds(GetTranslation());
}

void CScriptSpiderBallWaypointMP1::Reset() {
  mTouchBounds.clear();
  mPreviousWaypoints.clear();
}

void CScriptSpiderBallWaypointMP1::AddPreviousWaypoint(TUniqueId id) {
  if (mPreviousWaypoints.size() == mPreviousWaypoints.capacity()) {
    mPreviousWaypoints.reserve(mPreviousWaypoints.capacity() == 0 ? 4 : mPreviousWaypoints.capacity() * 2);
  }
  mPreviousWaypoints.push_back(id);
}

void CScriptSpiderBallWaypointMP1::AddPointToTouchBounds(const CVector3f& point) {
  if (!mTouchBounds.valid()) {
    mTouchBounds = CAABox(point, point);
  } else {
    mTouchBounds->AccumulateBounds(point);
  }
}

[[gnu::noinline]] TUniqueId CScriptSpiderBallWaypointMP1::NextWaypoint(const CStateManager& mgr, ECheckActiveWaypoint check) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Next, true)) {
      continue;
    }
    const TUniqueId id = logic.GetIdForScript(it->GetTarget());
    if (const CEntityMP1* const waypoint = logic.GetObjectById(id)) {
      if (check == kCAW_SkipCheck) {
        return id;
      } else if (waypoint->GetActive()) {
        return id;
      }
    }
  }
  return kInvalidUniqueId;
}

TUniqueId CScriptSpiderBallWaypointMP1::PreviousWaypoint(const CStateManager& mgr, ECheckActiveWaypoint check) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (int i = 0; i < mPreviousWaypoints.size(); ++i) {
    const CEntityMP1* const waypoint = logic.GetObjectById(mPreviousWaypoints[i]);
    if (waypoint != nullptr && (check == kCAW_SkipCheck || waypoint->GetActive())) {
      return mPreviousWaypoints[i];
    }
  }
  return kInvalidUniqueId;
}

void CScriptSpiderBallWaypointMP1::GetClosestPointAlongWaypoints(
    CStateManager& mgr, const CVector3f& ballCenter, float maxPointToBallDist,
    const CScriptSpiderBallWaypointMP1** closestWaypoint, CVector3f& closestPoint, CVector3f& deltaBetweenPoints,
    float deltaBetweenInterpDist, CVector3f& interpDeltaBetweenPoints) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const auto waypointById = [&logic](TUniqueId id) {
    return static_cast< const CScriptSpiderBallWaypointMP1* >(logic.GetObjectById(id));
  };

  const CScriptSpiderBallWaypointMP1* waypoint = this;
  while (waypoint->PreviousWaypoint(mgr, kCAW_SkipCheck) != kInvalidUniqueId) {
    waypoint = waypointById(waypoint->PreviousWaypoint(mgr, kCAW_SkipCheck));
  }

  float minDistSq = maxPointToBallDist * maxPointToBallDist;
  CVector3f lastPoint = waypoint->GetTranslation();
  CVector3f lastDelta(0.f, 0.f, 0.f);
  bool segment = waypoint->GetActive();
  for (;;) {
    if (waypoint->NextWaypoint(mgr, kCAW_Check) != kInvalidUniqueId) {
      const CScriptSpiderBallWaypointMP1* const previous = waypoint;
      waypoint = waypointById(waypoint->NextWaypoint(mgr, kCAW_Check));
      const CVector3f nextPoint = waypoint->GetTranslation();
      if (segment) {
        const CVector3f toBall = ballCenter - lastPoint;
        const CVector3f delta = nextPoint - lastPoint;
        if (previous->PreviousWaypoint(mgr, kCAW_Check) == kInvalidUniqueId) {
          lastDelta = delta;
        }
        const float distSq = toBall.MagSquared();
        if (distSq < minDistSq) {
          minDistSq = distSq;
          closestPoint = lastPoint;
          deltaBetweenPoints = delta;
          interpDeltaBetweenPoints = (lastDelta.AsNormalized() + delta.AsNormalized()) * 0.5f;
          *closestWaypoint = waypoint;
        }

        const float along = CVector3f::Dot(toBall, delta);
        if (along >= 0.f) {
          const float t = along / delta.MagSquared();
          if (t < 1.f) {
            const CVector3f projected = CVector3f::Lerp(lastPoint, nextPoint, t);
            const float projectedDistSq = (ballCenter - projected).MagSquared();
            if (projectedDistSq < minDistSq) {
              minDistSq = projectedDistSq;
              closestPoint = projected;
              deltaBetweenPoints = delta;
              *closestWaypoint = waypoint;
              interpDeltaBetweenPoints = deltaBetweenPoints;
              float dist = (lastPoint - projected).Magnitude();
              if (dist < deltaBetweenInterpDist * deltaBetweenInterpDist) { // squared in the game, too
                const CVector3f middle = (lastDelta.AsNormalized() + delta.AsNormalized()) * 0.5f;
                interpDeltaBetweenPoints =
                    CVector3f::Lerp(middle, delta.AsNormalized(), dist / deltaBetweenInterpDist);
              } else if (waypoint->NextWaypoint(mgr, kCAW_Check) != kInvalidUniqueId) {
                dist = (projected - nextPoint).Magnitude();
                if (dist < deltaBetweenInterpDist) {
                  const CScriptSpiderBallWaypointMP1* const next =
                      waypointById(waypoint->NextWaypoint(mgr, kCAW_Check));
                  const CVector3f nextDelta = next->GetTranslation() - nextPoint;
                  const CVector3f middle = (nextDelta.AsNormalized() + delta.AsNormalized()) * 0.5f;
                  interpDeltaBetweenPoints =
                      CVector3f::Lerp(middle, delta.AsNormalized(), dist / deltaBetweenInterpDist);
                }
              }
            }
          }
        }
        lastDelta = delta;
      }
      lastPoint = nextPoint;
      segment = true;
    } else if (waypoint->NextWaypoint(mgr, kCAW_SkipCheck) != kInvalidUniqueId) {
      waypoint = waypointById(waypoint->NextWaypoint(mgr, kCAW_SkipCheck));
      segment = false;
    } else {
      break;
    }
  }

  if ((ballCenter - lastPoint).MagSquared() < minDistSq) {
    closestPoint = lastPoint;
    if (waypoint->PreviousWaypoint(mgr, kCAW_Check) != kInvalidUniqueId) {
      waypoint = waypointById(waypoint->PreviousWaypoint(mgr, kCAW_Check));
      deltaBetweenPoints = lastPoint - waypoint->GetTranslation();
      interpDeltaBetweenPoints = deltaBetweenPoints;
    }
    *closestWaypoint = waypoint;
  }
}

void CScriptSpiderBallWaypointMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager&) const {}

void CScriptSpiderBallWaypointMP1::Render(const CStateManager& mgr) const { CActorMP1::Render(mgr); }

rstl::optional_object< CAABox > CScriptSpiderBallWaypointMP1::GetTouchBounds() const { return mTouchBounds; }
