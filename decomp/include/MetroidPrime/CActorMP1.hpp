#pragma once

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CDamageVulnerabilityMP1;
class CFrustumPlanes;
class CHealthInfoMP1;
class CScannableObjectInfoMP1;
class CScriptWaterMP1;
class CWeaponModeMP1;

namespace NGameWater {
enum EWaterSortType : uchar;
} // namespace NGameWater

enum EWeaponCollisionResponseTypes : int;

// An entity that is somewhere and can be seen, heard, touched, scanned and shot. It lives inside
// a component (GetOwnerGOC()), whose CEntityGOC has the transform.
class CActorMP1 : public CEntityMP1 {
public:
  enum EThermalFlags { kTF_None, kTF_Cold, kTF_Hot };
  enum EFluidState { kFS_EnteredFluid, kFS_InFluid, kFS_LeftFluid };
  enum EScanState { kSS_Start, kSS_Processing, kSS_Done };
  // The names of the next three's values are guesses.
  enum ETrackedEmitterShouldLoop { kTL_No, kTL_Yes };
  enum ETrackUnloopedEmitter { kTU_No, kTU_Yes };
  enum EDecalClassification { kDC_Unknown0, kDC_Unknown1 }; // 1: shots leave a metal mark
  typedef rstl::reserved_vector< NSimpleShadow::SModelInfo, 2 > TShadowSources;

  CActorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
            const CMaterialListMP1& material, const CActorParametersMP1& params = CActorParametersMP1(),
            TUniqueId drawParent = kInvalidUniqueId);
  ~CActorMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void SetActive(bool active) override;
  void SetOwnerGOC(IMP1EntityBaseGOC& owner) override;
  void OnAreaIdChanged(CStateManager& mgr, TAreaId area) override;
  virtual void PreThink(float dt, CStateManager& mgr);
  virtual void PreRender(CStateManager& mgr, const CFrustumPlanes& planes);
  virtual void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const;
  virtual void Render(const CStateManager& mgr) const;
  virtual bool CanRenderUnsorted(const CStateManager& mgr) const;
  virtual void CalculateRenderBounds();
  virtual CHealthInfoMP1* HealthInfo(CStateManager& mgr);
  inline const CHealthInfoMP1* GetHealthInfo(const CStateManager& mgr) const {
    return const_cast< CActorMP1* >(this)->HealthInfo(const_cast< CStateManager& >(mgr));
  }
  virtual const CDamageVulnerabilityMP1* GetDamageVulnerability() const;
  virtual const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId sender,
                                                                const CVector3f& pos,
                                                                const CVector3f& dir,
                                                                const CDamageInfoMP1& info) const;
  virtual bool RS14_ForceFailCanDamageTest() const;
  virtual void NotifyDamageEvent(CStateManager& mgr, const TUniqueId& a, const TUniqueId& b,
                                 const CDamageInfoMP1& info, float damage, bool c,
                                 const CVector3f& d, const CVector3f& e);
  virtual rstl::optional_object< CAABox > GetTouchBounds() const;
  virtual void Touch(CActorMP1& other, CStateManager& mgr);
  virtual CVector3f GetOrbitPosition(const CStateManager& mgr) const;
  virtual CVector3f GetAimPosition(const CStateManager& mgr, float dt) const;
  virtual CVector3f GetHomingPosition(const CStateManager& mgr, float dt) const;
  virtual float GetScanObjectIndicatorOffset(const CStateManager& mgr) const;
  virtual CVector3f GetScanObjectIndicatorPosition(const CStateManager& mgr) const;
  virtual CVector3f GetScanObjectCollisionPosition(const CStateManager& mgr) const;
  virtual EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr,
                                                                 const CVector3f& pos,
                                                                 const CVector3f& dir,
                                                                 const CWeaponModeMP1& mode,
                                                                 int attributes) const;
  virtual bool ShouldUseCollisionActorOwnerForResponseType() const;
  virtual void FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr);
  virtual void OnScanStateChange(EScanState state, CStateManager& mgr);
  virtual CAABox GetSortingBounds(const CStateManager& mgr) const;
  virtual CVector3f GetTranslationForScanRange(const CStateManager& mgr) const;
  virtual void MaterialFilterChanged(CStateManager& mgr);
  virtual void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                               EUserEventType type, float dt);
  virtual void MaterialListChanged(CStateManager& mgr);
  virtual bool IsFrozen() const;
  virtual CTransform4f GetAudioEmitterTransform() const;
  virtual float GetAudioEmitterRadius() const;
  virtual void InstallAudioEmitter();
  virtual void RemoveAudioEmitter();
  virtual NAudioManager::EEmitterCategory GetAudioEmitterCategory() const;
  virtual void EntityGOCTransformChangedCallback(const CEntityGOC& entity);
  virtual void Notify_GameStateNoTimerUpdates();
  virtual void Notify_GameStateNormal();
  virtual EDecalClassification GetDecalClassification() const;
  virtual TShadowSources ResolveShadowSources();

  // Where it is.
  const CTransform4f& GetTransform() const;
  void SetTransform(const CTransform4f& xf);
  void SetTranslation(const CVector3f& translation);
  void SetScale(const CVector3f& scale);
  const CVector3f& GetScale() const;
  CTransform4f GetTransformWithScale() const;
  float GetYaw() const;
  float GetPitch() const;
  float GetRoll() const;
  CTransform4f GetLocatorTransform(int node) const;
  CTransform4f GetLocatorTransform(const CInt32POINodeMP1& node) const;
  CTransform4f GetLocatorTransform(const rstl::string& name) const;
  CTransform4f GetScaledLocatorTransform(int node) const;
  CTransform4f GetScaledLocatorTransform(const rstl::string& name) const;
  void ApplyCinematicRoot();

  // The model and its animation.
  bool HasModelData() const;
  void SetModelData(const CModelDataMP1& data, CStateManager& mgr);
  bool HasAnimation() const;
  CAnimDataMP1* AnimationData() const;
  const CAnimDataMP1* GetAnimationData() const;
  CChar* Character();
  const CChar* GetCharacter() const;
  CAdvancementDeltas UpdateAnimation(float dt, CStateManager& mgr, bool advTree);
  float GetAverageAnimVelocity(int anim) const;
  void SetSkinnedModel(const CObjectId& model);
  void SetIceDarkeningFactor(float factor);
  uchar GetGroupId() const;

  // Drawing.
  void SetRenderActive(bool active);
  void AddPreventRenderRequest();
  void RemovePreventRenderRequest();
  CAABoxOptional CalculateParticleRenderBounds();
  void SetPreRenderClipped(bool clipped);
  bool PreRenderShadow(CStateManager& mgr, const CFrustumPlanes& planes);
  void AddParticleEffectsToRenderer(const CStateManager& mgr) const;
  void EnsureRendered(const CStateManager& mgr) const;
  void EnsureRendered(const CStateManager& mgr, const CVector3f& pos, const CAABox& bounds) const;
  bool IsModelOpaque(const CStateManager& mgr) const;
  void RenderModelData(const CStateManager& mgr) const;
  void RenderParticleEffects(const CStateManager& mgr) const;
  void RenderDebugLocators(const CStateManager& mgr) const;
  void SetDrawShadow(bool draw);
  void CreateShadowIfNeeded();
  bool CanPrerenderUnsortedParts() const;
  void SetCalculateRenderBoundsWithoutRender(bool calculate);
  void SetPreRenderViaVisorEffectsManager(bool via);
  bool GetPreRenderViaVisorEffectsManager() const;

  // Touching and collision.
  bool GetParticipatesInTouch() const;
  bool GetUseInSortedLists() const;
  void SetUseInSortedLists(bool use);
  bool GetCallTouch() const;
  void SetCallTouch(bool call);
  void AddMaterial(EMaterialTypesMP1 m1, CStateManager& mgr);
  void AddMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, CStateManager& mgr);
  void AddMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3,
                   CStateManager& mgr);
  void AddMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3,
                   EMaterialTypesMP1 m4, CStateManager& mgr);
  void AddMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3,
                   EMaterialTypesMP1 m4, EMaterialTypesMP1 m5, CStateManager& mgr);
  void RemoveMaterial(EMaterialTypesMP1 m1, CStateManager& mgr);
  void RemoveMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, CStateManager& mgr);
  void RemoveMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3,
                      CStateManager& mgr);
  void RemoveMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3,
                      EMaterialTypesMP1 m4, CStateManager& mgr);
  void RemoveMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3,
                      EMaterialTypesMP1 m4, EMaterialTypesMP1 m5, CStateManager& mgr);
  void SetMaterialList(CStateManager& mgr, const CMaterialListMP1& list);
  const CMaterialFilterMP1& GetMaterialFilter() const;
  void SetMaterialFilter(CStateManager& mgr, const CMaterialFilterMP1& filter);
  void SetInFluid(bool in, TUniqueId fluid);

  // Scanning.
  CScannableObjectInfoMP1* GetScannableObjectInfo() const;
  void MoveScannableObjectInfoToActor(CActorMP1* actor, CStateManager& mgr);
  bool IsScannable() const;

  // Sounds. One, the "tracked" one, is kept until it is replaced or stopped.
  void UpdateSoundEmitterPositions();
  void StopLoopedSounds();
  void StopTrackedEmitterSound();
  CObjectId GetTrackedEmitterSoundId() const;
  CAudioHandle GetTrackedEmitterHandle() const;
  void PlayTrackedEmitterSound(CStateManager& mgr, CObjectId id, ETrackedEmitterShouldLoop loop);
  void ProcessSoundEvent(CObjectId id, int soundFlags, float weight, int flags, float fallOff,
                         float maxDist, uchar minVol, uchar maxVol, const CVector3f& toListener,
                         const CVector3f& position, int area, CStateManager& mgr,
                         ETrackUnloopedEmitter track);
  // The requested sound waits for the tracked one to be stopped. The text isn't used.
  void RequestPlayTrackedEmitterSound(CStateManager& mgr, CObjectId id,
                                      ETrackedEmitterShouldLoop loop, const char* why);
  void RequestStopTrackedEmitterSound(CStateManager& mgr, CObjectId id, const char* why);
  void PauseLoopedSounds();
  void UnpauseLoopedSounds();
  void SetMuted(bool muted);
  void SetVolume(uchar volume);
  void SetSoundEventPitchBend(int bend);
  void ClearSoundEventPitchBend();
  uint GetAudioEmitterId() const;

  // The game inlines these; the names are the GameCube game's.
  inline CModelDataMP1* ModelData() { return mModelData.get(); }
  inline const CModelDataMP1* GetModelData() const { return mModelData.get(); }
  inline CVector3f GetTranslation() const { return GetTransform().GetColumn(3); }
  inline const CMaterialListMP1& GetMaterialList() const { return mMaterial; }
  inline CMaterialListMP1& MaterialList() { return mMaterial; }
  inline const CModelFlagsMPT& GetModelFlags() const { return mDrawFlags; }
  inline void SetModelFlags(const CModelFlagsMPT& flags) { mDrawFlags = flags; }
  inline void SetParticlesDrawnApart(bool val) { mParticlesDrawnApart = val; }
  inline const CAABox& GetRenderBoundsCached() const { return mRenderBounds; }
  inline bool GetX1a8_29() const { return x1ab_5_; }
  inline void SetRenderBounds(const CAABox& bounds) { mRenderBounds = bounds; }
  inline CSimpleShadowMP1* Shadow() { return mShadow.get(); }
  inline const CSimpleShadowMP1* GetShadow() const { return mShadow.get(); }
  inline TUniqueId InFluidId() const { return mFluidId; }
  inline bool IsInFluid() const { return mFluidCounter != 0; }
  inline TUniqueId GetDrawParent() const { return mDrawParent; }
  inline void SetDrawParent(TUniqueId id) { mDrawParent = id; }
  inline int GetDrawnToken() const { return mDrawnToken; }
  inline void SetDrawnToken(int token) const { mDrawnToken = token; }
  inline int GetAddedToken() const { return mAddedToken; }
  inline void SetAddedToken(int token) const { mAddedToken = token; }
  inline bool GetNotInSortedLists() const { return mNotInSortedLists; }
  inline void SetNotInSortedLists(bool notIn) { mNotInSortedLists = notIn; }
  inline bool GetPreRenderClipped() const { return mPreRenderClipped; }
  inline int GetPreventRenderRequests() const { return mPreventRenderRequests; }
  inline bool Get_x1af() const { return x1af_; }
  inline bool GetDrawShadow() const { return mShadowEnabled; }
  inline bool GetMuted() const { return mMuted; }
  inline bool GetPointGeneratorParticles() const { return mPointGeneratorParticles; }
  inline void SetPointGeneratorParticles(bool active) { mPointGeneratorParticles = active; }
  inline EThermalFlags GetThermalFlags() const { return EThermalFlags(mThermalVisorFlags); }
  inline void SetThermalFlags(EThermalFlags flags) { mThermalVisorFlags = flags; }
  inline uchar GetTargetableVisorFlags() const { return mTargetableVisorFlags; }
  inline void SetEnableRender(bool enable) { mEnableRender = enable; }
  inline bool GetDoTargetDistanceTest() const { return mDoTargetDistanceTest; }
  inline void SetDoTargetDistanceTest(bool test) { mDoTargetDistanceTest = test; }
  inline bool GetTargetable() const { return mTargetable; }
  inline void Set_x1a8_29(bool set) { x1ab_5_ = set; }
  inline void SetTransformDirty() { // both bits; the name is a guess
    mNotInSortedLists = true;
    mTransformDirty = true;
  }
  inline bool GetTransformDirty() const { return mTransformDirty; }
  inline void ClearTransformDirty() { mTransformDirty = false; }
  inline void SetTargetable(bool targetable) { mTargetable = targetable; }
  inline void SetThermalHeat(float heat) { mThermalHeat = heat; } // the GameCube game's SetDamageMag()
  inline float GetThermalHeat() const { return mThermalHeat; }
  inline float GetParticleThermalHeat() const { return mParticleThermalHeat; }
  inline float GetSortBias() const { return mSortBias; } // these two's names are guesses
  inline void SetSortBias(float bias) { mSortBias = bias; }
  inline NGameWater::EWaterSortType GetWaterSortType() const { return mWaterSortType; }
  inline void SetWaterSortType(NGameWater::EWaterSortType type) { mWaterSortType = type; }
  inline void SetAlpha(float alpha) { mAlpha = alpha; }
  inline void ClearAlpha() { mAlpha.clear(); }
  inline float GetIceDarkeningFactor() const { return mIceDarkeningFactor; }
  inline void SetAnimRotationScale(float scale) { mAnimRotationScale = scale; }
  inline const CVector3f& Get_x1b8() const { return x1b8_; }
  inline void Set_x1b8(const CVector3f& v) { x1b8_ = v; }
  inline const CVector3f& Get_x1c4() const { return x1c4_; }
  inline void Set_x1c4(const CVector3f& v) { x1c4_ = v; }

private:
  bool UpdateBoundsUsedForShadow(const TShadowSources& sources);

  // The game inlines these; the names are guesses.
  inline CEntityGOC* EntityGOC() const { return mOwner->EntityGOC(); }
  inline CParticleFxManager* ParticleFx() const;
  inline void LoadScannableObjectInfo();
  inline void UpdateOwnerCanTouch() { mOwner->mCanTouch = GetParticipatesInTouch(); }
  inline void UpdateOwnerInSortedLists() { mOwner->mInSortedLists = mUseInSortedLists; }
  inline void MaterialsChanged(CStateManager& mgr);
  inline void ConnectUserEvents(CStateManager& mgr);
  inline void StopTrackedEmitterIfLooped();
  inline void EnableCharacterEvents(bool enable);

  rstl::single_ptr< CModelDataMP1 > mModelData;
  CMaterialListMP1 mMaterial;
  CMaterialFilterMP1 mMaterialFilter;
  CObjectId mTrackedSfxId;
  CAudioHandle mTrackedSfxHandle;
  rstl::single_ptr< CSimpleShadowMP1 > mShadow;
  rstl::reserved_vector< CAABox, 2 > mBoundsUsedForShadow;
  rstl::single_ptr< TCachedToken< CScannableObjectInfoMP1 > > mScanObjectInfo;
  CAABox mRenderBounds;
  CModelFlagsMPT mDrawFlags;
  float mAnimRotationScale; // guess: how much of the animation's rotation UpdateAnimation returns
  float mTime;              // when it was last activated
  int mPitchBend;
  TUniqueId mFluidId;
  TUniqueId mDrawParent;
  mutable int mDrawnToken; // guesses, from the GameCube game's order
  mutable int mAddedToken;
  float mThermalHeat;
  float mParticleThermalHeat;
  rstl::optional_object< float > mAlpha; // guess: drawn this transparent if set
  uchar mMaxVolume;
  rstl::reserved_vector< TUniqueId, 4 > mFluidIds;
  TGOCSlotHandleMemFun< CGameObjectComponent, const CEntityGOC& > mTransformChanged;
  rstl::single_ptr< ISlot > mUserEventConnection;
  CObjectId mScanObjectInfoId;
  int mPreventRenderRequests;
  rstl::reserved_vector< CAudioHandle, 2 > mNonLoopingSfxHandles;
  uint mNextNonLoopingSfxHandle : 3;
  uint mNotInSortedLists : 1;
  uint mTransformDirty : 1;
  uint mPreRenderClipped : 1;
  uint mShadowEnabled : 1;
  uint mShadowDirty : 1;
  uint mMuted : 1;
  uint mUseInSortedLists : 1;
  uint mCallTouch : 1;
  uint mGlobalTimeProvider : 1;
  uint mRenderUnsorted : 1;
  uint x1a9_5_ : 1; // the model writes depth first, in one way or another
  uint x1a9_6_ : 1;
  uint mPointGeneratorParticles : 1;
  uint mFluidCounter : 3;
  uint mThermalVisorFlags : 2;
  uint mEnablePitchBend : 1;
  uint mTargetableVisorFlags : 4;
  uint mEnableRender : 1;
  uint mDoTargetDistanceTest : 1;
  uint mTargetable : 1;
  uint x1ab_5_ : 1; // enemies set it
  bool mLoopedSoundsPaused;
  bool mPreRenderViaVisorEffectsManager;
  bool mParticlesDrawnApart; // guess: by the renderer, sorted, unless the thermal visor is on
  bool x1af_;
  float mSortBias;
  NGameWater::EWaterSortType mWaterSortType;
  CVector3f x1b8_; // for the ashes
  CVector3f x1c4_; // down at first; where the ice starts, turned by the actor
  float mIceDarkeningFactor;
  CObjectId mRequestedSfxId;
  ETrackedEmitterShouldLoop mRequestedSfxLoop;

  friend struct SActorMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SActorMP1Layout {
  CHECK_OFFSETOF(CActorMP1, mModelData, 0x20);
  CHECK_OFFSETOF(CActorMP1, mMaterialFilter, 0x30);
  CHECK_OFFSETOF(CActorMP1, mTrackedSfxId, 0x48);
  CHECK_OFFSETOF(CActorMP1, mShadow, 0x60);
  CHECK_OFFSETOF(CActorMP1, mBoundsUsedForShadow, 0x68);
  CHECK_OFFSETOF(CActorMP1, mScanObjectInfo, 0xa0);
  CHECK_OFFSETOF(CActorMP1, mDrawFlags, 0xc0);
  CHECK_OFFSETOF(CActorMP1, mFluidId, 0xec);
  CHECK_OFFSETOF(CActorMP1, mAlpha, 0x104);
  CHECK_OFFSETOF(CActorMP1, mMaxVolume, 0x10c);
  CHECK_OFFSETOF(CActorMP1, mFluidIds, 0x110);
  CHECK_OFFSETOF(CActorMP1, mTransformChanged, 0x140);
  CHECK_OFFSETOF(CActorMP1, mUserEventConnection, 0x180);
  CHECK_OFFSETOF(CActorMP1, mPreventRenderRequests, 0x198);
  CHECK_OFFSETOF(CActorMP1, mNonLoopingSfxHandles, 0x19c);
  CHECK_OFFSETOF(CActorMP1, mLoopedSoundsPaused, 0x1ac);
  CHECK_OFFSETOF(CActorMP1, mSortBias, 0x1b0);
  CHECK_OFFSETOF(CActorMP1, x1b8_, 0x1b8);
  CHECK_OFFSETOF(CActorMP1, x1c4_, 0x1c4);
  CHECK_OFFSETOF(CActorMP1, mIceDarkeningFactor, 0x1d0);
  CHECK_OFFSETOF(CActorMP1, mRequestedSfxLoop, 0x1e4);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CActorMP1, 0x200);
