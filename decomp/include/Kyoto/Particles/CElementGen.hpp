#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Particles/CDynamicRenderStatePool.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleLight.hpp"
#include "Kyoto/Particles/CParticlePooledArray.hpp"
#include "Kyoto/Particles/SUVData.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCEFastConstant;
class CGenDescription;
class IElement;
class CParticleDynamicRenderState;
class CRefCoords;
class CSpawnSystemKeyframeInfo;
struct SSpriteParticleRenderData;
namespace NParticle {
class CVelocityDataContext;
}

// An effect made of particles. The names of the members are guesses.
class CElementGen : public CParticleGen {
public:
  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  typedef bool (CElementGen::*FIsDeletable)() const;
  typedef rstl::vector< CSpawnSystemKeyframeInfo,
                        rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > >
      TKeyframeInfos;

  // An effect that a particle has started.
  struct SIndexSystemPair {
    SIndexSystemPair(int index, rstl::single_ptr< CParticleGen >&& system);
    inline SIndexSystemPair(SIndexSystemPair&& other)
    : mIndex(other.mIndex), mSystem(static_cast< rstl::single_ptr< CParticleGen >&& >(other.mSystem)) {}
    inline SIndexSystemPair& operator=(SIndexSystemPair&& other) {
      mIndex = other.mIndex;
      mSystem = static_cast< rstl::single_ptr< CParticleGen >&& >(other.mSystem);
      return *this;
    }

    int mIndex; // the particle's. -1: it's gone
    rstl::single_ptr< CParticleGen > mSystem;
  };

  CElementGen(const rstl::ncrc_ptr< CSceneProxy >& scene, const TLockedToken< CGenDescription >& description,
              const CParticleSystemParms& parms);
  ~CElementGen() override;

  bool Update(double dt, NParticle::TUpdateFlags flags) override;
  bool ShouldRender() const override;
  bool HasAnyParticlesRecursive() const override;
  int GetSystemCount() const override;
  int GetTotalParticlesCreated() const override;
  bool SystemHasLight() const override;
  bool GetSystemEnabled() const override;
  bool EnableSystem(bool enable) override;
  bool EnableSystemLights(bool enable) override;
  CAABoxOptional GetLightInfluenceBounds() const override;
  void EnableSystemNonParticleRenderComponents(bool enable) override;
  bool SetParticleEmission(bool emit, ERecursive recursive) override;
  bool GetParticleEmission() const override;
  void ResetSystemTimeRecursive() override;
  bool IsSystemDeletable() const override;
  bool SetModulationColor(const CColor4i& color, bool recursive) override;
  void SetGeneratorRateScalar(float scale) override;
  float GetGeneratorRateScalar() const override;
  void MPT_SetOrientation(const CTransform4f& xf) override;
  void MPT_SetTranslation(const CVector3f& translation) override;
  void MPT_SetGlobalOrientation(const CTransform4f& xf) override;
  void MPT_SetGlobalTranslation(const CVector3f& translation) override;
  void MPT_SetGlobalScale(const CVector3f& scale) override;
  void MPT_SetLocalScale(const CVector3f& scale) override;
  CTransform4f MPT_GetOrientation() const override;
  const CVector3f& MPT_GetTranslation() const override;
  CTransform4f MPT_GetGlobalOrientation() const override;
  const CVector3f& MPT_GetGlobalTranslation() const override;
  const CVector3f& MPT_GetGlobalScale() const override;
  SVisorEffectDataResult MPT_GetVisorEffectData() override;
  bool ForceParticleCreation(int count, bool recursive) override;
  void DestroyParticles(ERecursive recursive) override;
  NParticle::EBlendMode GetBlendMode() const override;
  void SetMaxLifetime(int ticks) override;
  rstl::optional_object< double > GetSystemLifetime() const override;
  double GetEmitterTimeSeconds() const override;
  CAABox GetTransformedSleepBounds() const override;
  CParticleGen* ConstructChildParticleSystem(const TLockedToken< CParticleDescription >& description,
                                             const CComponentDescription* component,
                                             NEvaluator::CVarContext& ctx) override;
  void ConstructChildSystemCoords(CParticleSystemParms& parms, NEvaluator::CVarContext& ctx) const override;
  bool UpdateChildSystems(double dt, NParticle::TUpdateFlags flags, NEvaluator::CVarContext& ctx) override;
  bool GetSystemLightsEnabledFlag() const override;
  void AddChildSystemsToCollectionRecursive(
      const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const override;
  void DoShutdownBehavior(NParticle::EShutdownMode mode) override;
  void DoResumeBehavior() override;
  void EnableSystemDueToSleepDistance(bool enable) override;

  static void Initialize();
  static void ShutDown();

  // One of each is chosen when the description is compiled.
  bool TickSystem_Node(NEvaluator::CVarContext& ctx);
  bool TickSystem_Complete(NEvaluator::CVarContext& ctx);
  bool TickSystem_Light(NEvaluator::CVarContext& ctx);
  bool TickSystem_Shell(NEvaluator::CVarContext& ctx);
  void UpdateRenderState_Node(NEvaluator::CVarContext& ctx);
  void UpdateRenderState_Complete(NEvaluator::CVarContext& ctx);
  void UpdateRenderState_Light(NEvaluator::CVarContext& ctx);
  void UpdateRenderState_Shell(NEvaluator::CVarContext& ctx);
  void UpdateRenderState_Noop(NEvaluator::CVarContext& ctx);

  void DoGameSpecificSetup(const CParticleSystemParms& parms);
  void InitBounds(const CParticleSystemParms& parms);
  void InitVelocityModifiers();
  void NewModulateColorEval();
  void InitialUpdate(NParticle::TUpdateFlags flags, NEvaluator::CVarContext& ctx);
  bool InternalUpdate(double dt, NParticle::TUpdateFlags flags, NEvaluator::CVarContext& ctx);
  void HACK_ForceUpdateSysAndEmitter(ERecursive recursive);
  void HACK_ForceUpdateRenderState(ERecursive recursive);
  inline int GetMaxParticles() const { return mMaxParticles; } // guess
  void UpdateChildSystemExternalDataSet(NEvaluator::CVarContext& ctx, CParticleGen* child,
                                        CComponentInstance* component);
  void UpdateModelRenderState(NEvaluator::CVarContext& ctx, CParticleDynamicRenderState& state);
  void SolveParticleTransform(const NEvaluator::CVarContext& ctx, CTransform4f& out,
                              const NParticle::CParticle& particle, const CTransform4f& systemXf);
  void UpdateRenderStateEval(CParticleDynamicRenderState& state, NEvaluator::CVarContext& ctx);
  void UpdateSpriteRenderState(NEvaluator::CVarContext& ctx, CParticleDynamicRenderState& state);
  void CopyPerSpriteDataToSpriteRenderData(SSpriteParticleRenderData& data, NEvaluator::CVarContext& ctx);
  CParticleDynamicRenderState* AllocRenderState();
  void RemoveParticlesOlderThanTimeIncludingChildren(int ticks);
  void RemoveParticlesOlderThanTime(int ticks);
  void UpdateParticleSpawnedSystems(NEvaluator::CVarContext& ctx, double dt, NParticle::TUpdateFlags flags);
  void TrimParticleChildSystems();
  int CountGenericParticlesRecursive() const;
  bool AllParticleChildSystemsAreDeletable() const;
  void SpawnChildSystems(NEvaluator::CVarContext& ctx);
  void UpdateExistingParticles(NEvaluator::CVarContext& ctx);
  void CreateNewParticles(NEvaluator::CVarContext& ctx, int count, const CVector3f& velocity);
  void AddParticleChildSystemBounds(CAABoxOptional& bounds) const;
  void InitAdditionalParticleInfo(NEvaluator::CVarContext& ctx, uint index, int time);
  void RemoveParticle(NParticle::CParticle& particle, int index);
  CVector3f GenerateSortAxisFromCamera(NEvaluator::CVarContext& ctx);
  void InsertParticleIntoSortedList(const NParticle::CParticle& particle, int index, const CVector3f& axis);
  CParticleGen* ConstructParticleSpawnedChildSystem(NEvaluator::CVarContext& ctx,
                                                    const NParticle::CParticle& particle, int index,
                                                    const CRefCoords& coords, bool atEnd);
  void _CreateNewParticleAtPositionsIncludingChildren(int count, const CVector3f* positions);
  void _CreateNewParticlesAtPositions(int count, const CVector3f* positions);
  void _CreateNewParticlesAtPositions(int count, const CVector3f* positions, const CVector3f* velocities);
  void SpawnKeyframedChildSystems(NEvaluator::CVarContext& ctx, const TKeyframeInfos& infos);
  bool IsSystemDeletable_Default() const;
  bool IsSystemDeletable_MP1() const;
  void FixLifetime();
  bool GetSystemLightsEnabled() const;
  void UpdateEnabledStateForRenderComponents();
  void MPT_EndLifetime();

  // The game inlines these; the names are guesses.
  inline int GetParticleCount() const { return mParticleCount; }
  inline const NParticle::CParticle& GetParticle(int index) const { return mParticles.get()[index]; }
  inline NParticle::CParticle& Particle(int index) { return mParticles.get()[index]; }
  void SpawnChild(const TLockedToken< CParticleDescription >& token, NEvaluator::CVarContext& ctx);
  void SetCurrentTime(NEvaluator::CVarContext& ctx) const;
  float GetDueParticles(NEvaluator::CVarContext& ctx);
  void EndTick(NEvaluator::CVarContext& ctx);
  void UpdateGroupNode();
  const CAABox& GetBoundsOrZero() const;
  CParticleDynamicRenderState* MakeRenderState(NEvaluator::CVarContext& ctx);
  inline int GetParticleCountRecursive() const { return mParticleCountRecursive; }
  inline const CGenDescription* GetGenDescription() const { return mGenDescription; }
  inline bool IsEmitting() const { return mEmitting; } // guess
  // Farther away than this it stops. 0: never.
  inline void SetSleepDistance(float distance) {
    const bool could = mCanSleep;
    mSleepDistanceSq = distance * distance;
    mCanSleep = mSleepDistanceSq > 0.f && !mNoGroupNode;
    if (could && !mCanSleep) {
      EnableSystemDueToSleepDistance(true);
    }
  }

  friend class CParticleGen;

private:
  const CGenDescription* mGenDescription;
  TParticlePooledPtr< NParticle::CParticle > mParticles;
  int mParticleCount;
  int mParticleCapacity; // one more than there can be
  short mMaxParticles;
  rstl::vector< short > mSortedParticles; // their numbers
  int mGenericParticleCount;
  TParticlePooledBuffer< float > mParticleVars;
  int mLifetime;         // in ticks
  const IElement* mColorElement;      // the description's, or mModulatedColor
  TParticlePooledBuffer< CQuaternion > mRotations; // of each particle, if it keeps one
  rstl::vector< SIndexSystemPair,
                rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > >
      mParticleChildren;
  int x1b0_;
  float mGeneratorRemainder;
  float mGeneratorRateScalar;
  float mSleepDistanceSq;
  NParticle::CVelocityDataContext* mVelocityContext; // owned, in the particle pool
  float x1c8_;
  NParticle::SUVData mUVs;
  int mTotalParticlesCreated;
  int mParticleCountRecursive;
  rstl::single_ptr< CParticleLight > mLight;
  FIsDeletable mIsDeletable;
  ushort x208_0_ : 1;
  ushort mLightsEnabled : 1;
  ushort mEmitting : 1;
  ushort x208_3_ : 1;
  ushort mForcedCreation : 1; // particles were made by hand since the last tick
  ushort mCanSleep : 1;
  ushort mAwake : 1;
  ushort x208_7_ : 1;
  ushort x209_0_ : 1;
  ushort x209_1_ : 1;
  ushort x209_2_ : 1;
  ushort x209_3_ : 1;
  ushort x209_4_ : 1;
  ushort x209_5_ : 3;
  IElement* mModulatedColor; // owned
  CCEFastConstant* mModulationConstant; // in the one before
  NParticle::CDynamicRenderStatePool mRenderStates;
};
CHECK_SIZEOF(CElementGen::SIndexSystemPair, 0x10);
CHECK_SIZEOF(CElementGen, 0x250);
