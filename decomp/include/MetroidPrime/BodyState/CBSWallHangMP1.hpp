#pragma once

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "types.h"

class CBSWallHangMP1 : public CBodyStateMP1 {
public:
  CBSWallHangMP1();
  ~CBSWallHangMP1() override = default;
  bool IsInAir(const CBodyControllerMP1& bc) const override;
  bool IsMoving() const override { return true; }
  bool ApplyGravity() const override;
  bool ApplyHeadTracking() const override {
    return mState == pas::kWHS_WallHang || mState == pas::kWHS_Five;
  }
  bool ApplyAnimationDeltas() const override;
  bool CanShoot() const override;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  void SetLaunchVelocity(CBodyControllerMP1& bc, CStateManager& mgr);
  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;
  bool CheckForWall(CBodyControllerMP1& bc, CStateManager& mgr);
  bool CheckForLand(CBodyControllerMP1& bc, CStateManager& mgr);
  void FixInPlace(CBodyControllerMP1& bc, CStateManager& mgr) const;

private:
  pas::EWallHangState mState;
  TUniqueId mWpId;
  CVector3f mLaunchVel;
  bool mLaunched : 1;
  bool mNeedsExit : 1;

};
CHECK_SIZEOF(CBSWallHangMP1, 0x20);
