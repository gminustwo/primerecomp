#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/CCollisionResponseData.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CDecalManagerMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Components/CIceImpactMP1GOC.hpp"
#include "MetroidPrime/Enemies/EListenNoiseType.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerGunMP1.hpp"

#define MATERIAL_FLAG(x) (1ul << (x))

const CMaterialListMP1 CEnergyProjectileMP1::kCheckMaterial(
    MATERIAL_FLAG(kMT_Stone) | MATERIAL_FLAG(kMT_Metal) | MATERIAL_FLAG(kMT_Grass) |
    MATERIAL_FLAG(kMT_Ice) | MATERIAL_FLAG(kMT_Pillar) | MATERIAL_FLAG(kMT_MetalGrating) |
    MATERIAL_FLAG(kMT_Phazon) | MATERIAL_FLAG(kMT_Dirt) | MATERIAL_FLAG(kMT_Lava) |
    MATERIAL_FLAG(kMT_LavaStone) | MATERIAL_FLAG(kMT_Snow) | MATERIAL_FLAG(kMT_MudSlow) |
    MATERIAL_FLAG(kMT_HalfPipe) | MATERIAL_FLAG(kMT_Mud) | MATERIAL_FLAG(kMT_Glass) |
    MATERIAL_FLAG(kMT_Shield) | MATERIAL_FLAG(kMT_Sand) | MATERIAL_FLAG(kMT_CameraPassthrough) |
    MATERIAL_FLAG(kMT_Wood) | MATERIAL_FLAG(kMT_Organic));

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

void* CEnergyProjectileMP1::TypesMatch(int type) const {
  if (type == kTI_CEnergyProjectileMP1) {
    return const_cast< CEnergyProjectileMP1* >(this);
  }
  return CGameProjectileMP1::TypesMatch(type);
}

CEnergyProjectileMP1::CEnergyProjectileMP1(
    const CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
    CGameArea& area, EWeaponType type, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
    const CDamageInfoMP1& damage, TUniqueId owner, TUniqueId homingTarget, uint attribs,
    bool underwater, const CVector3f& scale,
    const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
    const rstl::optional_object< TLockedToken< CParticleElectric2Description > >& visorElectric,
    CObjectId visorSfx, bool sendCollideMsg, float thermalHeat)
: CGameProjectileMP1(mgr, info, desc, area, rstl::string_l("GameProjectile"), type, xf,
                     excludeMaterial, damage, owner, homingTarget, attribs, underwater, scale,
                     visorParticle, visorElectric, visorSfx, sendCollideMsg, thermalHeat, false)
, mDir(xf.GetColumn(2))
, mMagnitude(mDir.Magnitude())
, mCameraShake(CCameraShakeDataMP1::SoftHorizShake(0.5f, 0.75f))
, mDead(false)
, x520_1_(false)
, x520_2_(false)
, mCameraShakeDirty(false)
, mAge(0.f)
, mRemainingRicochets(8) {
  SetThermalFlags(kTF_Hot);
}

void CEnergyProjectileMP1::StopProjectile(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.RemoveWeaponId(GetOwnerId(), GetType());
  mActive = false;
  MaterialList() = CMaterialListMP1();
  logic.UpdateActorInSortedLists(*this);
  if (mSfx.IsValid()) {
    mSfx.Stop();
    mSfx.SetNull();
  }
}

// How much a charged shot still bends what is behind it.
float CEnergyProjectileMP1::GetSpaceWarpPhase(const CStateManager& mgr) const {
  if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Combat &&
      (HasAttrib(kPA_Charged) || HasAttrib(kPA_ComboShot))) {
    return CMath::NeonMax(1.f - float(GetProjectile().GameTime()), 0.f);
  }
  return 0.f;
}

// The platform that the actor moves along with, if any.
static inline CScriptPlatformMP1* find_platform(CStateManagerGameLogicMP1& logic, TUniqueId id) {
  typedef rstl::intrusive_list<
      TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkPlatformAndDoorMP1 > > TList;
  const TGameObjectSmallLists& lists = logic.GameObjectSmallList(kGOL_PlatformAndDoor);
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& area : lists) {
    const TPlatformAndDoorMP1List* list = static_cast< const TPlatformAndDoorMP1List* >(area.get());
    if (list == nullptr) {
      continue;
    }
    for (IMP1EntityBaseGOC* it = list->GetObjects().first(); it != nullptr;) {
      IMP1EntityBaseGOC* const next = TList::next(*it);
      CScriptPlatformMP1* const platform = TCastToPtr< CScriptPlatformMP1 >(*it->EntityMP1());
      if (platform != nullptr && platform->IsSlave(id)) {
        return platform;
      }
      it = next;
    }
  }
  return nullptr;
}

bool CEnergyProjectileMP1::Explode(const CVector3f& pos, const CVector3f& normal,
                                   EWeaponCollisionResponseTypes type, CStateManager& mgr,
                                   const CDamageVulnerabilityMP1& vulnerability,
                                   TUniqueId hitActor) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f offsetPos = pos + normal * 0.01f;
  bool done = true;
  bool retargetPlayer = false;
  bool ricochet = false;
  CVector3f targetPos = CVector3f::skZeroVector;
  const EVulnerability kind =
      vulnerability.GetVulnerability(GetCurrentDamageInfo().GetWeaponMode(),
                                     CDamageVulnerabilityMP1::kRD_No);
  if (mRemainingRicochets > 0 && kind != kVN_Immune) {
    if (kind == kVN_Deflect) {
      const EDeflectionType deflection =
          vulnerability.GetDeflectionType(GetCurrentDamageInfo().GetWeaponMode());
      ricochet = deflection != kDT_None;
      if ((deflection == kDT_RetargetPlayerCombo ||
           (deflection == kDT_RetargetPlayer && GetType() != kWT_Missile &&
            !HasAttrib(kPA_ComboShot))) &&
          mFilter.GetExcludeList().HasMaterial(kMT_Player)) {
        const float angle = Area()->Random().RangeF(0.f, 2.f * CMath::skPi);
        const float x = CMath::FastCosR(angle);
        const float y = CMath::FastSinR(angle);
        targetPos = logic.GetPlayer()->GetAimPosition(mgr, 0.f) + CVector3f(x, y, 0.f);
        TUniqueId owner = hitActor;
        if (const CCollisionActorMP1* actor =
                TCastToConstPtr< CCollisionActorMP1 >(logic.GetObjectById(hitActor))) {
          owner = actor->GetOwnerId();
        }
        ChangeProjectileOwner(owner, mgr);
        retargetPlayer = true;
      }
    }
    if (!ricochet) {
      ricochet = type == kWCR_Unknown16 || type == kWCR_EnemyShielded ||
                 CCollisionResponseData::ResponseTypeIsEnemyShielded(type);
    }
  }
  SetTranslation(offsetPos);
  EWeaponCollisionResponseTypes soundType = type;
  if (ricochet) {
    done = false;
    SetHomingTargetId(kInvalidUniqueId);
    x520_1_ = false;
    --mRemainingRicochets;
    if (type == kWCR_OtherProjectile) {
      soundType = kWCR_Unknown16;
    } else if (type == kWCR_EnemyNormal) {
      soundType = kWCR_EnemyShielded;
    }
  } else {
    StopProjectile(mgr);
    if (mCameraShakeDirty) {
      mCameraShake.SetAttenuation(50.f, pos);
      logic.GetCameraManager()->AddCameraShaker(mgr, mCameraShake, false, true);
    }
  }
  PlayImpactSound(mgr, pos, soundType);
  logic.InformListeners(pos, kLNT_ProjectileExplode);
  CProjectileWeapon& projectile = Projectile();
  const rstl::optional_object< TLockedToken< CGenDescription > > particle =
      projectile.CollisionOccured(type, !done, retargetPlayer, false, offsetPos, normal, targetPos,
                                  false);
  if (particle.valid()) {
    CTransform4f xf = CTransform4f::LookAt(CVector3f::skZeroVector, normal, CVector3f::skUpVector,
                                           1.9073486e-06f);
    xf.SetTranslation(offsetPos);
    if (GetType() == kWT_Power && mFilter.GetExcludeList().HasMaterial(kMT_Player) && mInWater) {
      mDead = true;
    } else {
      CActorMP1* const hit = TCastToPtr< CActorMP1 >(logic.ObjectById(hitActor));
      if (hit != nullptr && hit->GetDecalClassification() == kDC_Unknown1 &&
          type == kWCR_OtherProjectile) {
        type = kWCR_Metal;
      }
      const rstl::optional_object< TLockedToken< CDecalDescription > > decal =
          projectile.GetDecalForCollision(type);
      if (decal.valid()) {
        const CVector3f velocity =
            GetProjectile().GetTransformNoTranslation().Rotate(GetProjectile().GetVelocity());
        CDecalManagerMP1::AddDecal(
            *decal, xf, velocity,
            HasAttrib(kPA_Ice) ? CDecalManagerMP1::kTH_Cold : CDecalManagerMP1::kTH_Hot, mgr);
      }
      CVector3f scale(1.f, 1.f, 1.f);
      uint flags = 0;
      if (logic.GetPlayer()->GetCameraState() == CPlayerMP1::kCS_FirstPerson) {
        const CVector3f delta =
            xf.GetTranslation() -
            logic.GetCameraManager()->GetCurrentCamera(mgr).GetTransform().GetTranslation();
        const float distance = delta.Magnitude();
        if (distance < 4.f) {
          const float factor = distance * 0.25f * 0.75f + 0.25f;
          scale = CVector3f(factor, factor, factor);
          flags = 2;
        }
      }
      flags |= HasAttrib(kPA_Ice) ? 0xc : 8;
      if (projectile.GetWeaponDescription()->Get_xe1_17()) {
        flags |= 0x10;
      }
      const TUniqueId explosion = CExplosionMP1GOC::CreateExplosionGameObject(
          mgr, *particle, *GetOwnerGOC()->EntityGOC()->GetArea(),
          rstl::string_l("Projectile collision response"), xf, flags, scale, skWhite);
      if (hit != nullptr) {
        CScriptPlatformMP1* platform = TCastToPtr< CScriptPlatformMP1 >(hit);
        if (platform == nullptr && hit->GetMaterialList().HasMaterial(kMT_PlatformSlave)) {
          platform = find_platform(logic, hitActor);
        }
        if (platform != nullptr) {
          platform->AddSlave(explosion, mgr);
        }
      }
    }
    if (HasAttrib(EProjectileAttrib(kPA_ComboShot | kPA_Ice))) {
      const TLockedToken< CGenDescription > spread =
          NParticleUtilsMP1::build_gen_description_by_name("IceSpread1");
      const TLockedToken< CGenDescription > wall =
          NParticleUtilsMP1::build_gen_description_by_name("IceSpreadWall");
      const TLockedToken< CGenDescription > ceiling =
          NParticleUtilsMP1::build_gen_description_by_name("IceSpreadCeiling");
      CIceImpactMP1GOC::CreateIceImpactGameObject(
          mgr, spread, wall, ceiling, rstl::string_l("Ice spread explosion"), xf,
          ((GetThermalFlags() & 2) == 0 ? 1 : 0) | 2, CVector3f(1.f, 1.f, 1.f),
          CColor4f(1.f, 1.f, 1.f, 1.f));
    }
  }
  return done;
}

void CEnergyProjectileMP1::ChangeProjectileOwner(TUniqueId owner, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (TCastToConstPtr< CActorMP1 >(logic.GetObjectById(owner)) != nullptr) {
    mOrigDamageInfo.MultiplyDamageAndRadius(
        gpTweakPlayerGun->GetRichochetDamage(mOrigDamageInfo.GetWeaponMode().GetType()));
    logic.RemoveWeaponId(GetOwnerId(), GetType());
    SetOwnerId(owner);
    logic.AddWeaponId(owner, GetType());
    CMaterialListMP1 exclude = mFilter.GetExcludeList();
    exclude.Add(kMT_Character);
    exclude.Remove(kMT_Player);
    SetFilter(CMaterialFilterMP1::MakeIncludeExclude(mFilter.GetIncludeList(), exclude));
  }
}

void CEnergyProjectileMP1::PlayImpactSound(const CStateManager& mgr, const CVector3f& pos,
                                           EWeaponCollisionResponseTypes type) {
  const CProjectileWeapon& projectile = GetProjectile();
  const rstl::optional_object< TLockedToken< CAudioSoundEffect > > sfx =
      projectile.GetSoundIdForCollision(type);
  if (sfx.valid()) {
    const float range = projectile.GetAudibleRangeFromCollisionResponse();
    const float falloff = projectile.GetAudibleFallOffFromCollisionResponse();
    NAudioManager::SSoundParameters parms;
    parms.mRoutingMode = NAudioManager::kRM_Unknown4;
    parms.mAreaAssetId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
    parms.mTransform = CTransform4f::Translate(pos);
    const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(GetAreaId());
    if (area.get() != nullptr) {
      parms.mAreaAssetId = area->GetAssetId();
    }
    CAudioHandle handle = (*sfx)->Play(parms);
    if (handle.IsValid()) {
      handle.SetTransformAndVelocity(parms.mTransform, CVector3f::skZeroVector);
      handle.Set3DMinMaxDistance(0.f, range);
      handle.SetObstructOnce(true);
      if (falloff > 0.f) {
        handle.SetFadeOutTime(falloff, 0.f);
      }
    }
    // Surely meant for the new sound, but this is the projectile's own.
    mSfx.SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_UnderWater.GetId(),
                              mWaterUpdate ? 1.f : 0.f);
  }
}

void CEnergyProjectileMP1::Touch(CActorMP1& other, CStateManager& mgr) {}

void CEnergyProjectileMP1::AddToRenderer(const CFrustumPlanes& planes,
                                         const CStateManager& mgr) const {
  const CAABoxOptional bounds = GetProjectile().GetBounds();
  if (bounds.valid() && planes.HasPlanes() && !planes.BoxInFrustumPlanes(*bounds)) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayerState()->GetActiveVisor(mgr) != CPlayerStateMP1::kPV_XRay &&
      (!HasAttrib(kPA_Ice) || logic.GetThermalFlag() != 0)) {
    logic.AddProjectile(*this);
  }
  EnsureRendered(mgr);
}

void CEnergyProjectileMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerStateMP1::EPlayerVisorMP1 visor = logic.GetPlayerState()->GetActiveVisor(mgr);
  const float phase = GetSpaceWarpPhase(mgr);
  if (phase > 0.f) {
    logic.DrawSpaceWarp(mgr, GetTranslation(), phase * 0.75f, false);
  }
  if (visor == CPlayerStateMP1::kPV_XRay) {
    GetProjectile().RenderParticlesImmediate(mgr);
    CGameProjectileMP1::Render(mgr);
  } else if (HasAttrib(kPA_Ice) && logic.GetThermalFlag() == 0) {
    NParticleUtilsMP1::set_particle_use_subtractive_blend(true);
    GetProjectile().RenderParticlesImmediate(mgr);
    CGameProjectileMP1::Render(mgr);
    NParticleUtilsMP1::set_particle_use_subtractive_blend(false);
  } else {
    CGameProjectileMP1::Render(mgr);
  }
}

void CEnergyProjectileMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CWeaponMP1::Think(dt, mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (GetAreaId() != logic.GetCurrentAreaId() && HasAttrib(kPA_ArmCannon)) {
    logic.SetEntityAreaId(*this, logic.GetCurrentAreaId());
  }
  UpdateProjectileMovement(dt, mgr);
  TUniqueId id = kInvalidUniqueId;
  const CRayCastResultMP1 result = DoCollisionCheck(id, mgr);
  if (result.IsValid()) {
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(id))) {
      ResolveCollisionWithActor(result, *actor, mgr);
    } else {
      ResolveCollisionWithWorld(result, mgr);
    }
  }
  CProjectileWeapon& projectile = Projectile();
  projectile.UpdateParticleFX();
  if (mActive && x520_2_) {
    Explode(GetTranslation(), CVector3f::skUpVector, kWCR_Default, mgr,
            CDamageVulnerabilityMP1::sNormalVulnerability, kInvalidUniqueId);
  }
  if (mSfx.IsValid()) {
    CTransform4f xf = projectile.GetTransformNoTranslation();
    xf.SetTranslation(projectile.GetTranslation());
    mSfx.SetTransformAndVelocity(xf, projectile.GetVelocity());
    mSfx.SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_UnderWater.GetId(),
                              mWaterUpdate ? 1.f : 0.f);
    mSfx.SetPitchBend(0.f);
  }
  mAge += dt;
  if (mAge > 45.f || (GetSpaceWarpPhase(mgr) <= 0.f && (projectile.IsSystemDeletable() || mDead))) {
    logic.DeleteObjectRequest(GetUniqueId());
  }
}

void CEnergyProjectileMP1::ResolveCollisionWithWorld(const CRayCastResultMP1& result,
                                                     CStateManager& mgr) {
  const EWeaponCollisionResponseTypes type = CCollisionResponseData::GetWorldCollisionResponseType(
      CMaterialListMP1::BitPosition(uint(kCheckMaterial.GetValue()) &
                                    uint(result.GetMaterial().GetValue())));
  if (!HasAttrib(EProjectileAttrib(kPA_Wave | kPA_ComboShot))) {
    if (Explode(result.GetPoint(), result.GetPlane().GetNormal(), type, mgr,
                CDamageVulnerabilityMP1::sNormalVulnerability, kInvalidUniqueId)) {
      GameLogicMP1(mgr).ApplyDamageToWorld(mgr, GetOwnerId(), *this, result.GetPoint(),
                                           GetCurrentDamageInfo(), GetFilter());
    }
    SetLastObjectId(kInvalidUniqueId);
  }
}

void CEnergyProjectileMP1::ResolveCollisionWithActor(const CRayCastResultMP1& result,
                                                     CActorMP1& actor, CStateManager& mgr) {
  SetLastObjectId(actor.GetUniqueId());
  const EWeaponCollisionResponseTypes type = actor.GetCollisionResponseType(
      mgr, result.GetPoint(), GetTransform().GetColumn(2).AsNormalized(),
      GetCurrentDamageInfo().GetWeaponMode(), GetAttribField());
  actor.Touch(*this, mgr);
  if (Explode(result.GetPoint(), result.GetPlane().GetNormal(), type, mgr,
              *actor.GetDamageVulnerability(), actor.GetUniqueId())) {
    CGameProjectileMP1::ResolveCollisionWithActor(result, actor, mgr);
    ApplyDamageToActors(mgr, GetCurrentDamageInfo());
  } else {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    logic.DeliverScriptMsg(&actor, GetUniqueId(), kSM_Touched);
    logic.DeliverScriptMsg(&actor, GetUniqueId(), kSM_Unknown49);
    actor.SendScriptMsgs(kSS_ReflectedDamage, mgr, kSM_None);
  }
  if (CEnergyProjectileMP1* projectile = TCastToPtr< CEnergyProjectileMP1 >(actor)) {
    projectile->SetHitProjectileOwner(GetOwnerId());
    projectile->Explode(GetTranslation(), GetTransform().GetColumn(2), kWCR_OtherProjectile, mgr,
                        *GetDamageVulnerability(), GetUniqueId());
  }
}

void CEnergyProjectileMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                           CStateManager& mgr) {
  switch (msg) {
  case kSM_Deleted:
    if (mActive) {
      GameLogicMP1(mgr).RemoveWeaponId(GetOwnerId(), GetType());
    }
    if (mSfx.IsValid()) {
      mSfx.Stop();
      mSfx.SetNull();
    }
    break;
  case kSM_Registered:
    if (GetProjectile().GetWeaponDescription()->GetPJFX().valid()) {
      NMP1AudioUtils::C3DEmitterParmData parms(0.f, 0.f, 9, 0xff, 20);
      parms.mTransform = GetProjectile().GetTransformNoTranslation();
      parms.mTransform.SetTranslation(GetProjectile().GetTranslation());
      parms.mVelocity = GetProjectile().GetVelocity();
      parms.mSfxId = TToken< CAudioSoundEffect >(*GetProjectile().GetWeaponDescription()->GetPJFX())
                         .GetT()
                         ->GetObjectTag()
                         .GetId();
      parms.mAreaAssetId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
      parms.mEntityId = sender;
      mSfx = NMP1AudioUtils::CSfxManager::AddEmitter(parms, true, true, 0x7f, 0);
    }
    GameLogicMP1(mgr).AddWeaponId(GetOwnerId(), GetType());
    break;
  default:
    break;
  }
  CGameProjectileMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CEnergyProjectileMP1::SetCameraShakeData(const CCameraShakeDataMP1& data) {
  mCameraShake = data;
  mCameraShakeDirty = true;
}

void CEnergyProjectileMP1::ReInitTransform(const CTransform4f& xf) {
  mDir = xf.GetColumn(2);
  mMagnitude = mDir.Magnitude();
  SetTransformDirty();
  mPreviousPos = xf.GetTranslation();
  GetOwnerGOC()->EntityGOC()->SetAreaTransform(xf);
  SetTransform(xf);
  Projectile().SetInitialTranslation(xf.GetTranslation());
  Projectile().SetInitialOrientation(xf.WithTranslation(CVector3f::skZeroVector));
}

void CEnergyProjectileMP1::SetRemainingRicochetCount(int count) { mRemainingRicochets = count; }
