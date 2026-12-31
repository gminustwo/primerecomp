#include "MetroidPrime/Enemies/CPuddleSporeMP1.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsStateMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionManagerMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

int CPuddleSporeMP1::kEyeCount = 16;
const char* CPuddleSporeMP1::kEyeLocators[] = {
    "Glow_1_LCTR",  "Glow_2_LCTR",  "Glow_3_LCTR",  "Glow_4_LCTR",  "Glow_5_LCTR",  "Glow_6_LCTR",
    "Glow_7_LCTR",  "Glow_8_LCTR",  "Glow_9_LCTR",  "Glow_10_LCTR", "Glow_11_LCTR", "Glow_12_LCTR",
    "Glow_13_LCTR", "Glow_14_LCTR", "Glow_15_LCTR", "Glow_16_LCTR",
};

CPuddleSporeMP1::CPuddleSporeMP1(CStateManager& mgr, CPatternedMP1::EFlavorType flavor,
                                 const CEntityInfoMP1& info, const CTransform4f& xf,
                                 const CModelDataMP1& model, const CPatternedInfoMP1& pInfo,
                                 CPatternedMP1::EColliderType collider, CObjectId glowFx,
                                 float glowDuration, float attackDelay, float turnDelay, float x83c,
                                 float knockPlayerImpulse, const CActorParametersMP1& actParams,
                                 CObjectId weapon, const CDamageInfoMP1& damage,
                                 float cameraBlockerRadius)
: CPatternedMP1(kPA_PuddleSpore, flavor, info, xf, model, pInfo, kMT_Flyer, collider,
                CBodyStateInfoMP1::kBT_Restricted, actParams, CKnockBackMgrMP1::kCS_Medium)
, mParticleData(mgr)
, mStateTime(0.f)
, mGlowTime(0.f)
, mGlowDuration(glowDuration)
, mAttackDelay(attackDelay)
, mTurnDelay(turnDelay)
, x83c_(x83c)
, mKnockPlayerImpulse(knockPlayerImpulse)
, mBodyOrigin(pInfo.GetBodyOrigin())
, mHalfExtent(pInfo.GetHalfExtent())
, mHeight(pInfo.GetHeight())
, mHeightOffset(0.f)
, mHeightScale(1.f)
, mCollisionSet(CPatternedCollisionManagerMP1::kNoSet)
, mCollisionState(0)
, mAnimProgress(0)
, mGlowDescription(NParticleUtilsMP1::build_gen_description(
      glowFx, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mProjectileInfo(weapon, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), damage)
, mUpdateStateTime(false)
, mUpdateGlowTime(false)
, mDealsContactDamage(true)
, mCameraBlockerIndex(-1)
, mCameraBlockerRadius(cameraBlockerRadius) {
  mParticles.reserve(kEyeCount);
  mEyeSegIds.reserve(kEyeCount);
  for (int i = 0; i < kEyeCount; ++i) {
    mParticles.push_back(rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), mGlowDescription,
        NParticleUtilsMP1::build_params(mgr, *Area(), &info, mParticleData.mData))));
    mEyeSegIds.push_back(GetAnimationData()->GetLocatorSegId(rstl::string(kEyeLocators[i])));
  }

  mProjectileInfo.Token().Lock();
  KnockBackCtrl().EnableKnockBackPhysics(false);
  SetDrawShadow(false);
}

CPuddleSporeMP1::~CPuddleSporeMP1() {}

void* CPuddleSporeMP1::TypesMatch(int type) const {
  if (type == kTI_CPuddleSporeMP1) {
    return const_cast< CPuddleSporeMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CPuddleSporeMP1::PreThink(float dt, CStateManager& mgr) {
  const CAABox box = CalculateBoundingBox();
  if (mCollisionState == 2) {
    AddMaterial(kMT_SolidCharacter, mgr);
  } else {
    RemoveMaterial(kMT_SolidCharacter, mgr);
  }
  UpdateBoundingState(box, mgr, dt);
  CPatternedMP1::PreThink(dt, mgr);
}

void CPuddleSporeMP1::Think(float dt, CStateManager& mgr) {
  if (mUpdateGlowTime) {
    mGlowTime += dt;
  }
  if (mUpdateStateTime) {
    mStateTime += dt;
  }
  HealthInfo(mgr)->SetHP(1000000.f);
  const CColor4f color = CColor4f::Lerp(CColor4f(1.f, 1.f, 1.f, 0.f), CColor4f(1.f, 1.f, 1.f, 1.f),
                                        CMath::FastMin(mGlowTime / mGlowDuration, 1.f));
  for (int i = 0; i < kEyeCount; ++i) {
    const CTransform4f xf = GetLctrTransform(mEyeSegIds[i]);
    NParticleUtilsMP1::elementgen_set_modulation_color(*mParticles[i],
                                                       CColor4i::FromColor4f(color));
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticles[i], xf.GetTranslation());
    mParticles[i]->Update(dt, NParticle::TUpdateFlags(1));
  }
  CPatternedMP1::Think(dt, mgr);
}

void CPuddleSporeMP1::Render(const CStateManager& mgr) const {
  CPatternedMP1::Render(mgr);
  if (mGlowTime > 0.01f) {
    for (const rstl::auto_ptr< CElementGen >& particle : mParticles) {
      NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *particle,
                                         1.f);
    }
  }
}

void CPuddleSporeMP1::FluidFXThink(CActorMP1::EFluidState state, CScriptWaterMP1& water,
                                   CStateManager& mgr) {
  if (state == kFS_InFluid &&
      GameLogicMP1(mgr).GetFluidPlaneManager()->GetLastRippleDeltaTime(GetUniqueId()) >= 2.9f) {
    CVector3f center = GetTranslation();
    center.SetY(water.GetTriggerBoundsWR().GetMaxPoint().GetY());
    water.FluidPlane().CreateRipple(GetUniqueId(), center, 2.f, water, mgr);
  }
}

void CPuddleSporeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  switch (msg) {
  case kSM_InvulnDamage:
    break;
  case kSM_InitializedInArea:
    SetupCollisionManager(mgr);
    AddMaterial(kMT_Stone, mgr);
    CollisionManager().SetCollisionSetMaterial(mgr, mCollisionSet, kMT_Stone,
                                               CPatternedCollisionManagerMP1::kMA_Add);
    ApplyCameraBlockerCollisionFilters(mgr);
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
    break;
  case kSM_Registered: {
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Add(kMT_NoStaticCollision);
    SetMaterialFilter(mgr, filter);
    const rstl::ncrc_ptr< CCollidableObject > object = rstl::make_ncrc_ptr< CCollidableAABox >(
        GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
        CalculateBoundingBox());
    SetCollisionObject(mgr, object);
    BodyCtrl()->Activate(mgr);
    break;
  }
  default:
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
    break;
  }
}

void CPuddleSporeMP1::SetupCollisionManager(CStateManager& mgr) {
  static const char* const skSideLocators[] = {
      "EYE_1_LCTR", "EYE_2_LCTR", "EYE_3_LCTR", "EYE_4_LCTR", "EYE_5_LCTR", "EYE_6_LCTR",
  };
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(8);
  const CSegId top = GetAnimationData()->GetLocatorSegId(rstl::string_l("Top_SDK"));
  const SJointCollisionDescriptionMP1 topJoint =
      SJointCollisionDescriptionMP1::SphereCollision(top, 3.5f, rstl::string_l("PuddleTop"), 100000.f);
  joints.push_back(topJoint);
  for (int i = 0; i < 6; ++i) {
    const CSegId id = GetAnimationData()->GetLocatorSegId(rstl::string_l(skSideLocators[i]));
    const SJointCollisionDescriptionMP1 joint =
        SJointCollisionDescriptionMP1::SphereCollision(id, 1.f, rstl::string_l("PuddleSide"), 100000.f);
    joints.push_back(joint);
  }
  if (mCameraBlockerRadius > 0.f) {
    const CSegId id = GetAnimationData()->GetLocatorSegId(rstl::string_l("root"));
    const SJointCollisionDescriptionMP1 joint = SJointCollisionDescriptionMP1::SphereCollision(
        id, mCameraBlockerRadius, rstl::string_l("PuddleCameraBlocker"), 100000.f);
    mCameraBlockerIndex = joints.size();
    joints.push_back(joint);
  }
  const rstl::auto_ptr< CCollisionActorManagerMP1 > manager(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, GetActive()));
  mCollisionSet =
      CollisionManager().AddCollisionSet(manager, CCollisionActorManagerMP1::kUO_WorldSpace);
  CollisionManager().SetCollisionSetHealth(mgr, mCollisionSet, *HealthInfo(mgr));
  CollisionManager().SetCollisionSetVulnerability(mgr, mCollisionSet,
                                                  CDamageVulnerabilityMP1::sPassThruVulnerability);
  CollisionManager().SetCollisionSetMaterialFilterExclude(
      mgr, mCollisionSet, CMaterialListMP1(kMT_Player), CPatternedCollisionManagerMP1::kMA_Add);
  CMaterialFilterMP1 filter = GetMaterialFilter();
  filter.ExcludeList().Add(kMT_CollisionActor);
  SetMaterialFilter(mgr, filter);
}

// Lets the camera collide with the sphere around the whole spore; what the bit means is a guess.
void CPuddleSporeMP1::ApplyCameraBlockerCollisionFilters(CStateManager& mgr) {
  if (mCameraBlockerIndex >= 0) {
    if (CCollisionActorMP1* actor = CollisionManager().CollisionActor(
            mgr, mCameraBlockerIndex, CPatternedCollisionManagerMP1::kAllSets)) {
      if (CPhysicsObject* object = actor->PhysicsObject(mgr)) {
        CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
        material.AddFilters(NCollisionMaterial::kCF_Unknown4000);
        object->State().SetCollisionMaterial(material);
      }
    }
  }
}

CProjectileInfoMP1* CPuddleSporeMP1::ProjectileInfo() { return &mProjectileInfo; }

bool CPuddleSporeMP1::HitShell(const CVector3f& point) const {
  if (mCollisionState == 1) {
    const CUnitVector3f direction(point - GetBoundingBox().GetCenterPoint());
    const CVector3f up = GetTransform().GetColumn(1);
    const float distance = CVector3f::Dot(up, direction);
    if (distance > -0.5f && distance < 0.5f) {
      return false;
    }
  }
  return true;
}

EWeaponCollisionResponseTypes CPuddleSporeMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                        const CVector3f& point,
                                                                        const CVector3f& p3,
                                                                        const CWeaponModeMP1& p4,
                                                                        int p5) const {
  return HitShell(point) ? kWCR_Unknown99 : kWCR_Unknown35;
}

void CPuddleSporeMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  if (IsAlive()) {
    if (const CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(actor)) {
      if (projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
        SetWasHit(!HitShell(projectile->GetTranslation()));
      }
    }
  }
}

CDamageInfoMP1 CPuddleSporeMP1::GetContactDamage() const {
  CDamageInfoMP1 damage = CPatternedMP1::GetContactDamage();
  if (!mDealsContactDamage) {
    damage.SetDamage(0.f);
  }
  return damage;
}

CVector3f CPuddleSporeMP1::GetContactKnockBackDir(const CStateManager& mgr,
                                                  const CPlayerMP1& player, bool p3) const {
  return NStateManagerLogicDefaults::default_knockback_dir();
}

void CPuddleSporeMP1::KnockBack(const CVector3f& direction, CStateManager& mgr,
                                const CDamageInfoMP1& info, float magnitude, bool direct,
                                bool inDeferred) {
  if (mCollisionState != 1) {
    CPatternedMP1::KnockBack(direction, mgr, info, magnitude, direct, inDeferred);
  }
}

void CPuddleSporeMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                      EUserEventType type, float dt) {
  switch (type) {
  case kUE_Projectile: {
    mGlowTime = 0.f;
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (ProjectileInfo()->Token().TryToCache() &&
        logic.CanCreateProjectile(GetUniqueId(), kWT_AI, kEyeCount)) {
      const CTransform4f xf = GetLctrTransform(node);
      const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
          true, mgr, ProjectileInfo()->Token(), kWT_AI,
          CTransform4f::Translate(xf.GetTranslation()), kMT_Character,
          ProjectileInfo()->GetDamage(), GetUniqueId(), GetAreaId(), kInvalidUniqueId, 0, false,
          CVector3f(1.f, 1.f, 1.f), rstl::optional_object< TLockedToken< CGenDescription > >(),
          rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
          CObjectId::Invalid(), false, 1.f);
      if (CEnergyProjectileMP1* projectile =
              TCastToPtr< CEnergyProjectileMP1 >(logic.ObjectById(id))) {
        CProjectileWeaponMP1& weapon = projectile->Projectile();
        weapon.SetVelocity(xf.Rotate(weapon.GetVelocity()));
      }
    }
    break;
  }
  default:
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  }
}

void CPuddleSporeMP1::CollidedWith(const TUniqueId& uid, const CCollisionInfoListMP1& list,
                                   CStateManager& mgr) {
  if (mCollisionState != 2) {
    const float remTime = mCurDamageRemTime;
    CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(GameLogicMP1(mgr).ObjectById(uid));
    if (player != nullptr && remTime > 0.f && IsPlayerAbove(mgr)) {
      mDealsContactDamage = false;
      mCurDamageRemTime = 0.f;
      CPatternedMP1::CollidedWith(uid, list, mgr);
      mDealsContactDamage = true;
      mCurDamageRemTime = remTime;
    } else {
      CPatternedMP1::CollidedWith(uid, list, mgr);
    }
  }
}

bool CPuddleSporeMP1::IsPlayerAbove(const CStateManager& mgr) const {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CAABox selfBox = GetBoundingBox();
  const CAABox playerBox = player->GetBoundingBox();
  return selfBox.GetMaxPoint().GetY() <
             (playerBox.GetMinPoint().GetY() + playerBox.GetMaxPoint().GetY()) * 0.5f &&
         selfBox.GetMaxPoint().GetX() >= playerBox.GetMinPoint().GetX() &&
         selfBox.GetMaxPoint().GetZ() >= playerBox.GetMinPoint().GetZ() &&
         playerBox.GetMaxPoint().GetX() >= selfBox.GetMinPoint().GetX() &&
         playerBox.GetMaxPoint().GetZ() >= selfBox.GetMinPoint().GetZ();
}

void CPuddleSporeMP1::KnockPlayer(CStateManager& mgr, float magnitude) {
  if (IsPlayerAbove(mgr)) {
    CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    const CAABox selfBox = GetBoundingBox();
    const CAABox playerBox = player.GetBoundingBox();
    if (playerBox.GetMinPoint().GetY() - selfBox.GetMaxPoint().GetY() < 0.2f) {
      const float mass = player.GetMass(mgr);
      const CVector3f& velocity = player.GetVelocityWR(mgr);
      if (velocity.GetY() < 0.f) {
        player.ApplyImpulseWR(mgr, mass * -velocity.GetY() * CVector3f(0.f, 1.f, 0.f),
                              CAxisAngle::ZeroRotation());
      }
      const CVector3f direction = GetTransform().Rotate(CVector3f(-1.f, 0.3f, 0.f));
      const float scale =
          player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed ? 1.5f : 1.f;
      player.ApplyImpulseWR(mgr, mass * magnitude * scale * direction, CAxisAngle::ZeroRotation());
      player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    }
  }
}

CAABox CPuddleSporeMP1::CalculateBoundingBox() const {
  const float offset = mHeightOffset;
  const CVector3f min(mBodyOrigin.GetX() - mHalfExtent, offset + mBodyOrigin.GetY() - 1.f,
                      mBodyOrigin.GetZ() - mHalfExtent);
  const CVector3f max(mHalfExtent + mBodyOrigin.GetX(),
                      mHeight * mHeightScale + offset + mBodyOrigin.GetY(),
                      mHalfExtent + mBodyOrigin.GetZ());
  return CAABox(CVector3f::Lerp(min, GetBaseBoundingBox().GetMinPoint(), 0.95f),
                CVector3f::Lerp(max, GetBaseBoundingBox().GetMaxPoint(), 0.95f));
}

void CPuddleSporeMP1::UpdateBoundingState(const CAABox& box, CStateManager& mgr, float dt) {
  SetBoundingBox(mgr, box);
  const rstl::ncrc_ptr< CCollidableObject > object = rstl::make_ncrc_ptr< CCollidableAABox >(
      GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      box);
  SetCollisionObject(mgr, object);
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  CAABox playerBox(CVector3f::skZeroVector, CVector3f::skZeroVector);
  const CAABox selfBox = GetBoundingBox();
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    const float radius = player.GetMorphBall()->GetBallRadius();
    const CVector3f center = player.GetTranslation() + CVector3f(-0.f, radius, 0.f);
    const CVector3f extent = radius * CVector3f::skOneVector;
    playerBox = CAABox(center - extent, center + extent);
  } else {
    playerBox = player.GetBoundingBox();
  }
  if (selfBox.DoBoundsOverlap(playerBox)) {
    const float bias = (selfBox.GetMaxPoint().GetY() - playerBox.GetMinPoint().GetY()) + 0.001f;
    if (bias > 0.f && selfBox.GetMaxPoint().GetY() < playerBox.GetMaxPoint().GetY()) {
      CPhysicsStateMP1 state = player.GetPhysicsState(mgr);
      player.MoveToWR(mgr, player.GetTranslation() + bias * CVector3f::skUpVector, dt);
      NCollisionMP1::UnsafeMove(mgr, player, dt, nullptr);
      state.SetTranslation(player.GetTranslation());
      player.SetPhysicsState(mgr, state);
    }
  }
}

bool CPuddleSporeMP1::InAttackPosition(CStateManager& mgr, float p2) {
  return mStateTime >= mGlowDuration;
}

bool CPuddleSporeMP1::ShouldAttack(CStateManager& mgr, float p2) {
  return mStateTime >= mAttackDelay;
}

bool CPuddleSporeMP1::ShouldTurn(CStateManager& mgr, float p2) {
  if (IsPlayerAbove(mgr) &&
      GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    return true;
  }
  return mStateTime >= mTurnDelay;
}

bool CPuddleSporeMP1::AnimOver(CStateManager& mgr, float p2) { return mAnimProgress == 2; }

void CPuddleSporeMP1::InActive(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Update:
    return;
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mGlowTime = 0.f;
    mHeightOffset = -1.f;
    break;
  }
}

void CPuddleSporeMP1::Active(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    mStateTime = 0.f;
    mGlowTime = 0.f;
    mHeightOffset = 0.f;
    mUpdateStateTime = true;
    mUpdateGlowTime = true;
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    mUpdateStateTime = false;
    mUpdateGlowTime = false;
    break;
  }
}

void CPuddleSporeMP1::Run(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mCollisionState = 1;
    mAnimProgress = 0;
    mStateTime = 0.f;
    mUpdateStateTime = false;
    mHeightOffset = 0.f;
    mHeightScale = 1.5f;
    break;
  case kStateMsg_Update:
    switch (mAnimProgress) {
    case 2:
      break;
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_LoopReaction) {
        mAnimProgress = 1;
        mUpdateStateTime = true;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopReactionCmdMP1(pas::kRT_Zero));
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_LoopReaction) {
        mAnimProgress = 2;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    mCollisionState = 0;
    mHeightScale = 1.f;
    mUpdateStateTime = false;
    break;
  }
}

void CPuddleSporeMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateTime = 0.f;
    mGlowTime = 0.f;
    SetWasHit(false);
    mHeightOffset = -2.5f;
    mCollisionState = 2;
    CollisionManager().SetCollisionSetMaterial(mgr, mCollisionSet, kMT_ProjectilePassthrough,
                                               CPatternedCollisionManagerMP1::kMA_Add);
    CollisionManager().SetCollisionSetMaterial(mgr, mCollisionSet, kMT_Solid,
                                               CPatternedCollisionManagerMP1::kMA_Remove);
    mAnimProgress = 0;
    mUpdateStateTime = false;
    break;
  case kStateMsg_Update:
    switch (mAnimProgress) {
    case 2:
      break;
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_LieOnGround) {
        mAnimProgress = 1;
        mUpdateStateTime = true;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCKnockDownCmdMP1(CVector3f(-1.f, 0.f, 0.f), pas::kS_One));
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_LieOnGround) {
        mAnimProgress = 2;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mUpdateStateTime = false;
    CollisionManager().SetCollisionSetMaterial(mgr, mCollisionSet, kMT_ProjectilePassthrough,
                                               CPatternedCollisionManagerMP1::kMA_Remove);
    CollisionManager().SetCollisionSetMaterial(mgr, mCollisionSet, kMT_Solid,
                                               CPatternedCollisionManagerMP1::kMA_Add);
    break;
  }
}

void CPuddleSporeMP1::GetUp(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
    KnockPlayer(mgr, mKnockPlayerImpulse);
    mGlowTime = 0.f;
    mHeightOffset = -1.f;
    mAnimProgress = 0;
    break;
  case kStateMsg_Update:
    KnockPlayer(mgr, mKnockPlayerImpulse * 0.25f);
    switch (mAnimProgress) {
    case 0:
      BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Getup) {
        mAnimProgress = 1;
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Getup) {
        mAnimProgress = 1;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mCollisionState = 0;
    break;
  }
}

void CPuddleSporeMP1::Attack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mHeightOffset = 0.f;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 1);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}
