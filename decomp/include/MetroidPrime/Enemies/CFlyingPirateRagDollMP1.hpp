#pragma once
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CRagDollMP1.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "types.h"

class CCharSolver;
class CFlyingPirateMP1;

class CFlyingPirateRagDollMP1 : public CRagDollMP1 {
public:
  CFlyingPirateRagDollMP1(const rstl::intrusive_ptr< CCharSolver >& solver, CStateManager& mgr,
                          CFlyingPirateMP1* actor, CObjectId impactSfx, CObjectId spinSfx);
  ~CFlyingPirateRagDollMP1() override;
  void Prime(CStateManager& mgr, const CTransform4f& xf, CModelDataMP1& modelData) override;
  void Update(CStateManager& mgr, float dt, float waterTop) override;
  void PreRender(const CVector3f& pos, CModelDataMP1& modelData) override;

  inline void StopSpinSound() {
    mSpinHandle.Stop();
    mSpinHandle.SetNull();
  }

private:
  void AlignSpineToChest(CAnimDataMP1& animData, const CVector3f& direction);

  // From the GameCube game's order; only mSpinHandle's place is checked.
  CFlyingPirateMP1* mActor;
  float x80_;
  CVector3f x84_;
  float x90_;
  float x94_;
  CObjectId mImpactSfx;
  float mImpactTimer;
  CVector3f mLastImpactPos;
  CObjectId mSpinSfx;
  CAudioHandle mSpinHandle;
  CVector3f xcc_;
  bool mFirstImpact : 1;

  friend struct SFlyingPirateRagDollMP1Layout;
};
CHECK_SIZEOF(CFlyingPirateRagDollMP1, 0xe0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFlyingPirateRagDollMP1Layout {
  CHECK_OFFSETOF(CFlyingPirateRagDollMP1, mSpinHandle, 0xc8);
};
#pragma clang diagnostic pop
