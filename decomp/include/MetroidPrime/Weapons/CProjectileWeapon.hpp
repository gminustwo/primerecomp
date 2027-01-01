#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioSoundEffect;
class CDecalDescription;
class CElementGen;
class CGenDescription;
class CModel;
class CParticleGroupSceneNodeProxy;
class CParticleSwoosh;
class CSceneProxy;
class CStateManager;
class IParticleRenderNodeBuilder;

namespace NEvaluator {
class CVarContext;
}

// What a particle effect can belong to: another one, or a projectile. The name is a guess.
class IParticleParent {
public:
  virtual ~IParticleParent() {}
  virtual const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& GetGroupNodeProxy() const = 0;
  virtual uint GetResType() const = 0;
  virtual IParticleParent* GetParent() const = 0; // the result's type is a guess
  virtual bool IsCParticleGen() const = 0;
};

// What a projectile's description is flown by. The name is a guess: only its table shows that there is one.
class IProjectileWeapon {
public:
  virtual ~IProjectileWeapon() {}
};

// What two beams and a trail were drawn with on the GameCube; none is ever made. The name is a guess.
struct SBillboardEffects {};

// How a projectile flies and looks, by its description. The names of the fields are the GameCube
// game's, or guesses.
class CProjectileWeapon : public IProjectileWeapon, public IParticleParent {
public:
  enum EProjectileTurnRateEvaluationTime : uchar { kTR_Start, kTR_CurrentFrame }; // guesses

  CProjectileWeapon(const TToken< CWeaponDescription >& desc,
                    const rstl::ncrc_ptr< CSceneProxy >& scene,
                    const rstl::intrusive_ptr< CParticleExternalData >& data,
                    const IParticleRenderNodeBuilder* builder, uint seed, const CObjectId& id,
                    const CVector3f& origin, const CTransform4f& orientation,
                    const CVector3f& worldVelocity, const CVector3f& scale, uint flags,
                    EProjectileTurnRateEvaluationTime turnRateTime);
  ~CProjectileWeapon() override;
  virtual bool Update(double dt);
  virtual void RenderParticles(const CStateManager& mgr) const;
  virtual void Render() const;
  virtual CVector3f GetTranslation() const;
  virtual CTransform4f GetTransformNoTranslation() const;
  bool IsCParticleGen() const override;
  const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& GetGroupNodeProxy() const override;
  uint GetResType() const override;
  virtual void RenderParticlesImmediate(const CStateManager& mgr) const;
  IParticleParent* GetParent() const override;

  static uint ResType(); // the return type is a guess
  static float GetTickTime();

  void InitialUpdate();
  bool IsSystemDeletable() const;
  void DeactivateProjectile();
  void SetParticleEmission(bool emit);
  void SetMaxLifetime(int frames);
  void SetParticleFxScale(const CVector3f& scale);
  int GetDirectChildSystemCount() const;
  void SetRelativeOrientation(const CTransform4f& xf);
  void SetRelativeOrientation(const CQuaternion& orientation);
  void SetWorldSpaceOrientation(const CTransform4f& xf);
  void SetOrientation(const CTransform4f& xf);
  void SetInitialOrientation(const CTransform4f& xf);
  void SetInitialTranslation(const CVector3f& pos);
  void SetVelocity(const CVector3f& velocity);
  const CVector3f& GetVelocity() const;
  void SetGravity(const CVector3f& gravity);
  const CVector3f& GetGravity() const;
  float GetMaxTurnRate() const; // in degrees per second
  bool IsMissileHoming() const;
  void UpdateParticleFX();
  void UpdateChildTransforms();
  void UpdatePSTranslationAndOrientation(double dt, NEvaluator::CVarContext& ctx);
  void SetupRenderProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                        const rstl::intrusive_ptr< CParticleExternalData >& data,
                        const IParticleRenderNodeBuilder* builder);
  uint GenerateRandomSeedForChildSystem(const CObjectId& id) const;
  void AddChildSystemsToCollectionRecursive(
      const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const;
  void SetWorldTranslationOffset(const CVector3f& offset); // does nothing
  CAABoxOptional GetBounds() const;

  // What happens when it hits something; the explosion's particle, if it has one.
  rstl::optional_object< TLockedToken< CGenDescription > >
  CollisionOccured(EWeaponCollisionResponseTypes type, bool deflected, bool useTarget, bool b,
                   const CVector3f& pos, const CVector3f& normal, const CVector3f& target, bool x);
  rstl::optional_object< TLockedToken< CAudioSoundEffect > >
  GetSoundIdForCollision(EWeaponCollisionResponseTypes type) const;
  rstl::optional_object< TLockedToken< CDecalDescription > >
  GetDecalForCollision(EWeaponCollisionResponseTypes type) const;
  float GetAudibleRangeFromCollisionResponse() const;
  float GetAudibleFallOffFromCollisionResponse() const;

  // The game inlines these; the names are the GameCube game's.
  inline TLockedToken< CWeaponDescription > GetWeaponDescription() const { return mWeaponDesc; }
  inline bool IsProjectileActive() const { return mActive; }
  inline double GameTime() const { return mCurTime; }

private:
  struct SChildTransform;

  // The names of these are the older games', or guesses.
  void GetChildTransform(SChildTransform& xf) const;
  void SetChildTransform(CElementGen& gen, const SChildTransform& xf) const;
  void SetChildTransform(CParticleSwoosh& swoosh, const SChildTransform& xf) const;
  void UpdateChild(rstl::single_ptr< CElementGen >& gen, const SChildTransform& xf);
  void UpdateChild(rstl::single_ptr< CParticleSwoosh >& swoosh, const SChildTransform& xf);
  void UpdateChildSystems(SChildTransform& xf);

  TLockedToken< CWeaponDescription > mWeaponDesc;
  uint mSeed;
  CRandom16 mRandom;
  CRandom16 mTurnRandom; // guess
  CQuaternion mInitialOrientation;
  CQuaternion mRelativeOrientation;
  CVector3f mStartOffset;
  CVector3f mWorldVelocity;
  CVector3f mWorldVelocityOffset;
  CVector3f mWorldOffset;
  CVector3f mPreviousLocalOffset;
  CVector3f mLocalOffset;
  CVector3f mTweenOffset;
  CVector3f mParticleOffset;
  CVector3f mParticleScale;
  CVector3f xc0_;
  CVector3f mScale;
  CVector3f mVelocity;
  CVector3f mGravity;
  CColor4f16 mColor;
  rstl::single_ptr< SBillboardEffects > mBillboards;
  double mCurTime;
  double mRemainderTime;
  float mMaxTurnRate;
  uint mFlags;
  int mLifetime;
  int mFramesThisUpdate;
  int mCurFrame;
  int mLastParticleFrame;
  int x128_;
  rstl::ncrc_ptr< CParticleGroupSceneNodeProxy > mGroupNodeProxy;
  rstl::single_ptr< CElementGen > mAPSMGen;
  rstl::single_ptr< CElementGen > mAPS2Gen;
  rstl::optional_object< CToken > mModel;
  rstl::single_ptr< CParticleSwoosh > mSwoosh1;
  rstl::single_ptr< CParticleSwoosh > mSwoosh2;
  rstl::single_ptr< CParticleSwoosh > mSwoosh3;
  EProjectileTurnRateEvaluationTime mTurnRateTime;
  bool mTransformSet : 1;
  bool x181_1_ : 1;
  bool mSREL : 1; // its particles go on in its own space
  bool mActive : 1;
  bool mAPSO : 1; // these are the description's
  bool mAP11 : 1;
  bool mAP21 : 1;
  bool mAS11 : 1;
  bool mAS12 : 1;
  bool mAS13 : 1;
  bool mTCND : 1;
  bool mVMD2 : 1;

  friend struct SProjectileWeaponLayout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SProjectileWeaponLayout {
  CHECK_OFFSETOF(CProjectileWeapon, mWeaponDesc, 0x10);
  CHECK_OFFSETOF(CProjectileWeapon, mSeed, 0x28);
  CHECK_OFFSETOF(CProjectileWeapon, mInitialOrientation, 0x34);
  CHECK_OFFSETOF(CProjectileWeapon, mWorldOffset, 0x78);
  CHECK_OFFSETOF(CProjectileWeapon, mLocalOffset, 0x90);
  CHECK_OFFSETOF(CProjectileWeapon, mVelocity, 0xd8);
  CHECK_OFFSETOF(CProjectileWeapon, mCurTime, 0x100);
  CHECK_OFFSETOF(CProjectileWeapon, mMaxTurnRate, 0x110);
  CHECK_OFFSETOF(CProjectileWeapon, mGroupNodeProxy, 0x130);
  CHECK_OFFSETOF(CProjectileWeapon, mAPSMGen, 0x140);
  CHECK_OFFSETOF(CProjectileWeapon, mSwoosh1, 0x168);
  CHECK_OFFSETOF(CProjectileWeapon, mTurnRateTime, 0x180);
};
#pragma clang diagnostic pop
