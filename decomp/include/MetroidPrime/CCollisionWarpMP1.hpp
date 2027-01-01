#pragma once

#include "Kyoto/Particles/CWarp.hpp"
#include "types.h"

class CStateManager;

// Keeps particles out of the area's collision, and lets them slide along it.
class CCollisionWarpMP1 : public CWarp {
public:
  CCollisionWarpMP1(CStateManager& mgr);
  bool UpdateWarp() override;
  void ModifyParticles(int count, int stride, int* lifetimes, CVector3f* previousPositions, CVector3f* positions,
                       CVector3f* velocities, CColor4f16* colors, float* lineLengthsOrSizes,
                       float* lineWidthsOrRotations) override;
  void Activate(bool active) override { mActive = active; }
  bool IsActivated() override;
  uint Get4CharID() override;

private:
  CStateManager* mMgr;
  bool mActive : 1;
};
CHECK_SIZEOF(CCollisionWarpMP1, 0x18);
