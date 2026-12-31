#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFrustumPlanes;
class CHUDBillboardEffectMP1;
class CRandom16;
class CStateManager;
struct SLdrSamusFaceReflectionLooseData;
struct SPerformanceHint;

// The effects in front of the visor: how they tint the picture, how many there may be and how far the resolution goes
// down for them. The names of the fields and values are guesses.
class CVisorEffectManagerMP1 {
public:
  // Kinds of effects there is only one of at a time.
  enum EManagedEffectType {
    kME_None = -1,
    kME_WaterRunoff,
    kME_Electric,
    kME_SteamShip, // or one that comes with damage
    kME_Steam,
    kME_Projectile, // goo
    kME_Count
  };
  enum ETransitionType { kTT_FromCurrent, kTT_KeepStart };

  struct SBillboardEffectInfo {
    SBillboardEffectInfo(const TUniqueId& id, float time);

    inline bool operator<(const SBillboardEffectInfo& other) const { return mPriority > other.mPriority; }

    TUniqueId mId;
    float mLastParticleTime;
    int mPriority; // the managed effects' is their type
  };

  struct SVisorGooEntry {
    SVisorGooEntry(uint pixels, const CVector3f& position);

    uint mPixels;
    CVector3f mPosition;
  };

  class CDamageTintColor {
  public:
    inline explicit CDamageTintColor(const CColor4f& color) : mFrom(color), mTo(color), mCurrent(color) {}

    void Update(float t);
    void SetTargetColor(const CColor4f& color, ETransitionType transition);
    inline const CColor4f& GetColor() const { return mCurrent; }

    static const CColor4f skDefaultColor;

  private:
    CColor4f mFrom;
    CColor4f mTo;
    CColor4f mCurrent;
  };

  class CInterpolatedValue {
  public:
    inline explicit CInterpolatedValue(float value) : mFrom(value), mTo(value), mCurrent(value) {}

    void Update(float t);
    void SetTargetValue(float value, ETransitionType transition);
    inline float GetValue() const { return mCurrent; }

  private:
    float mFrom;
    float mTo;
    float mCurrent;
  };

  CVisorEffectManagerMP1();
  ~CVisorEffectManagerMP1();

  void Update(float dt, CStateManager& mgr);
  void Shutdown(CStateManager& mgr);
  void PreRenderEffects(CStateManager& mgr) const;
  void AddEffectsToRenderer(const CStateManager& mgr, const CFrustumPlanes& frustum) const;

  void AddBillboardEffect(const TUniqueId& id);
  void RemoveBillboardEffect(const TUniqueId& id);
  void UpdateEffectLastParticleTime(const TUniqueId& id);

  bool HasActiveManagedEffect(EManagedEffectType type) const;
  TUniqueId GetManagedEffectId(EManagedEffectType type) const;
  uint GetNumActiveManagedEffects() const;
  void SetManagedEffect(EManagedEffectType type, const TUniqueId& id, CStateManager& mgr);
  void StopManagedEffect(CStateManager& mgr, EManagedEffectType type);
  void IncrementManagedEffectRefCount(EManagedEffectType type);
  void DecrementManagedEffectRefCount(EManagedEffectType type);
  inline int GetManagedEffectRefCount(EManagedEffectType type) const { return mManagedEffectRefCounts[type]; }
  const CHUDBillboardEffectMP1* GetActiveVisorEffect(const CStateManager& mgr, EManagedEffectType type) const;
  void AddEffectParticle(EManagedEffectType type, CStateManager& mgr);
  void ExtendElectricEffectLifetime(CStateManager& mgr);
  void AddVisorGooSplat(CStateManager& mgr);
  bool IsAtMaxVisorGoo(CStateManager& mgr);

  void AddExplosionEffect(CStateManager& mgr, const CVector3f& pos, const TUniqueId& explosion);
  void RemoveExplosionEffect(const TUniqueId& explosion);
  const rstl::vector< TUniqueId >& GetExplosionIds() const;
  bool TriggersFaceReflection(NParticle::EFaceReflectMode mode, const CVector3f& from, const CVector3f& to) const;
  float GetFaceReflectionAlphaModifier() const;
  const SLdrSamusFaceReflectionLooseData* GetFaceReflectionData() const;

  void SetDamageTintTransitionTime(float time);
  bool HasDamageTintOverride() const;
  float GetDamageTintTransitionPercent() const;
  inline const CColor4f& GetOuterTintColor() const { return mOuterTint.GetColor(); }
  inline const CColor4f& GetInnerTintColor() const { return mInnerTint.GetColor(); }
  inline const CColor4f& GetTintColor() const { return mTint.GetColor(); }

private:
  enum EReflectionFade { kRF_None, kRF_In, kRF_Out };
  enum { kMaxVisorGoo = 8 };

  bool AreTooManyMetroidsTooClose(const CStateManager& mgr) const;
  void UpdateVisorEffectOverrides(CStateManager& mgr, float dt);
  CVector3f CalculateRandomVisorGooPosition(CRandom16& random, float fullness);

  static const TUniqueId skInvalidEffectId;

  TUniqueId mManagedEffects[kME_Count];
  int mManagedEffectRefCounts[kME_Count];
  rstl::reserved_circular_buffer< SVisorGooEntry, kMaxVisorGoo > mGoo;
  uint mGooPixels;
  int mElectricTicks;
  SParticleVarRealHandle mGooSizeVariable;
  rstl::vector< SBillboardEffectInfo > mBillboardEffects;
  rstl::vector< TUniqueId > mExplosions;
  float mReflectionFadeTime;
  EReflectionFade mReflectionFade;
  rstl::single_ptr< SLdrSamusFaceReflectionLooseData > mFaceReflectionData;
  bool mPerformanceHintActive;
  rstl::single_ptr< SPerformanceHint > mPerformanceHint;
  float mTime; // since there have been effects
  TUniqueId mTintEffect;
  float mTintTransitionTime;
  float mTintTime;
  CDamageTintColor mOuterTint;
  CDamageTintColor mInnerTint;
  CDamageTintColor mTint;
  CInterpolatedValue mBloomScale;

  friend struct SVisorEffectManagerMP1Layout;
};
CHECK_SIZEOF(CVisorEffectManagerMP1, 0x1c0);
CHECK_SIZEOF(CVisorEffectManagerMP1::SBillboardEffectInfo, 0xc);

struct SVisorEffectManagerMP1Layout {
  CHECK_OFFSETOF(CVisorEffectManagerMP1, mGoo, 0x28);
  CHECK_OFFSETOF(CVisorEffectManagerMP1, mGooSizeVariable, 0xc8);
  CHECK_OFFSETOF(CVisorEffectManagerMP1, mBillboardEffects, 0xd0);
  CHECK_OFFSETOF(CVisorEffectManagerMP1, mFaceReflectionData, 0xf8);
  CHECK_OFFSETOF(CVisorEffectManagerMP1, mTime, 0x110);
  CHECK_OFFSETOF(CVisorEffectManagerMP1, mOuterTint, 0x120);
  CHECK_OFFSETOF(CVisorEffectManagerMP1, mBloomScale, 0x1b0);
};
