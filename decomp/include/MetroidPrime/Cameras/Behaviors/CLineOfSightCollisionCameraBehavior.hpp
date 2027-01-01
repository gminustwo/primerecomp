#pragma once

#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"

class CVector3f;
class ICollisionFilter;
struct SLdrLineOfSightCollisionBehaviorData;

class CLineOfSightCollisionCameraBehavior : public CCameraBehavior {
public:
  CLineOfSightCollisionCameraBehavior(const SLdrLineOfSightCollisionBehaviorData& data);
  ~CLineOfSightCollisionCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

  static bool TryGetLineOfSightPosition(CStateManager& mgr, const CGameCamera& camera,
                                        const SCameraState& state, float radius,
                                        const ICollisionFilter& filter,
                                        NCameraTarget::ELookAtType lookAtType,
                                        const CVector3f& offset, CVector3f& position);

private:
  const SLdrLineOfSightCollisionBehaviorData& mData;
  CIncludeExcludeCollisionFilter mFilter;
  float mTimeLeft; // until the camera moves in
};
CHECK_SIZEOF(CLineOfSightCollisionCameraBehavior, 0x48);
