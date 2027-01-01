#pragma once

#include "Kyoto/Graphics/NDynamicResolution.hpp"
#include "types.h"

namespace NRenderUtil {
class CRenderTimer;
}

// Makes the picture smaller when drawing it takes too long. The names of the fields are guesses.
class CDynamicResolutionControl {
public:
  CDynamicResolutionControl();
  ~CDynamicResolutionControl();
  void SetDesc(const NDynamicResolution::SDesc& desc);
  void Update(const NRenderUtil::CRenderTimer& timer, float dt);
  bool IsEnabled() const;
  float GetResolutionScale() const;
  float GetResolutionScaleDelta() const;

private:
  enum EState : int { kS_Raise, kS_Lower, kS_Hold };

  void UpdateModeExplicit(float& min, float& max);
  void UpdateModeMonitor(const NRenderUtil::CRenderTimer& timer, float dt, float limit);

  NDynamicResolution::SDesc mDesc;
  float mScale;
  float mScaleDelta;
  float mFastTime; // for how long it was fast enough
  EState mState;
};
CHECK_SIZEOF(CDynamicResolutionControl, 0x34);
