#include "MetroidPrime/ScriptObjects/CScriptCameraPitchVolumeMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptCameraPitchVolumeMP1::CScriptCameraPitchVolumeMP1(const CEntityInfoMP1& info, const CVector3f& scale,
                                                         const CTransform4f& xf, const CRelAngle& upPitch,
                                                         const CRelAngle& downPitch, float maxInterpDistance)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Trigger), CActorParametersMP1(), kInvalidUniqueId)
, mBox(xf, scale * 0.5f)
, mUpPitch(upPitch)
, mDownPitch(downPitch)
, mScale(scale * 0.5f)
, mMaxInterpDistance(maxInterpDistance)
, mEntered(false)
, mOccupied(false) {
  SetCallTouch(false);
}

void* CScriptCameraPitchVolumeMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptCameraPitchVolumeMP1) {
    return const_cast< CScriptCameraPitchVolumeMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

rstl::optional_object< CAABox > CScriptCameraPitchVolumeMP1::GetTouchBounds() const {
  return mBox.CalculateAABox(CTransform4f::skIdentity);
}

void CScriptCameraPitchVolumeMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (TCastToPtr< CPlayerMP1 >(other) != nullptr) {
    const rstl::optional_object< CAABox > bounds = other.GetTouchBounds();
    if (bounds.valid()) {
      mEntered = mBox.OBBIntersectsBox(COBBox::FromAABox(*bounds, CTransform4f::skIdentity));
    }
  }
}

void CScriptCameraPitchVolumeMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (mEntered && !mOccupied) {
    Entered(mgr);
  }
  if (!mEntered && mOccupied) {
    Exited(mgr);
  }
  mEntered = false;
}

void CScriptCameraPitchVolumeMP1::Entered(CStateManager& mgr) {
  mOccupied = true;
  GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->SetPitchId(GetUniqueId());
}

void CScriptCameraPitchVolumeMP1::Exited(CStateManager& mgr) {
  mOccupied = false;
  GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->SetPitchId(kInvalidUniqueId);
}
