#pragma once

#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CDynamicRenderStatePool.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticlePooledArray.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/SElectric2RenderData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CParticleDynamicRenderState;
class CParticleElectric2Description;

// Electric arcs of the new engine: bolts with branches. The names of the members are guesses.
class CParticleElectric2 : public CParticleGen {
public:
  enum { kMaxBolts = 32 };
  typedef rstl::vector< CVector3f > TPoints;

  // The places that a bolt goes through.
  class CLineManager {
  public:
    explicit CLineManager(int nodeCount);

    rstl::vector< SElectric2NodeData > mNodes;
    rstl::vector< rstl::vector< TPoints > > mBranches;
    CVector3f mStart;
    CVector3f mEnd;
    CColor4f16 mColor;
  };

  // One bolt.
  class CParticleElectricManager {
  public:
    inline CParticleElectricManager(int index, int lifetime, int startTime)
    : mIndex(index)
    , mLifetime(lifetime)
    , mStartTime(startTime)
    , mEndTime(startTime + lifetime)
    , mStartSystem(-1)
    , mEndSystem(-1) {}

    int mIndex;
    uint mLifetime; // in ticks
    int mStartTime;
    int mEndTime;
    int mStartSystem; // the numbers of the effects at its ends. -1: none
    int mEndSystem;
  };

  CParticleElectric2(const rstl::ncrc_ptr< CSceneProxy >& scene,
                     const TLockedToken< CParticleElectric2Description >& description,
                     const CParticleSystemParms& parms, bool noStartSystems);
  ~CParticleElectric2() override;

  bool Update(double dt, NParticle::TUpdateFlags flags) override;
  bool HasAnyParticlesRecursive() const override;
  int GetSystemCount() const override;
  int GetTotalParticlesCreated() const override;
  bool SystemHasLight() const override;
  bool GetSystemEnabled() const override;
  bool EnableSystem(bool enable) override;
  bool SetParticleEmission(bool emit, ERecursive recursive) override;
  bool GetParticleEmission() const override;
  void ResetSystemTimeRecursive() override;
  bool IsSystemDeletable() const override;
  bool SetModulationColor(const CColor4i& color, bool recursive) override;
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
  double GetEmitterTimeSeconds() const override;
  void AddChildSystemsToCollectionRecursive(
      const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const override;
  void DoShutdownBehavior(NParticle::EShutdownMode mode) override;
  void EnableSystemDueToSleepDistance(bool enable) override;

  uint GenerateRandomSeedForChildSystem(const CToken& description) const;
  void CalculatePointsForPrimaryBolt(NEvaluator::CVarContext& ctx, float amplitude, float scale);
  void CalculatePointsForBolt(NEvaluator::CVarContext& ctx, const CVector3f& start, const CVector3f& end,
                              const CVector3f& startVelocity, const CVector3f& endVelocity, TPoints& points,
                              float amplitude, float scale);
  void CalculatePointsForBoltBranches(NEvaluator::CVarContext& ctx, float amplitude, float falloff, float delta,
                                      float length, int depth, int level, const TPoints& points);
  void CalculateFractal(int first, int last, float amplitude, float scale);
  void UpdateElectricalEffects(NEvaluator::CVarContext& ctx);
  void AddElectricalEffects(NEvaluator::CVarContext& ctx);
  void BuildBounds();
  CAABoxOptional GetBounds() const;
  void UpdateRenderState(NEvaluator::CVarContext& ctx);
  void CreateNewParticles(NEvaluator::CVarContext& ctx, int count);
  void InitBoltNodePosition(CLineManager& bolt);
  void InitBoltNodeOrientation(const NEvaluator::CVarContext& ctx, CLineManager& bolt);
  void UpdateBolt(NEvaluator::CVarContext& ctx, const CParticleElectricManager& bolt, bool isNew);
  int GetEmitterTimeTicks() const;
  CVector3f GetStartLocation() const;
  CVector3f GetStartVelocity() const;
  CVector3f GetEndLocation() const;
  CVector3f GetEndVelocity() const;
  int GetSystemLifetimeTicks() const;
  void AddToSystemLifetimeTicks(int ticks);
  void Beam_SetStartLocationAndUpdateExistingParticle(const CVector3f& start);
  void _Beam_SetStartLocationAndUpdateExistingParticle(const CParticleElectricManager& bolt,
                                                       const CVector3f& start);
  void _Beam_UpdateStartAndEndPointParticleSystemOrientation(const CParticleElectricManager& bolt);
  void Beam_SetEndLocationAndUpdateExistingParticle(const CVector3f& end);
  void _Beam_SetEndLocationAndUpdateExistingParticle(const CParticleElectricManager& bolt, const CVector3f& end);
  void Beam_SetStartAndEndLocationAndUpdateExistingParticle(const CVector3f& start, const CVector3f& end);
  void _HACK_Beam_SetEndLocationForStartPointSystem(const CParticleElectricManager& bolt, const CVector3f& end);
  void Beam_Reset();
  bool Beam_AllowEmission();
  void Nodule_SetStartAndEndLocationAndUpdateExistingParticle(const CVector3f& start, const CVector3f& end);
  static uint StaticResType();
  int GetDirectChildSystemCount() const;
  CParticleDynamicRenderState* AllocRenderState();

  // The game inlines these; the names are guesses.
  inline void SetStartLocation(const CVector3f& location) { mStartLocation = location; }
  inline void SetStartVelocity(const CVector3f& velocity) { mStartVelocity = velocity; }
  inline void SetEndLocation(const CVector3f& location) { mEndLocation = location; }
  inline void SetEndVelocity(const CVector3f& velocity) { mEndVelocity = velocity; }
  // Farther away than this it stops. 0: never. The game inlines it; the name is a guess.
  inline void SetSleepDistance(float distance) {
    const bool could = mCanSleep;
    mSleepDistanceSq = distance * distance;
    mCanSleep = mSleepDistanceSq > 0.f && !mNoGroupNode;
    if (could && !mCanSleep) {
      EnableSystemDueToSleepDistance(true);
    }
  }

private:
  typedef rstl::vector< rstl::auto_ptr< CElementGen > > TSystems;

  // The game inlines these; the names are guesses.
  inline void InitLifetime(NEvaluator::CVarContext& ctx);
  inline void SetupChildParms(CParticleSystemParms& parms, const CToken& description);
  inline void MakeSystems(TSystems& systems, const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const TToken< CGenDescription >& description);
  inline void PlaceSystem(CElementGen& system, const CVector3f& point);
  inline void PlaceSwoosh(CParticleSwoosh& swoosh);
  inline void StartSystem(TSystems& systems, const CVector3f& point, int& index);
  inline void UpdateSystems(TSystems& systems, NParticle::TUpdateFlags flags);
  inline void EnableSwooshNode(CParticleSwoosh& swoosh, bool enable);
  inline void SetSwooshColor(NEvaluator::CVarContext& ctx, CParticleSwoosh& swoosh, CLineManager& line, int time);
  inline CVector3f GetChildPosition(const CVector3f& point) const;
  inline bool AreDeletable(const TSystems& systems) const;

  const CParticleElectric2Description* mElectricDescription;
  int mLifetime; // in ticks
  double mEmitterTime;
  ulong x150_;
  int mSegmentCount;
  int mSideCount; // 2: flat
  int mMaxBolts;
  int x164_;
  int mTotalParticlesCreated;
  float mGeneratorRemainder;
  float mSleepDistanceSq;
  CAABoxOptional mBounds;
  rstl::optional_object< CVector3f > mStartLocation; // instead of the description's
  rstl::optional_object< CVector3f > mStartVelocity;
  rstl::optional_object< CVector3f > mEndLocation;
  rstl::optional_object< CVector3f > mEndVelocity;
  rstl::reserved_vector< bool, kMaxBolts > mUsed; // which of the numbers for bolts
  rstl::reserved_vector< rstl::auto_ptr< CParticleSwoosh >, kMaxBolts > mSwooshes;
  rstl::reserved_vector< rstl::auto_ptr< CLineManager >, kMaxBolts > mLines;
  rstl::vector< CParticleElectricManager,
                rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > >
      mBolts;
  TSystems mStartSystems;
  TSystems mEndSystems;
  TParticlePooledBuffer< float > mBoltVars;
  TParticlePooledBuffer< float > mNodeVars;
  TPoints mPoints; // these four are for the bolt that is being made
  rstl::vector< float > mFractalOffsets;
  TPoints mFractalVectors;
  rstl::vector< rstl::vector< TPoints > > mBranches;
  ushort mEmitting : 1;
  ushort mHasStartSystems : 1;
  ushort mHasEndSystems : 1;
  ushort mHasSwooshes : 1;
  ushort mCanSleep : 1;
  ushort mAwake : 1;
  ushort mSystemsShutDown : 1;
  ushort mPlacesChildren : 1; // until somebody moves the ends
  ushort mStaysForLifetime : 1; // it is not deleted before
  ushort x6a0_9_ : 7;
  NParticle::CDynamicRenderStatePool mRenderStates;
};
CHECK_SIZEOF(CParticleElectric2::CLineManager, 0x40);
CHECK_SIZEOF(CParticleElectric2::CParticleElectricManager, 0x18);
CHECK_SIZEOF(CParticleElectric2, 0x6d8);
