#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CQuaternion;

class CBSCoverMP1 : public CBodyStateMP1 {
public:
  CBSCoverMP1();
  ~CBSCoverMP1() override = default;
  bool IsMoving() const override { return true; }
  bool ApplyHeadTracking() const override { return false; }
  bool CanShoot() const override;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  void InitializeAlignment(CBodyControllerMP1& bc, const CVector3f& position,
                           const CQuaternion& orientation);
  void UpdateAlignment(float dt, CBodyControllerMP1& bc, CStateManager& mgr);
  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

public:
  pas::ECoverDirection GetCoverDirection() const { return mCoverDirection; }
  bool GetNeedsExit() const { return mNeedsExit; }

private:
  pas::ECoverState mState;
  pas::ECoverDirection mCoverDirection;
  bool mNeedsExit;
  float mCurTime;
  CVector3f mAlignVelocity;
  CAxisAngle mAlignAngularVelocity;
  float mAlignPosStartTime;
  float mAlignPosEndTime;
  float mAlignRotTime;

};
CHECK_SIZEOF(CBSCoverMP1, 0x40);
