#pragma once
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Weapons/CShockWaveInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElectricDescription;
class CElementGen;
class CGenDescription;
class CParticleElectric2Description;

// A ring on the ground that grows and hurts whom it passes.
class CShockWaveMP1 : public CActorMP1 {
public:
  CShockWaveMP1(const CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, TUniqueId parentId,
                const CShockWaveInfoMP1& data, float minActiveTime, float knockBack, CObjectId sound,
                CObjectId loopedSound);
  ~CShockWaveMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  bool WasAlreadyDamaged(TUniqueId id) const;

private:
  TUniqueId mParentId;
  CDamageInfoMP1 mDamageInfo;
  TToken< CGenDescription > mElementGenDesc;
  NEffectUtils::SExternalDataHelper mParticleData;
  rstl::single_ptr< CElementGen > mElementGen;
  CShockWaveInfoMP1 mShockWaveInfo;
  float mRadius;
  float mExpansionSpeed;
  float mActiveTime;
  float mMinActiveTime;
  float mKnockBack;
  float mTimeSinceHitPlayerInAir;
  float mTimeSinceHitPlayer;
  bool mHitPlayerInAir;
  bool mHitPlayer;
  TEntityList mHitIds;
  rstl::optional_object< TToken< CElectricDescription > > mElectricDesc;
  rstl::optional_object< TToken< CParticleElectric2Description > > mElectric2Desc;
  TUniqueId mLightId;
  CObjectId mSoundId; // the names of the last four are guesses
  CObjectId mLoopedSoundId;
  CAudioHandle mSound;
  CAudioHandle mLoopedSound;

  friend struct SShockWaveMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SShockWaveMP1Layout {
  CHECK_OFFSETOF(CShockWaveMP1, mParentId, 0x1e8);
  CHECK_OFFSETOF(CShockWaveMP1, mElementGenDesc, 0x220);
  CHECK_OFFSETOF(CShockWaveMP1, mElementGen, 0x268);
  CHECK_OFFSETOF(CShockWaveMP1, mRadius, 0x2e4);
  CHECK_OFFSETOF(CShockWaveMP1, mHitIds, 0x304);
  CHECK_OFFSETOF(CShockWaveMP1, mElectricDesc, 0x1308);
  CHECK_OFFSETOF(CShockWaveMP1, mElectric2Desc, 0x131c);
  CHECK_OFFSETOF(CShockWaveMP1, mLightId, 0x1330);
  CHECK_OFFSETOF(CShockWaveMP1, mLoopedSound, 0x1358);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CShockWaveMP1, 0x1380);
