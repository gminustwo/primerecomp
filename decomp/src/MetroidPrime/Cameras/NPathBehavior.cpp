#include "MetroidPrime/Cameras/NPathBehavior.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"

namespace NPathBehavior {

static const EComponentInterfaceType skTimerInterface = EComponentInterfaceType(0x862d63f4);

CPathOffset::CPathOffset(const SLdrPathOffset& data)
: mData(SLdrPathOffset::MakeCopy(data)), mTime(0.f) {}

void CPathOffset::Reset() { mTime = 0.f; }

void CPathOffset::Update(const ICameraTargetGOC* target, float dt, float position,
                         float lastPosition, bool forward) {
  if (target != nullptr && !target->GetTargetMotion().IsOnGround() && !mData.mUpdateInAir) {
    return;
  }
  float time;
  switch (GetMethod()) {
  case kM_Distance:
    time = position - lastPosition + mTime;
    break;
  case kM_Speed:
    if (!(dt > 0.f)) {
      return;
    }
    time = (position - lastPosition) * FastReciprocalF(dt);
    break;
  case kM_Direction:
    mTime = mData.mSpline.EvaluateAt(
        forward ? mData.mSpline.GetMaxTime() : mData.mSpline.GetMinTime(), nullptr);
    return;
  default:
    return;
  }
  const float first = mData.mSpline.GetMinTime();
  mTime = CMath::Clamp(first, time, mData.mSpline.GetMaxTime());
}

void get_compare_percentage(const CStateManager& mgr, const CGameCamera& camera,
                            const SCameraState& state, const CPathControlGOC* path,
                            const ICameraTargetGOC* target, EPositionMethod method,
                            float lastPercentage, float unused, float dt, float& percentage,
                            float& range) {
  switch (method) {
  case kPM_Target:
    if (path != nullptr && target != nullptr) {
      range = path->GetSpline().GetLength();
      if (!(range > 0.f)) {
        return;
      }
      const CVector3f position = target->GetLookAtPosition(mgr, camera);
      percentage = path->GetSpline().FindClosestLengthOnSpline(range * lastPercentage, position) *
                   FastReciprocalF(range);
    }
    break;
  case kPM_Timer:
    if (target != nullptr) {
      const CGameObjectComponent* component =
          mgr.GetObjectManager().GetComponentById(
              target->EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(),
                                                                    skTimerInterface));
      if (component != nullptr && component->GetInterfaceType() == skTimerInterface) {
        const ITimerGOC* timer = static_cast< const ITimerGOC* >(component);
        percentage = timer->GetTimePercentage();
        range = timer->GetTimeRange();
      }
    }
    break;
  case kPM_Camera:
    if (path != nullptr) {
      range = path->GetSpline().GetLength();
      percentage = path->GetSpline().FindClosestLengthOnSpline(range * lastPercentage,
                                                               state.mTransform.GetColumn(3)) *
                   FastReciprocalF(range);
    }
    break;
  }
}

} // namespace NPathBehavior
