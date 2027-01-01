#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// The names of its fields are guesses from what they do.
class CEnergyBallMP1 : public CPatternedMP1 {
public:
  enum EBallType { kBT_Shock, kBT_Freeze, kBT_Interference, kBT_SustainedDamage };

  CEnergyBallMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                 const CActorParametersMP1& actParms, const CPatternedInfoMP1& pInfo,
                 EBallType type, float lifeTime, const CDamageInfoMP1& damage, float shockDuration,
                 const SPlayerFrozenStateDataShip1& frozen, CObjectId electric, CObjectId visorSfx,
                 float interferenceMagnitude, float interferenceDuration, CObjectId visorParticle,
                 const CDamageInfoMP1& sustainedDamage, float sustainedDuration);
  ~CEnergyBallMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;

  void Detonate(CStateManager& mgr);
  static void CreateVisorEffect(
      const rstl::optional_object< TToken< CGenDescription > >& particle,
      const rstl::optional_object< TToken< CElectricDescription > >& electric,
      const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2,
      CStateManager& mgr);

  inline EBallType GetBallType() const { return mType; }

private:
  CSteeringBehaviorsMP1 mSteeringBehaviors;
  float mAge;
  EBallType mType;
  float mLifeTime;
  CDamageInfoMP1 mDamage;
  float mInitialTurnSpeed;
  float mShockDuration;
  SPlayerFrozenStateDataShip1 mFrozen;
  rstl::optional_object< TToken< CElectricDescription > > mElectric; // one of the two
  rstl::optional_object< TToken< CParticleElectric2Description > > mElectric2;
  CObjectId mVisorSfx;
  float mInterferenceMagnitude;
  float mInterferenceDuration;
  rstl::optional_object< TToken< CGenDescription > > mVisorParticle;
  CDamageInfoMP1 mSustainedDamage;
  float mSustainedDuration;

  friend struct SEnergyBallMP1Layout;
};
CHECK_SIZEOF(CEnergyBallMP1, 0x900);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SEnergyBallMP1Layout {
  CHECK_OFFSETOF(CEnergyBallMP1, mAge, 0x7f4);
  CHECK_OFFSETOF(CEnergyBallMP1, mFrozen, 0x838);
  CHECK_OFFSETOF(CEnergyBallMP1, mVisorSfx, 0x8a0);
  CHECK_OFFSETOF(CEnergyBallMP1, mVisorParticle, 0x8b8);
  CHECK_OFFSETOF(CEnergyBallMP1, mSustainedDamage, 0x8cc);
};
#pragma clang diagnostic pop
