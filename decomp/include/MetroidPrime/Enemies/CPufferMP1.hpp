#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGenDescription;

// A drifting gas bag that bursts into a cloud when it is touched or killed.
class CPufferMP1 : public CPatternedMP1 {
public:
  CPufferMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
             const CActorParametersMP1& params, const CPatternedInfoMP1& pinfo, float hoverSpeed,
             CObjectId cloudEffect, const CMayaSpline& cloudSpline,
             const CDamageInfoMP1& cloudDamage, CObjectId cloudSteam, float f, bool b1, bool b2,
             bool b3, const CDamageInfoMP1& explosionDamage, CObjectId sound);
  ~CPufferMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;

  inline void SetParticleEnabled(int idx, bool enabled) {
    mEnabledParticles = enabled ? mEnabledParticles | (1 << idx) : mEnabledParticles & ~(1 << idx);
  }
  inline bool IsParticleEnabled(int idx) const { return (mEnabledParticles & (1 << idx)) != 0; }

private:
  void UpdateJets(CStateManager& mgr);

  CVector3f mFace;
  TToken< CGenDescription > mCloudEffect;
  CMayaSpline mCloudSpline; // new
  CDamageInfoMP1 mCloudDamage;
  bool x878_0_ : 1; // these three and the next go to the cloud
  bool x878_1_ : 1;
  bool x878_2_ : 1;
  CObjectId mSound;
  CDamageInfoMP1 mExplosionDamage;
  float x8bc_;
  CObjectId mCloudSteam;
  CVector3f mMove;
  TUniqueId mLastDest; // it makes its sound at each waypoint
  int mEnabledParticles;
  rstl::reserved_vector< CVector3f, 14 > mGasLocators;

  friend struct SPufferMP1Layout;
};
CHECK_SIZEOF(CPufferMP1, 0x9c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPufferMP1Layout {
  CHECK_OFFSETOF(CPufferMP1, mFace, 0x7f0);
  CHECK_OFFSETOF(CPufferMP1, mCloudSpline, 0x810);
  CHECK_OFFSETOF(CPufferMP1, mCloudDamage, 0x848);
  CHECK_OFFSETOF(CPufferMP1, mSound, 0x87c);
  CHECK_OFFSETOF(CPufferMP1, mCloudSteam, 0x8c0);
  CHECK_OFFSETOF(CPufferMP1, mMove, 0x8d0);
  CHECK_OFFSETOF(CPufferMP1, mGasLocators, 0x8e4);
};
#pragma clang diagnostic pop
