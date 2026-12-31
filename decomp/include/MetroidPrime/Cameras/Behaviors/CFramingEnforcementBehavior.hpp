#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrFramingEnforcementBehaviorData;

class CFramingEnforcementBehavior : public CCameraBehavior {
public:
  CFramingEnforcementBehavior(const SLdrFramingEnforcementBehaviorData& data);
  ~CFramingEnforcementBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void EnforceScreenspaceRules(const CStateManager& mgr, const CGameCamera& camera,
                               SCameraState& state);

  const SLdrFramingEnforcementBehaviorData& mData;
};
CHECK_SIZEOF(CFramingEnforcementBehavior, 0x18);
