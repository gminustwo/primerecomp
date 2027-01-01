#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrMP1CameraBehaviorData;

// Does what the camera of the GameCube game's own manager does.
class CMP1CameraBehavior : public CCameraBehavior {
public:
  CMP1CameraBehavior(const SLdrMP1CameraBehaviorData& data);
  ~CMP1CameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrMP1CameraBehaviorData& mData;
};
CHECK_SIZEOF(CMP1CameraBehavior, 0x18);
