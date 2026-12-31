#pragma once

#include "MetroidPrime/BodyState/CAdditiveBodyStateMP1.hpp"
#include "types.h"

// Shaking from electricity, breaking out of ice and the like.
class CABSReactionMP1 : public CAdditiveBodyStateMP1 {
public:
  CABSReactionMP1();

  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;
  int GetCurrentAnimId() const override { return mAnim; }

  static bool HasUnFreezeAnimation(CBodyControllerMP1& bc);

private:
  pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const;
  void StopAdditiveAnim(CBodyControllerMP1& bc);

  float mWeight;
  int mAnim;
  pas::EAdditiveReactionType mType;
  bool mActive;
  bool x15_; // from the command
};
CHECK_SIZEOF(CABSReactionMP1, 0x18);
