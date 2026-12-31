#include "MetroidPrime/CGameSplineTimeData.hpp"

#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"

CGameSplineTimeDataManager::CGameSplineTimeDataManager() {}

CGameSplineTimeDataManager::~CGameSplineTimeDataManager() {}

void CGameSplineTimeDataManager::Rebuild(CStateManager& mgr, const ISplineMotionContext& context,
                                         const CMayaSpline& control) {
  const CPathControlGOC* path = context.GetPathControl(mgr);
  if (path != nullptr && path->GetSpline().GetMaxTime() > 0.f) {
    mTimeData.reset(NEW CGameSplineTimeData(context.GetUniqueId()));
    const bool looping = context.IsLooping();
    const bool reversesAtEnd = context.ReversesAtEnd();
    mTimeData->CalculateWaypointData(path->GetWaypointIds(), path->GetSpline(), control, looping, reversesAtEnd, mgr);
  }
}

void CGameSplineTimeDataManager::OnUpdate(CStateManager& mgr, const ISplineMotionContext& context,
                                          const CMayaSpline& control) {
  if (mTimeData.get() != nullptr) {
    const float time = context.GetTime();
    const bool reachedEnd = context.ReachedEndPoint();
    const bool movingForward = context.IsMovingForward();
    mTimeData->Update(time, reachedEnd, movingForward, control, mgr);
  }
}

CGameSplineTimeData* CGameSplineTimeDataManager::GameSplineTimeData() { return mTimeData.get(); }
