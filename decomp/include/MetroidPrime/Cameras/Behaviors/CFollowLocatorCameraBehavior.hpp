#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/optional_object.hpp"

struct SLdrFollowLocatorCameraBehaviorData;

class CFollowLocatorCameraBehavior : public CCameraBehavior {
public:
  CFollowLocatorCameraBehavior(const SLdrFollowLocatorCameraBehaviorData& data);
  ~CFollowLocatorCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void UpdateCameraTransform(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) const;
  rstl::optional_object< CTransform4f > GetLocatorTransform(const CStateManager& mgr, TUniqueId id) const;

  const SLdrFollowLocatorCameraBehaviorData& mData;
};
CHECK_SIZEOF(CFollowLocatorCameraBehavior, 0x18);
