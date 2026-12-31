#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CLightParametersMP1;
class CParticleElectric;
class CParticleElectric2;
class CParticleGenUpdateJobData;

// A particle effect, an electric arc (the old kind or the new) or both, placed in a room.
class CScriptEffectMP1 : public CActorMP1 {
public:
  enum EParticleGenType { kPGT_Electric, kPGT_Element }; // the names are guesses

  // An effect that is updated by jobs, and by how many.
  struct SParticleUpdateJobInfo {
    SParticleUpdateJobInfo(const rstl::ncrc_ptr< CParticleGen >& gen, EParticleGenType type);

    rstl::ncrc_ptr< CParticleGen > mGen;
    int mCount;
    EParticleGenType mType;
  };

  typedef rstl::growable_reserved_vector< SParticleUpdateJobInfo, 2 > TJobs;

  CScriptEffectMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                   const CVector3f& scale, const CObjectId& particle, const CObjectId& electric,
                   bool hotInThermal, bool noTimerUnlessAreaOccluded, bool rebuildSystemsOnActivate,
                   bool destroyParticlesOnDeactivate, bool active, bool useRateInverseCamDist,
                   float rateInverseCamDist, float rateInverseCamDistRate, float duration,
                   float durationResetWhileVisible, bool useRateCamDistRange,
                   float rateCamDistRangeMin, float rateCamDistRangeMax,
                   float rateCamDistRangeFarRate, bool combatVisorVisible, bool thermalVisorVisible,
                   bool xrayVisorVisible, const CLightParametersMP1& lighting,
                   bool dieWhenSystemsDone, float sortBias, bool useSleepDistance,
                   float sleepDistance, float xrayAlpha, float thermalHeat, bool updateWhenOccluded,
                   bool activateOnlyWhenDone);
  ~CScriptEffectMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void SetActive(bool active) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;

  void SetParticleElectric(rstl::single_ptr< CParticleElectric >&& electric);
  void SetParticleElectric(rstl::single_ptr< CParticleElectric2 >&& electric);
  // What these six return are guesses.
  CParticleGen* AsParticleElectricCommon();
  const CParticleGen* GetAsParticleElectricCommon() const;
  CParticleElectric* AsParticleElectric1();
  const CParticleElectric* GetAsParticleElectric1() const;
  CParticleElectric2* AsParticleElectric2();
  const CParticleElectric2* GetAsParticleElectric2() const;
  CParticleGen* GetParticleGenPtr() const;

  CParticleVariables* ParticleVariables();
  const CParticleVariables* GetParticleVariables() const;
  const CParticleVariablesDescription* GetParticleVariableDescription() const;
  EParticleVariableType GetExternalVariableType(const CGuid& id) const;
  SParticleVarHandle GetExternalVariableHandleByType(const CGuid& id,
                                                     EParticleVariableType type) const;
  SParticleVarRealHandle GetReal32ExternalVariableHandle(const CGuid& id) const;
  void SetExternalVariable(const SParticleVarIntHandle& handle, int value);
  void SetExternalVariable(const SParticleVarRealHandle& handle, float value);
  void SetExternalVariable(const SParticleVarVector3Handle& handle, const CVector3f& value);
  void SetExternalVariable(const SParticleVarColorHandle& handle, const CColor4f16& value);

  void OnParticleGenUpdateJobComplete(const CParticleGenUpdateJobData& data);
  bool IsSystemDeletable() const;

private:
  void InitializeExternalVariables(CParticleVariables& variables);
  bool EnabledInCurrentVisor(const CStateManager& mgr) const;
  void DoUpdate(CStateManager& mgr, float dt);
  void SetElementGenColor(CStateManager& mgr);
  void EnableSystemRenderProxies(bool enable) const;
  rstl::optional_object< SParticleUpdateJobInfo >
  FindAndDecrementParticleJobInfo(const CParticleGen* gen);
  bool HasParticleJobInfoForParticleGen(const CParticleGen* gen);
  void AddOrIncrementParticleUpdateJobInfo(const rstl::ncrc_ptr< CParticleGen >& gen,
                                           EParticleGenType type);

  // The game inlines these; the names are guesses.
  inline CParticleGen* AnyParticleGen() const;
  inline void ResetTimer(float to) const;

  TLockedToken< CParticleDescription > mElectricToken;
  rstl::ncrc_ptr< CParticleGen > mElectric;
  TLockedToken< CGenDescription > mParticleToken;
  rstl::ncrc_ptr< CElementGen > mParticle;
  bool mDone; // it goes with the next Think
  CMutex mJobsMutex;
  TJobs mJobs;
  NEffectUtils::SExternalDataHelper mParticleData;
  CObjectId mParticleId;
  uint mEnable : 1;
  uint mNoTimerUnlessAreaOccluded : 1;
  uint mUpdateWhenOccluded : 1;
  uint mRebuildSystemsOnActivate : 1;
  uint mDestroyParticlesOnDeactivate : 1;
  uint mDestroyParticles : 1; // with the next update
  uint mUseRateInverseCamDist : 1;
  uint mCombatVisorVisible : 1;
  uint mThermalVisorVisible : 1;
  uint mXrayVisorVisible : 1;
  uint mAllVisorsVisible : 1;
  uint mUseRateCamDistRange : 1;
  uint mDieWhenSystemsDone : 1;
  uint mCanRender : 1;
  uint mReferencesLight : 1;
  uint mUpdated : 1; // since it was made or built again
  uint mIsElectric2 : 1;
  uint mUseSleepDistance : 1;
  uint mActivateOnlyWhenDone : 1; // guess
  float mSleepDistance;
  float mRateInverseCamDist;
  float mRateInverseCamDistSq;
  float mRateInverseCamDistRate;
  float mRateCamDistRangeMin;
  float mRateCamDistRangeMax;
  float mRateCamDistRangeFarRate;
  mutable float mRemainingTime;
  float mDuration;
  float mDurationResetWhileVisible;
  TUniqueId mTriggerId;
  float mDestroyDelayTimer;
  float mXrayAlpha;
  int mActivateFrame; // when the particles were already updated

  friend struct SScriptEffectMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptEffectMP1Layout {
  CHECK_OFFSETOF(CScriptEffectMP1, mElectric, 0x200);
  CHECK_OFFSETOF(CScriptEffectMP1, mParticle, 0x228);
  CHECK_OFFSETOF(CScriptEffectMP1, mJobsMutex, 0x240);
  CHECK_OFFSETOF(CScriptEffectMP1, mJobs, 0x260);
  CHECK_OFFSETOF(CScriptEffectMP1, mParticleData, 0x2b8);
  CHECK_OFFSETOF(CScriptEffectMP1, mSleepDistance, 0x304);
  CHECK_OFFSETOF(CScriptEffectMP1, mRemainingTime, 0x320);
  CHECK_OFFSETOF(CScriptEffectMP1, mActivateFrame, 0x338);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CScriptEffectMP1::SParticleUpdateJobInfo, 0x18);
CHECK_SIZEOF(CScriptEffectMP1, 0x340);
