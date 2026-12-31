#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/CEvalProxy.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "MetroidPrime/NRenderGOC.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEntityGOC;
class CObjectId;
class CParticleDescription;
class CParticleExternalData;
class CParticleGenUpdateJobData;
class CParticleSystemParms;
class CStateManager;
class CTransform4f;
class IParticleRenderNodeBuilder;

namespace NOcclusion {
enum EVisibleState : int;
}

namespace NScriptEffect {
// The names of the values are guesses.
enum EStartBehavior : int { kSB_Restart, kSB_Continue, kSB_Unknown2 };
enum EStopBehavior : int { kSB_Reset, kSB_LetFinish, kSB_Remove };

// Where an effect goes. The fields' names are guesses.
struct STransformEffectInfo {
  int mTransformType; // 0: stays, 1: goes with the object, 2: only its place does
  bool x4_0_ : 1; // sets its place only once
};
CHECK_SIZEOF(STransformEffectInfo, 8);
} // namespace NScriptEffect

// A particle effect that goes with an object. The names of the fields are guesses.
class CEffectModule {
public:
  // The effect that runs now and those before it that still fade out.
  struct SEffectSet {
    SEffectSet();
    ~SEffectSet();

    void Clear();
    void UpdateEffectPtrs();
    void SetActive(bool active);
    void SetActiveEffect(const rstl::ncrc_ptr< CParticleGen >& effect);
    void FadeActive();
    void LimitFading(int max);
    CAABoxOptional CalculateBounds() const;

    typedef rstl_pool::TPooledThreadAllocator< IAllocator::kCA_Unknown37 > TAllocator;

    rstl::ncrc_ptr< CParticleGen > mActive;
    rstl::vector< rstl::ncrc_ptr< CParticleGen >, TAllocator > mFading;
    rstl::vector< CParticleGen*, TAllocator > mEffects; // all of them
    rstl::vector< void*, TAllocator > x30_;
  };

  CEffectModule(const TLockedToken< CParticleDescription >& desc, const NScriptEffect::STransformEffectInfo& info,
                const IParticleRenderNodeBuilder* builder);
  virtual ~CEffectModule();
  virtual bool SetLightingProxy(const CEvalProxyRef& proxy);
  virtual bool Update(float dt, const CEntityGOC& entity, const CStateManager& mgr) = 0;
  virtual bool Update(float dt, const CTransform4f& xf, const CStateManager& mgr) = 0;
  virtual bool Start(const CEntityGOC& entity, CStateManager& mgr, NScriptEffect::EStartBehavior behavior,
                     const rstl::intrusive_ptr< CParticleExternalData >& data, int maxFading);
  virtual bool Stop(NScriptEffect::EStopBehavior behavior);
  virtual bool Destroy();
  virtual void DeleteParticles();
  virtual bool SetupTransforms(const CEntityGOC& entity);
  virtual bool SetupTransforms(const CTransform4f& xf);
  virtual bool Deactivate();

  static rstl::optional_object< CToken > GetEffectToken(const CObjectId& particle, const CObjectId& area);
  // What particles ask for.
  static bool GetSurfaceInfoCallback(const void* mgr, const CVector3f& position, CVector3f& point,
                                     CVector3f& normal, bool always);
  static bool GetMIDIBeatInfoCallback(const void* mgr, signed char rhythm, float& time, bool& before);
  static int GetStateManagerIdCallback(const void* mgr);

  SEffectSet& EffectSet();
  const SEffectSet& GetEffectSet() const;
  bool HasActiveEffect() const;
  void WaitUntilEffectUpdateComplete() const;
  bool UpdateEffects(const CStateManager& mgr, float dt);
  void OnParticleGenUpdateJobComplete(const CParticleGenUpdateJobData& data);
  void OnActivationStateChange(bool active);
  void ResetSleepData();
  void UpdateSleepData(NOcclusion::EVisibleState state);
  void SetLightingInfo(const CModelLightingData& lighting);
  void SetGeneratorRateScalar(float scale);
  void SetupNewTransforms(const CTransform4f& xf);
  bool SetupForStart(NScriptEffect::EStartBehavior behavior, int maxFading);
  void SetupParticleParams(CParticleSystemParms& parms,
                           const rstl::intrusive_ptr< CParticleExternalData >& data);
  rstl::ncrc_ptr< CParticleGen > CreateEffect(CStateManager& mgr, const CEntityGOC& entity,
                                              const rstl::intrusive_ptr< CParticleExternalData >& data);

  EParticleVariableType GetExternalVariableType(const CGuid& id) const;
  SParticleVarHandle GetExternalVariableHandleByType(const CGuid& id, EParticleVariableType type) const;
  SParticleVarIntHandle GetExternalVariableIntHandle(const CGuid& id) const;
  SParticleVarRealHandle GetExternalVariableRealHandle(const CGuid& id) const;
  SParticleVarColorHandle GetExternalVariableColorHandle(const CGuid& id) const;
  SParticleVarVector3Handle GetExternalVariableVector3Handle(const CGuid& id) const;
  void SetExternalVariable(const SParticleVarIntHandle& handle, int value);
  void SetExternalVariable(const SParticleVarRealHandle& handle, float value);
  void SetExternalVariable(const SParticleVarColorHandle& handle, const CColor4f16& value);
  void SetExternalVariable(const SParticleVarVector3Handle& handle, const CVector3f& value);

  // The game inlines these; the names are guesses.
  inline bool IsFinished() const { return mFinished; }
  inline void SetRenderTargetScene(NRenderGOC::ERenderTargetScene scene) { mRenderTargetScene = scene; }
  inline void SetScale(const CVector3f& scale) { mScale = scale; }
  inline const CVector3f& GetScale() const { return mScale; }
  inline void SetStart(const CVector3f& start) { mStart = start; }
  inline void SetEnd(const CVector3f& end) { mEnd = end; }
  inline void SetUpdateTimeOffset(float offset) { mUpdateTimeOffset = offset; }
  inline void SetOcclusionId(uint id) { mOcclusionId = id; }
  inline const rstl::vector< CParticleGen*, SEffectSet::TAllocator >& GetParticleGens() const {
    return mEffectSet.mEffects;
  }

private:
  // Variables of the effect that were set from outside, for the next one that starts.
  template < typename THandle, typename TValue >
  struct TExternalValues {
    inline void Set(const THandle& handle, const TValue& value) {
      for (int i = 0; i < mHandles.size(); ++i) {
        if (handle.mIdx == mHandles[i].mIdx) {
          mValues[i] = value;
          return;
        }
      }
      mHandles.reserve_back(1);
      mHandles.push_back(handle);
      mValues.reserve_back(1);
      mValues.push_back(value);
    }

    rstl::vector< THandle > mHandles;
    rstl::vector< TValue > mValues;
  };
  struct SExternalVariables {
    TExternalValues< SParticleVarIntHandle, int > mInts;
    TExternalValues< SParticleVarRealHandle, float > mReals;
    TExternalValues< SParticleVarColorHandle, CColor4f16 > mColors;
    TExternalValues< SParticleVarVector3Handle, CVector3f > mVectors;
  };
  CHECK_SIZEOF(SExternalVariables, 0x80);

  inline SExternalVariables& ExternalVariables() {
    if (mExternalVariables.get() == nullptr) {
      mExternalVariables.reset(NEW SExternalVariables);
    }
    return *mExternalVariables;
  }
  inline void WaitForJobs() const;
  inline void SetAsleep(bool asleep);
  inline void QueueUpdate(CParticleGen& gen, float dt, NParticle::TUpdateFlags flags);

  uint mJobs; // how many still work on the effects
  SEffectSet mEffectSet;
  CEvalProxyRef mLightingProxy;
  CModelLightingData mLighting;
  uchar mFramesUntilSleep;
  bool mActive : 1;
  bool mFinished : 1;
  bool mAsleep : 1;
  bool mInFrustum : 1;
  bool mCanSleep : 1;
  bool x62_5_ : 1;
  bool mTransformSet : 1;
  bool x62_7_ : 1;
  NScriptEffect::STransformEffectInfo mTransformInfo;
  CCoords mCoords;
  CVector3f mStartTranslation; // where it was when the effect started
  NRenderGOC::ERenderTargetScene mRenderTargetScene;
  CVector3f mScale;
  rstl::optional_object< CVector3f > mStart; // of an electric arc, seen from the object
  rstl::optional_object< CVector3f > mEnd;
  float mGeneratorRateScalar;
  float mUpdateTimeOffset;
  CColor4f16 mColor;
  TLockedToken< CParticleDescription > mDescription;
  uint mOcclusionId;
  const IParticleRenderNodeBuilder* mNodeBuilder;
  rstl::single_ptr< SExternalVariables > mExternalVariables;

  friend struct SEffectModuleLayout;
};
CHECK_SIZEOF(CEffectModule, 0x110);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SEffectModuleLayout {
  CHECK_OFFSETOF(CEffectModule, mEffectSet, 0x10);
  CHECK_OFFSETOF(CEffectModule, mLightingProxy, 0x50);
  CHECK_OFFSETOF(CEffectModule, mLighting, 0x60);
  CHECK_OFFSETOF(CEffectModule, mTransformInfo, 0x64);
  CHECK_OFFSETOF(CEffectModule, mStartTranslation, 0x94);
  CHECK_OFFSETOF(CEffectModule, mStart, 0xb0);
  CHECK_OFFSETOF(CEffectModule, mColor, 0xd8);
  CHECK_OFFSETOF(CEffectModule, mOcclusionId, 0xf8);
  CHECK_OFFSETOF(CEffectModule, mExternalVariables, 0x108);
};
#pragma clang diagnostic pop
