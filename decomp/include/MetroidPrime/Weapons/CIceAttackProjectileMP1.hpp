#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameArea;
class CPhysicsActorMP1;

// A wave of ice that runs along the ground, turns after its target and leaves pieces behind, which explode one by one
// once it has stopped.
class CIceAttackProjectileMP1 : public CActorMP1 {
public:
  CIceAttackProjectileMP1(CStateManager& mgr, const CEntityInfoMP1& info, CGameArea& area,
                          TToken< CGenDescription > trail, TToken< CGenDescription > explosion,
                          TToken< CGenDescription > moving, TUniqueId owner, const CTransform4f& xf,
                          const CDamageInfoMP1& damage, const CAABox& bounds, float speed, float turnSpeed,
                          const SPlayerFrozenStateDataShip1& frozenData, CObjectId movingSound,
                          CObjectId explosionSound);
  ~CIceAttackProjectileMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void CalculateRenderBounds() override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  // The two always change together: Metroid Prime's go on through walls.
  inline void SetUseWorldRay(bool use) {
    mUseWorldRay = use;
    mStopsAtWalls = !use;
  }

private:
  class CTrailObject {
  public:
    CTrailObject(CElementGen* gen, TUniqueId collisionId, const CVector3f& position, const CVector3f& normal,
                 const CVector3f& step);

    void StartExplosion(CElementGen* gen, CStateManager& mgr);
    void DeleteCollisionObject(CStateManager& mgr);
    void Update(float dt, CStateManager& mgr, const CPhysicsActorMP1* owner, CEntityMP1& projectile);
    void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const;
    bool ExplosionStarted() const;
    bool ExplosionFinished() const;
    inline const CVector3f& GetPosition() const { return mPosition; }
    inline void AccumulateRenderBounds(CAABox& bounds) const;

  private:
    rstl::auto_ptr< CElementGen > mTrail;
    rstl::auto_ptr< CElementGen > mExplosion;
    TUniqueId mCollisionId;
    float mElapsed;
    CVector3f mPosition;
    CVector3f mNormal;
    CVector3f mStep;
    uint mCreatedParticles;
    bool mCollisionActive;
    bool mExplosionStarted;
  };
  CHECK_SIZEOF(CTrailObject, 0x58);

  void CreateTrailObject(CStateManager& mgr, const CVector3f& normal, float dt);
  void UpdateTrailObjects(float dt, CStateManager& mgr);

  NEffectUtils::SExternalDataHelper mParticleData;
  TToken< CGenDescription > mTrailDesc;
  TToken< CGenDescription > mExplosionDesc;
  TToken< CGenDescription > mMovingDesc;
  rstl::auto_ptr< CElementGen > mMovingGen;
  rstl::vector< CTrailObject > mTrailObjects;
  TUniqueId mOwnerId;
  CDamageInfoMP1 mDamage;
  CDamageInfoMP1 mCurrentDamage;
  rstl::optional_object< CAABox > mBounds;
  float mSpeed;
  float mTurnSpeed;
  float mMoveTime;
  float mExplosionTimer;
  int mFrameCount;
  SPlayerFrozenStateDataShip1 mFrozenData;
  CObjectId mMovingSoundId;
  CObjectId mExplosionSoundId;
  bool mFinishedMoving;
  bool mExplosionSoundStarted;
  bool mUseWorldRay;
  bool mStopsAtWalls; // the name is a guess
  CAudioHandle mMovingSound;
  CAudioHandle mExplosionSound;

  friend struct SIceAttackProjectileMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SIceAttackProjectileMP1Layout {
  CHECK_OFFSETOF(CIceAttackProjectileMP1, mParticleData, 0x1e8);
  CHECK_OFFSETOF(CIceAttackProjectileMP1, mMovingGen, 0x250);
  CHECK_OFFSETOF(CIceAttackProjectileMP1, mDamage, 0x274);
  CHECK_OFFSETOF(CIceAttackProjectileMP1, mBounds, 0x2d4);
  CHECK_OFFSETOF(CIceAttackProjectileMP1, mSpeed, 0x2f0);
  CHECK_OFFSETOF(CIceAttackProjectileMP1, mFrozenData, 0x304);
  CHECK_OFFSETOF(CIceAttackProjectileMP1, mFinishedMoving, 0x364);
  CHECK_OFFSETOF(CIceAttackProjectileMP1, mExplosionSound, 0x36c);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CIceAttackProjectileMP1, 0x380);
