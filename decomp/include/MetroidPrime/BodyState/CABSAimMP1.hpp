#pragma once

#include "MetroidPrime/BodyState/CAdditiveBodyStateMP1.hpp"
#include "types.h"

class CABSAimMP1 : public CAdditiveBodyStateMP1 {
public:
  CABSAimMP1();
  ~CABSAimMP1() override = default;
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;
  int GetCurrentAnimId() const override;

  bool CanUseGrids() const;
  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;

private:
  // One animation that aims by two parameters; new in Remastered, the names are guesses.
  struct SAimGrid {
    inline SAimGrid()
    : mAnim(-1)
    , mParameterX(-1)
    , mParameterY(-1)
    , mLocomotionAnim(pas::kLA_Invalid)
    , mLocomotionType(pas::kLT_Invalid) {}

    int mAnim;
    int mParameterX;
    int mParameterY;
    pas::ELocomotionAnim mLocomotionAnim; // the animation is for this way to move
    pas::ELocomotionType mLocomotionType;
  };

  bool mNeedsIdle;
  int mAnims[4];
  float mAngles[4];
  float mHWeight;
  float mHWeightVel;
  float mVWeight;
  float mVWeightVel;
  SAimGrid mGrid;
};
CHECK_SIZEOF(CABSAimMP1, 0x50);
