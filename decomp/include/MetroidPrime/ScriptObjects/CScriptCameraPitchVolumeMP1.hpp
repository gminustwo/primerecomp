#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Tilts the first-person view while the player is in it. The names are the GameCube game's.
class CScriptCameraPitchVolumeMP1 : public CActorMP1 {
public:
  CScriptCameraPitchVolumeMP1(const CEntityInfoMP1& info, const CVector3f& scale, const CTransform4f& xf,
                              const CRelAngle& upPitch, const CRelAngle& downPitch, float maxInterpDistance);

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

  void Entered(CStateManager& mgr);
  void Exited(CStateManager& mgr);

  inline CRelAngle GetUpPitch() const { return mUpPitch; }
  inline CRelAngle GetDownPitch() const { return mDownPitch; }
  inline const CVector3f& GetScale() const { return mScale; }
  inline float GetMaxInterpolationDistance() const { return mMaxInterpDistance; }

private:
  COBBox mBox;
  CRelAngle mUpPitch;
  CRelAngle mDownPitch;
  CVector3f mScale;
  float mMaxInterpDistance;
  bool mEntered : 1;
  bool mOccupied : 1;

  friend struct SScriptCameraPitchVolumeMP1Layout;
};
CHECK_SIZEOF(CScriptCameraPitchVolumeMP1, 0x240);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptCameraPitchVolumeMP1Layout {
  CHECK_OFFSETOF(CScriptCameraPitchVolumeMP1, mBox, 0x1e8);
  CHECK_OFFSETOF(CScriptCameraPitchVolumeMP1, mUpPitch, 0x224);
  CHECK_OFFSETOF(CScriptCameraPitchVolumeMP1, mMaxInterpDistance, 0x238);
};
#pragma clang diagnostic pop
