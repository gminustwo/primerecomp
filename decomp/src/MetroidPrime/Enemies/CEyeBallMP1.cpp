#include "MetroidPrime/Enemies/CEyeBallMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Components/CPlasmaProjectileMP1GOC.hpp"
#include "MetroidPrime/Enemies/CAiFuncMapMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CStateMachineMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CBeamInfoMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CPlasmaProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"

const char* CEyeBallMP1::skEyeLocator = "Laser_LCTR";

static const float skMaxRadianAngle = 0.7853982f;

CEyeBallMP1::CEyeBallMP1(CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info,
                         const CTransform4f& xf, const CModelDataMP1& mData,
                         const CPatternedInfoMP1& pInfo, float attackDelay, float attackStartTime,
                         CObjectId wpscId, const CDamageInfoMP1& dInfo, CObjectId beamContactFxId,
                         CObjectId beamPulseFxId, CObjectId beamTextureId,
                         CObjectId beamGlowTextureId, CObjectId electricBeamId,
                         const rstl::string& anim0, const rstl::string& anim1,
                         const rstl::string& anim2, const rstl::string& anim3, CObjectId beamSfx,
                         bool attackDisabled, const CActorParametersMP1& actParams)
: CPatternedMP1(kPA_EyeBall, flavor, info, xf, mData, pInfo, kMT_Flyer, kCT_Zero,
                CBodyStateInfoMP1::kBT_Restricted, actParams, CKnockBackMgrMP1::kCS_Medium)
, mAttackDelay(attackDelay)
, mAttackStartTime(attackStartTime)
, mBoneTracking(*GetAnimationData(), rstl::string_l("Eye"), skMaxRadianAngle, 3.1415927f,
                CBoneTrackingMP1::kBTF_NoParent)
, mTargetPosition(0.f, 0.f, 0.f)
, mProjectileInfo(wpscId, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), dInfo)
, mBeamContactFxId(beamContactFxId)
, mBeamPulseFxId(beamPulseFxId)
, mBeamTextureId(beamTextureId)
, mBeamGlowTextureId(beamGlowTextureId)
, mElectricBeamId(electricBeamId)
, mProjectileId(kInvalidUniqueId)
, mCurrentAnim(0)
, mBeamSfxId(beamSfx)
, mCanAttack(false)
, mPlayerInRange(false)
, mAlert(false)
, mAttackDisabled(attackDisabled)
, mFiringBeam(false) {
  mAnims[0] = CStringHashedCase(anim0);
  mAnims[1] = CStringHashedCase(anim1);
  mAnims[2] = CStringHashedCase(anim2);
  mAnims[3] = CStringHashedCase(anim3);
  KnockBackCtrl().EnableKnockBackPhysics(false);
  x491_2_ = false;
}

CEyeBallMP1::~CEyeBallMP1() {}

void* CEyeBallMP1::TypesMatch(int type) const {
  if (type == kTI_CEyeBallMP1) {
    return const_cast< CEyeBallMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CEyeBallMP1::CreateBeam(CStateManager& mgr) {
  if (mProjectileId != kInvalidUniqueId) {
    return;
  }
  const CBeamInfoMP1 beamInfo(1 | 2, mBeamContactFxId, mBeamPulseFxId, mBeamTextureId,
                              mBeamGlowTextureId, 50, 0.05f, 1.f, 2.f, 20.f, 1.f, 1.f, 2.f, 150.f,
                              CColor4f(1.f, 1.f, 1.f, 0.f), CColor4f(0.f, 1.f, 0.5f, 0.f));
  mProjectileId = CPlasmaProjectileMP1GOC::CreatePlasmaProjectileGameObject(
      mgr, mProjectileInfo.Token(), rstl::string_l("EyeBall_Beam"), kWT_AI, beamInfo,
      CTransform4f::skIdentity, kMT_Character, mProjectileInfo.GetDamage(), GetUniqueId(),
      GetOwnerGOC()->EntityGOC()->GetAreaId(),
      CWeaponAssetInfoMP1(CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                          CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                          CObjectId::Invalid(), CObjectId::Invalid()),
      mElectricBeamId, CGuid::skInvalidGuidBase, false, CWeaponMP1::kPA_KeepInCinematic,
      NPlasmaProjectileMP1::kRMB_Yes);
}

void CEyeBallMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Damage:
  case kSM_InvulnDamage:
    if (const CGameProjectileMP1* projectile =
            TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(sender))) {
      if (projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
        if (GetDamageVulnerability()->GetVulnerability(
                projectile->GetCurrentDamageInfo().GetWeaponMode(),
                CDamageVulnerabilityMP1::kRD_No) != kVN_Deflect) {
          SetWasHit(true);
        }
      }
    }
    return;
  case kSM_Alert:
    mAlert = true;
    break;
  case kSM_Registered: {
    RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
    BodyCtrl()->Activate(mgr);
    StateMachineState().SetDelay(0.f);
    SetDrawShadow(false);
    CreateBeam(mgr);
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(kMT_NoStaticCollision);
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));
    break;
  }
  case kSM_Deleted:
    if (mProjectileId != kInvalidUniqueId) {
      GameLogicMP1(mgr).DeleteObjectRequest(mProjectileId);
      if (mBeamSfx.IsValid()) {
        mBeamSfx.Stop();
        mBeamSfx.SetNull();
      }
    }
    mProjectileId = kInvalidUniqueId;
    break;
  default:
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CEyeBallMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                  EUserEventType event, float dt) {
  switch (event) {
  case kUE_DamageOn:
    if (mCanAttack) {
      TurnLaserOn(mgr, GetLctrTransform(node));
      return;
    }
    break;
  case kUE_DamageOff:
    TurnLaserOff(mgr);
    return;
  default:
    break;
  }
  CPatternedMP1::DoUserAnimEvent(mgr, node, event, dt);
}

void CEyeBallMP1::InActive(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CEyeBallMP1::Active(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetWasHit(false);
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    mCanAttack = false;
    break;
  case kStateMsg_Update:
    if (GetStateMachineTime() > GetAttackStartTime()) {
      mCanAttack = true;
    }
    UpdateCycleAnimations(GetStateMachineTime());
    break;
  case kStateMsg_Deactivate:
    StateMachineState().SetDelay(mAttackDelay);
    if (CPlasmaProjectileMP1* projectile =
            static_cast< CPlasmaProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mProjectileId))) {
      projectile->ResetBeam(mgr, true);
    }
    mCanAttack = false;
    mBeamSfx.Stop();
    mBeamSfx.SetNull();
    break;
  }
}

void CEyeBallMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CPatternedMP1::PreRender(mgr, frustum);
  mBoneTracking.PreRender(mgr, *AnimationData(), GetTransform(), GetModelData()->GetScale(),
                          *GetBodyCtrl());
}

void CEyeBallMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  if (!GetActive()) {
    return;
  }

  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const CPlayerMP1* player = gameLogic.GetPlayer();
  static float minAngle = CMath::FastCosR(skMaxRadianAngle);
  const CVector3f direction = (player->GetTranslation() - GetTranslation()).AsNormalized();
  const float angle = CVector3f::Dot(direction, GetTransform().GetColumn(2));

  mPlayerInRange =
      player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed && angle > minAngle;
  if (mPlayerInRange) {
    mBoneTracking.SetActive(true);
    const CVector3f position = player->GetTranslation();
    mTargetPosition = position - player->GetVelocityWR(mgr) * 0.5f;
    mBoneTracking.SetTargetPosition(mTargetPosition);
    mBoneTracking.Update(dt);
    AnimationData()->PreRender(mgr);
    mBoneTracking.PreRender(mgr, *AnimationData(), GetTransform(), GetModelData()->GetScale(),
                            *GetBodyCtrl());
  } else {
    mBoneTracking.SetActive(false);
  }

  const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = gameLogic.AreaGameLogic(GetAreaId());
  if (mFiringBeam && area->GetOcclusionState() != NGameAreaMP1::kOS_Visible) {
    TurnLaserOff(mgr);
  }

  if (GetActive()) {
    CPlasmaProjectileMP1* projectile =
        static_cast< CPlasmaProjectileMP1* >(gameLogic.ObjectById(mProjectileId));
    if (projectile != nullptr && projectile->GetActive()) {
      const CTransform4f xf = GetLctrTransform(rstl::string_l(skEyeLocator));
      projectile->UpdateFx(xf, dt, mgr);
    }
  }

  if (mFiringBeam && mBeamSfx.IsPlaying()) {
    const CPlasmaProjectileMP1* projectile =
        static_cast< CPlasmaProjectileMP1* >(gameLogic.ObjectById(mProjectileId));
    if (projectile != nullptr && projectile->GetActive()) {
      const CTransform4f xf =
          CTransform4f::Translate(projectile->RS14_GetClosestPositionToCamera(mgr));
      const CVector3f delta = xf.GetTranslation() - mBeamSfx.GetTransform().GetTranslation();
      mBeamSfx.SetTransformAndFrameDelta(xf, delta, dt);
    }
  }
}

void CEyeBallMP1::TryFlinch(CStateManager& mgr, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCKnockBackCmdMP1(-GetTransform().GetColumn(0), pas::ESeverity(arg)));
}

void CEyeBallMP1::Render(const CStateManager& mgr) const { return CPatternedMP1::Render(mgr); }

void CEyeBallMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mAnimState = kAS_Ready;
    StateMachineState().SetDelay(mAttackDelay);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_KnockBack, static_cast< FTryCommand >(&CEyeBallMP1::TryFlinch), 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}
void CEyeBallMP1::Cover(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    mCanAttack = false;
    StateMachineState().SetDelay(mAttackDelay);
  } break;
  case kStateMsg_Update: {
  } break;
  case kStateMsg_Deactivate: {

  } break;
  }
}
bool CEyeBallMP1::ShouldFire(CStateManager& mgr, float arg) { return !mAttackDisabled; }

bool CEyeBallMP1::ShouldAttack(CStateManager& mgr, float p2) { return mAlert; }

void CEyeBallMP1::UpdateCycleAnimations(float dt) {
  if (GetAnimationData()->GetIsLoop() && GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Scripted) {
    AnimationData()->DisableLooping();
  }
  if (!close_enough(GetAnimationData()->GetAnimTimeRemaining(false), 0.f)) {
    return;
  }

  mCurrentAnim = (mCurrentAnim + 1) % 4;
  for (int i = 0; mAnims[mCurrentAnim] == CAnimResMPT::skInvalidAnimation && i < 4; ++i) {
    mCurrentAnim = (mCurrentAnim + 1) % 4;
  }
  if (mAnims[mCurrentAnim] == CAnimResMPT::skInvalidAnimation) {
    return;
  }
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCScriptedCmdMP1(mAnims[mCurrentAnim].GetString(), true, false, 0.f));
}

void CEyeBallMP1::Touch(CActorMP1& p1, CStateManager& mgr) {}

void CEyeBallMP1::TurnLaserOn(CStateManager& mgr, const CTransform4f& xf) {
  CPlasmaProjectileMP1* projectile =
      static_cast< CPlasmaProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mProjectileId));
  if (projectile == nullptr || projectile->GetActive()) {
    return;
  }

  projectile->Fire(xf, mgr, false);
  mFiringBeam = true;
  if (mBeamSfx.IsValid()) {
    return;
  }
  const TAreaId area = GetAreaId();
  NMP1AudioUtils::C3DEmitterParmData parms(50.f, 0.1f, 1, 127, 20);
  parms.mTransform = GetAudioEmitterTransform();
  parms.mVelocity = CVector3f(0.f, 0.f, 0.f);
  parms.mSfxId = mBeamSfxId;
  parms.mAreaAssetId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
  parms.mEntityId = GetOwnerGOC()->GetEntityUniqueId();
  mBeamSfx = NMP1AudioUtils::CSfxManager::AddEmitter(parms, true, true, 0x7f, ushort(area.Value()));
}
void CEyeBallMP1::TurnLaserOff(CStateManager& mgr) {
  if (CPlasmaProjectileMP1* projectile =
          static_cast< CPlasmaProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mProjectileId))) {
    projectile->ResetBeam(mgr, true);
  }
  mFiringBeam = false;
  if (mBeamSfx.IsValid()) {
    mBeamSfx.Stop();
    mBeamSfx.SetNull();
  }
}
void CEyeBallMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  const CTransform4f xf = GetTransform();
  CPatternedMP1::Death(mgr, direction, state);
  SetTransform(xf);
}
