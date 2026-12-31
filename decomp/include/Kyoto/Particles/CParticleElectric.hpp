#pragma once

#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/list.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CElectricDescription;

// Electric arcs, as the GameCube game made them. The names of the members are guesses.
class CParticleElectric : public CParticleGen {
public:
  enum { kMaxArcs = 32 };

  // The lines that an arc is drawn with.
  class CLineManager {
  public:
    inline CLineManager()
    : mWidth1(1.f)
    , mWidth2(2.f)
    , mWidth3(3.f)
    , mColor1(CColor4f16::White())
    , mColor2(CColor4f16::White())
    , mColor3(CColor4f16::White()) {}

    rstl::vector< CVector3f > mPoints;
    float mWidth1;
    float mWidth2;
    float mWidth3;
    CColor4f16 mColor1;
    CColor4f16 mColor2;
    CColor4f16 mColor3;
    CAABoxOptional mBounds;
  };

  // One arc.
  class CParticleElectricManager {
  public:
    inline CParticleElectricManager(int index, int lifetime, int startTime)
    : mIndex(index)
    , mLifetime(lifetime)
    , mStartTime(startTime)
    , mEndTime(startTime + lifetime)
    , mStartSystem(-1)
    , mEndSystem(-1) {}

    uint mIndex;
    uint mLifetime; // in ticks
    int mStartTime;
    int mEndTime;
    int mStartSystem; // the numbers of the effects at its ends. -1: none
    int mEndSystem;
  };

  CParticleElectric(const rstl::ncrc_ptr< CSceneProxy >& scene,
                    const TLockedToken< CElectricDescription >& description, const CParticleSystemParms& parms);
  ~CParticleElectric() override;

  bool Update(double dt, NParticle::TUpdateFlags flags) override;
  bool HasAnyParticlesRecursive() const override;
  int GetSystemCount() const override;
  bool SystemHasLight() const override;
  bool GetSystemEnabled() const override;
  bool EnableSystem(bool enable) override;
  bool SetParticleEmission(bool emit, ERecursive recursive) override;
  bool GetParticleEmission() const override;
  void ResetSystemTimeRecursive() override;
  bool IsSystemDeletable() const override;
  bool SetModulationColor(const CColor4i& color, bool recursive) override;
  const CColor4i& GetModulationColor() const override;
  void SetExternalDataSet(const CVector3f& translation, const CQuaternion& rotation, const CVector3f& scale,
                          const CColor4f16& color, float time) override;
  void SetExternalCoords(const CCoords& coords) override;
  void SetExternalTranslation(const CVector3f& translation) override;
  void SetExternalRotation(const CQuaternion& rotation) override;
  void SetExternalScale(const CVector3f& scale) override;
  CCoords GetExternalCoords() const override;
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
  bool ForceParticleCreation(int count, bool recursive) override;
  void DestroyParticles(ERecursive recursive) override;
  double GetEmitterTimeSeconds() const override;
  void AddChildSystemsToCollectionRecursive(
      const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const override;
  void DoShutdownBehavior(NParticle::EShutdownMode mode) override;
  void EnableSystemDueToSleepDistance(bool enable) override;

  uint GenerateRandomSeedForChildSystem(const CToken& description) const;
  CParticleSwoosh* CreateSwooshForLineApproximation(const rstl::ncrc_ptr< CSceneProxy >& scene);
  void CalculatePoints(NEvaluator::CVarContext& ctx);
  void CalculateFractal(int first, int last, float amplitude, float scale);
  void UpdateCachedTransform();
  void UpdateElectricalEffects(NEvaluator::CVarContext& ctx);
  void AddElectricalEffects(NEvaluator::CVarContext& ctx);
  void BuildBounds();
  CAABoxOptional GetBounds() const;
  void Render(const NEvaluator::CVarContext& ctx);
  void RenderSwooshes();
  void RenderLines(const NEvaluator::CVarContext& ctx);
  void DrawLineStrip(const NEvaluator::CVarContext& ctx, const CTransform4f& xf,
                     const rstl::vector< CVector3f >& points, float width, const CColor4f16& color);
  void SetupLineGXMaterial();
  void CreateNewParticles(NEvaluator::CVarContext& ctx, int count);
  void UpdateLine(NEvaluator::CVarContext& ctx, int index, int time);
  int GetEmitterTimeTicks() const;
  void SetTranslation(const CVector3f& translation);
  void SetOrientation(const CTransform4f& xf);
  void SetGlobalTranslation(const CVector3f& translation);
  void SetGlobalOrientation(const CTransform4f& xf);
  void SetGlobalScale(const CVector3f& scale);
  void SetLocalScale(const CVector3f& scale);
  CVector3f GetStartLocation() const;
  CVector3f GetStartVelocity() const;
  CVector3f GetEndLocation() const;
  CVector3f GetEndVelocity() const;
  void SetStartLocationAndUpdateExistingParticle(const CVector3f& location);
  void SetEndLocationAndUpdateExistingParticle(const CVector3f& location);
  static uint StaticResType();
  int GetDirectChildSystemCount() const;

  // The game inlines these; the names are guesses.
  inline const CVector3f& GetGlobalScale() const { return mGlobalScale; }
  inline void SetStartLocation(const CVector3f& location) { mStartLocation = location; }
  inline void SetStartVelocity(const CVector3f& velocity) { mStartVelocity = velocity; }
  inline void SetEndLocation(const CVector3f& location) { mEndLocation = location; }
  inline void SetEndVelocity(const CVector3f& velocity) { mEndVelocity = velocity; }
  // Farther away than this it stops. 0: never.
  inline void SetSleepDistance(float distance) {
    const bool could = mCanSleep;
    mSleepDistanceSq = distance * distance;
    mCanSleep = mSleepDistanceSq > 0.f && !mNoGroupNode;
    if (could && !mCanSleep) {
      EnableSystemDueToSleepDistance(true);
    }
  }

private:
  typedef rstl::reserved_vector< rstl::auto_ptr< CParticleSwoosh >, kMaxArcs > TSwooshes;
  typedef rstl::vector< rstl::auto_ptr< CElementGen > > TSystems;

  // The game inlines these; the names are guesses.
  inline void InitBounds();
  inline void SetupChildParms(CParticleSystemParms& parms, const CToken& description);
  inline void MakeSystems(TSystems& systems, const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const TToken< CGenDescription >& description);
  inline void MakeLineSwooshes(TSwooshes& swooshes, const rstl::ncrc_ptr< CSceneProxy >& scene);
  template < typename F >
  inline void ForLineSwooshes(int index, F function) const;
  template < typename F >
  inline void ForChildren(F function) const;
  inline void UpdateSystems(TSystems& systems, NParticle::TUpdateFlags flags);
  inline void EnableSwooshNode(CParticleSwoosh& swoosh, bool enable);
  inline void SetSwooshColor(NEvaluator::CVarContext& ctx, CParticleSwoosh& swoosh, int time);
  inline void StartSwoosh(CParticleSwoosh& swoosh, const CVector3f& translation, const CTransform4f& orientation);
  inline void StartSystem(TSystems& systems, const CVector3f& point, int& index);
  inline void MoveNode(int offset, const CVector3f& location);

  const CElectricDescription* mElectricDescription;
  int mLifetime; // in ticks
  double mEmitterTime;
  CVector3f mTranslation;
  CTransform4f mOrientation;
  CTransform4f mOrientationInverse;
  CVector3f mGlobalTranslation;
  CTransform4f mGlobalOrientation;
  CVector3f mGlobalScale;
  CVector3f mLocalScale;
  CTransform4f mCachedTransform; // of the four before the scales
  float x240_;
  float mRenderTime; // in seconds
  CVector3f x248_;
  CVector3f x254_;
  float x260_;
  int mSegmentCount;
  int mMaxArcs;
  int x26c_;
  float mGeneratorRemainder;
  float mSleepDistanceSq;
  CAABoxOptional mBounds;
  rstl::optional_object< CVector3f > mStartLocation; // instead of the description's
  rstl::optional_object< CVector3f > mStartVelocity;
  rstl::optional_object< CVector3f > mEndLocation;
  rstl::optional_object< CVector3f > mEndVelocity;
  CColor4i mModulation;
  rstl::reserved_vector< bool, kMaxArcs > mUsed; // which of the numbers for arcs
  TSwooshes mSwooshes;
  rstl::reserved_vector< rstl::auto_ptr< CLineManager >, kMaxArcs > mLines;
  TSwooshes mLineSwooshes1; // that stand for the lines
  TSwooshes mLineSwooshes2;
  TSwooshes mLineSwooshes3;
  rstl::list< CParticleElectricManager > mArcs;
  TSystems mStartSystems;
  TSystems mEndSystems;
  rstl::vector< CVector3f > mPoints; // these three are for the arc that is being made
  rstl::vector< float > mFractalOffsets;
  rstl::vector< CVector3f > mFractalVectors;
  bool mEmitting : 1;
  bool mHasStartSystems : 1;
  bool mHasEndSystems : 1;
  bool mHasSwooshes : 1;
  bool mHasLines : 1;
  bool mTransformChanged : 1;
  bool mCanSleep : 1;
  bool mAwake : 1;
};
CHECK_SIZEOF(CParticleElectric::CLineManager, 0x58);
CHECK_SIZEOF(CParticleElectric::CParticleElectricManager, 0x18);
CHECK_SIZEOF(CParticleElectric, 0xda8);
