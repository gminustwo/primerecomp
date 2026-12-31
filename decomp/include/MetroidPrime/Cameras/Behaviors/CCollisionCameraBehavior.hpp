#pragma once

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrCollisionBehaviorData;

class CCollisionCameraBehavior : public CCameraBehavior {
public:
  CCollisionCameraBehavior(const SLdrCollisionBehaviorData& data);
  ~CCollisionCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrCollisionBehaviorData& mData;
  CIncludeExcludeCollisionFilter mFilter;
  CCollidableSphere mSphere; // around the camera, a little larger than the data says
};
CHECK_SIZEOF(CCollisionCameraBehavior, 0x80);
