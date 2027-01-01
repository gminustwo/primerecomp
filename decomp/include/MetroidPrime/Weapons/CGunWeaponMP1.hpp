#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Graphics/NMaterialRainMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Weapons/GunController/SamusGun.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CChar;
class CElementGen;
class CEntityMP1;
class CEnvFxManagerMP1;
class CGenDescription;
class CGunControllerMP1;
class CManagedEmitterEffectModule;
class CModelFlagsMPT;
class CRainSplashGenMP1;
class CSceneProxy;
class CStateManager;
class CWeaponDescription;
class IMP1EntityBaseGOC;
struct SWeaponInfoMP1;

class CVelocityInfoMP1 {
public:
  inline const CVector3f& GetVelocity(int i) const { return mVelocity[i]; }
  inline bool GetTargetHoming(int i) const { return mTargetHoming[i]; }

private:
  friend class CGunWeaponMP1;

  rstl::reserved_vector< CVector3f, 2 > mVelocity;
  rstl::reserved_vector< bool, 2 > mTargetHoming;
  rstl::reserved_vector< float, 2 > mTrat;
};
CHECK_SIZEOF(CVelocityInfoMP1, 0x30);

// One of the arm cannon's beams.
class CGunWeaponMP1 {
public:
  enum ESecondaryFxType { kSFT_None, kSFT_Charge, kSFT_ToCombo, kSFT_CancelCharge };
  enum EDefaultAnim { kDA_Zero, kDA_One, kDA_Two }; // the names are placeholders
  enum EFreezePhase { kFP_None, kFP_Frozen, kFP_Thawed };
  enum EDrawFlag : uchar { kDF_None = 0, kDF_SuitArm = 1, kDF_Max = 8 };
  typedef rstl::enum_bit_field< EDrawFlag, uchar, kDF_Max > TDrawFlags;

  // Something of the model that follows the charge: a material's value or a part to show.
  struct CGunChargeEffect {
    void Update(CChar& chr, float t) const;

    int mName;
    float mStart;
    float mEnd;
    int mType; // 0: a material's value, 1: a part
  };

  CGunWeaponMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type,
                IMP1EntityBaseGOC& owner, EMaterialTypesMP1 playerMaterial, const CVector3f& scale);
  virtual ~CGunWeaponMP1();

  virtual void Reset(CStateManager& mgr);
  virtual void PlayAnim(SamusGun::ELegacyAnimType type, bool loop);
  virtual void PreRenderGunFx(const CStateManager& mgr, const CTransform4f& xf);
  virtual void PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf);
  virtual void UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                           const rstl::ncrc_ptr< CSceneProxy >& scene);
  virtual void Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
                    CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf,
                    CStateManager& mgr, CEntityMP1& entity, TUniqueId homingTarget, float scale);
  virtual void EnableFx(bool enable);
  virtual void EnableSecondaryFx(CStateManager& mgr, ESecondaryFxType type,
                                 const rstl::ncrc_ptr< CSceneProxy >& scene);
  virtual void PreRender(const CStateManager& mgr, const CTransform4f& xf);
  virtual void Draw(const CStateManager& mgr, const CTransform4f& xf, const CModelFlagsMPT& flags,
                    TDrawFlags drawFlags) const;
  virtual void DrawMuzzleFx(const CStateManager& mgr) const;
  virtual void Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr);
  virtual void Load(CStateManager& mgr, EDefaultAnim anim);
  virtual void Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene);
  virtual bool IsLoaded() const;
  virtual rstl::optional_object< int > GetProjectileRicochetCountOverride() const;

  void AllocResPools(CPlayerStateMP1::EBeamId beam);
  void FreeResPools();
  const SWeaponInfoMP1& GetWeaponInfo() const;
  void LoadMuzzleFx(float dt, CStateManager& mgr, IMP1EntityBaseGOC& owner);
  void LoadGunModels(IMP1EntityBaseGOC& owner, CStateManager& mgr);
  void LoadSuitArm(CStateManager& mgr, IMP1EntityBaseGOC& owner);
  void SetCurrentAreaId(CStateManager& mgr, TAreaId area);
  void AddChargeMaterialEffect(const rstl::string& name, float start, float end);
  void AddChargeVisibilityEffect(const rstl::string& name);
  void LoadProjectileData(CStateManager& mgr);
  bool PlayPasAnim(SamusGun::EAnimationState state, CStateManager& mgr, CEntityMP1& entity,
                   float angle);
  bool IsChargeAnimOver() const;
  void ActivateCharge(CStateManager& mgr, bool enable, bool resetEffect);
  void LoadAnimations();
  bool IsAnimsLoaded() const;
  void LoadFxIdle(float dt, CStateManager& mgr, IMP1EntityBaseGOC& owner);
  bool IsChargeShotMuzzleFlashFinished() const;
  void UpdateMuzzleFx(float dt, const CVector3f& scale, const CTransform4f& xf, bool emitting);
  bool IsMuzzleFlashFinished() const;
  void UpdateMuzzleFlash(const CStateManager& mgr, float dt, const CVector3f& scale,
                         const CTransform4f& xf);
  void UpdateChargeShotMuzzleFlash(const CStateManager& mgr, float dt, const CVector3f& scale,
                                   const CTransform4f& xf);
  void EnableMuzzleFxRender(bool enable);
  CElementGen* GetChargeMuzzleFx() const;
  float GetMuzzleFxHeat() const;
  void SetHeatVisualLevel(float level);
  void UpdateChargeEffects(float t);
  void DrawHologram(const CStateManager& mgr, const CTransform4f& xf,
                    const CModelFlagsMPT& flags) const;
  void DrawGunWithRain(const CStateManager& mgr, const CTransform4f& xf,
                       const CModelFlagsMPT& flags) const;
  void DrawUpperArmForTransition(const CStateManager& mgr, const CTransform4f& xf,
                                 const CModelFlagsMPT& flags) const;
  void DrawHologramTransition(const CStateManager& mgr, const CTransform4f& xf,
                              const CVector3f& normal, const CVector3f& point) const;
  CDamageInfoMP1 GetDamageInfo(CStateManager& mgr, CPlayerStateMP1::EChargeStage chargeState,
                               float chargeFactor);
  void StartMuzzleFlash(CStateManager& mgr, CEntityMP1& entity);
  int GetShootAnimId(const CAnimDataMP1& animData, CPlayerStateMP1::EChargeStage chargeState) const;
  void ReturnToDefault(CStateManager& mgr, CEntityMP1& entity);
  int GetFreeLookSetId() const;
  bool ComboFireOver() const;
  void EnterFidget(CStateManager& mgr, CEntityMP1& entity, SamusGun::EFidgetType type, int animSet);
  CAABox GetBounds() const;
  CAABox GetBounds(const CTransform4f& xf) const;
  void AsyncLoadFidget(CStateManager& mgr, SamusGun::EFidgetType type, int animSet);
  void UnLoadFidget();
  bool IsFidgetLoaded();
  void Freeze(CStateManager& mgr, IMP1EntityBaseGOC& owner, EFreezePhase phase);
  void UpdateRain(const CEnvFxManagerMP1& envFx, float dt);

  static const char* const skMuzzleLocator;

  // The game inlines these; the names are the GameCube game's or guesses.
  inline rstl::optional_object< CModelDataMP1 >& SolidModelData() { return mSolidModelData; }
  inline const rstl::optional_object< CModelDataMP1 >& GetSolidModelData() const {
    return mSolidModelData;
  }
  inline const CVelocityInfoMP1& GetVelocityInfo() const { return mVelInfo; }
  inline void SetRainSplashGenerator(CRainSplashGenMP1* gen) { mRainSplashGenerator = gen; }
  inline void SetTransform(const CTransform4f& xf) { mXf = xf; }
  inline bool IsCharged() const { return mEnableCharge; }
  inline EWeaponType GetType() const { return mWeaponType; }
  inline TCachedToken< CGenDescription >& XferEffect() { return x4c0_; }
  inline void SetX610_4(bool b) { x610_4_ = b; } // a placeholder
  inline void LockSuitArm() { x610_3_ = true; }  // guess
  inline void EnableCharge(bool enable) { mEnableCharge = enable; }

protected:
  CTransform4f mXf;
  CVector3f mScale;
  rstl::optional_object< CModelDataMP1 > mSolidModelData;
  rstl::optional_object< CModelDataMP1 > x110_; // the other models: hologram, suit arm, ...
  rstl::optional_object< CModelDataMP1 > x1dc_;
  rstl::optional_object< CModelDataMP1 > x2a8_;
  rstl::optional_object< CModelDataMP1 > x374_;
  rstl::ncrc_ptr< CSceneProxy > mSceneProxy;
  CObjectId x450_;
  CObjectId x460_;
  CObjectId mAreaAssetId;
  rstl::single_ptr< CGunControllerMP1 > mGunController;
  rstl::reserved_vector< TCachedToken< CWeaponDescription >, 2 > mWeapons;
  TCachedToken< CGenDescription > x4c0_;
  rstl::reserved_vector< TCachedToken< CGenDescription >, 2 > mMuzzleEffects;
  rstl::reserved_vector< TCachedToken< CGenDescription >, 2 > mFrozenEffects;
  TCachedToken< CGenDescription > mXferEffect; // guess
  rstl::reserved_vector< rstl::auto_ptr< CParticleGen >, 2 > mMuzzleGenerators;
  rstl::single_ptr< CManagedEmitterEffectModule > mMuzzleFlash;
  rstl::single_ptr< CManagedEmitterEffectModule > mChargeShotMuzzleFlash;
  rstl::single_ptr< CElementGen > mFrozenGenerator;
  CRainSplashGenMP1* mRainSplashGenerator;
  EWeaponType mWeaponType;
  TUniqueId mPlayerId;
  EMaterialTypesMP1 mPlayerMaterial;
  ESecondaryFxType mEnabledSecondaryEffect;
  CVelocityInfoMP1 mVelInfo;
  CPlayerStateMP1::EBeamId mBeamId;
  EFreezePhase mFrozenEffect;
  uint mMuzzleEffectIdx;
  int mLoadFlags;
  CObjectId mAncsId;
  TAreaId mAreaId;
  EDefaultAnim mDefaultAnim;
  bool x610_0_ : 1;
  bool mEnableCharge : 1;
  bool mLoaded : 1;
  bool x610_3_ : 1;
  bool x610_4_ : 1;
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > x618_; // what the rain falls on
  NEffectUtils::SExternalDataHelper mParticleData;
  NMaterialRainMPT::SRainMaterialParams x660_;
  rstl::reserved_vector< CGunChargeEffect, 5 > mChargeEffects;

  friend struct SGunWeaponMP1Layout;
};
CHECK_SIZEOF(CGunWeaponMP1, 0x6f0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGunWeaponMP1Layout {
  CHECK_OFFSETOF(CGunWeaponMP1, mSolidModelData, 0x44);
  CHECK_OFFSETOF(CGunWeaponMP1, mSceneProxy, 0x440);
  CHECK_OFFSETOF(CGunWeaponMP1, mGunController, 0x480);
  CHECK_OFFSETOF(CGunWeaponMP1, mMuzzleEffects, 0x4d8);
  CHECK_OFFSETOF(CGunWeaponMP1, mXferEffect, 0x548);
  CHECK_OFFSETOF(CGunWeaponMP1, mMuzzleGenerators, 0x560);
  CHECK_OFFSETOF(CGunWeaponMP1, mMuzzleFlash, 0x588);
  CHECK_OFFSETOF(CGunWeaponMP1, mRainSplashGenerator, 0x5a0);
  CHECK_OFFSETOF(CGunWeaponMP1, mVelInfo, 0x5b8);
  CHECK_OFFSETOF(CGunWeaponMP1, mBeamId, 0x5e8);
  CHECK_OFFSETOF(CGunWeaponMP1, mAncsId, 0x5f8);
  CHECK_OFFSETOF(CGunWeaponMP1, mAreaId, 0x608);
  CHECK_OFFSETOF(CGunWeaponMP1, mParticleData, 0x628);
  CHECK_OFFSETOF(CGunWeaponMP1, mChargeEffects, 0x69c);
};
#pragma clang diagnostic pop
