#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

class CVector3f;
struct SLdrFirstPersonAimBehaviorData;

class CFirstPersonAimCameraBehavior : public CCameraBehavior {
public:
  CFirstPersonAimCameraBehavior(const SLdrFirstPersonAimBehaviorData& data);
  ~CFirstPersonAimCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SetTransform(const CVector3f& position, SCameraState& state);
  CVector2f GetCameraControl(const CStateManager& mgr) const;

  const SLdrFirstPersonAimBehaviorData& mData;
  float mBoostTime; // how long the stick has been held one way
  float mMaxBoostCosine;
  float x20_; // always 0
  CVector2f mLastControl;
  CTransform4f mBase; // the angles turn it
  CRelAngle mYaw;
  CRelAngle mPitch;
  bool mIgnorePitch; // up is still held from before
};
CHECK_SIZEOF(CFirstPersonAimCameraBehavior, 0x68);
