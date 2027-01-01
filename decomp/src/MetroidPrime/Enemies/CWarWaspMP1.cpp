#include "MetroidPrime/Enemies/CWarWaspMP1.hpp"
#include "Reprimed.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionPrimitiveMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/Enemies/EListenNoiseType.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "libm.h"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

static inline CVector2f Flat(const CVector3f& v) { return CVector2f(v.GetX(), v.GetZ()); }

static const float skSeekMagTable[] = {0.4f, 0.6f, 1.f};
static const float skMinAngle = 0.17453292f;

static const char* const kStingLctrName = "LCTR_WARTAIL";

static CStringHashedCase skTotemName(rstl::string_l("war_wasp_totem"));
static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));
static const CIncludeExcludeCollisionFilterMP1
    skSightFilter(CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid),
                                                         CMaterialListMP1(kMT_Player)));

static inline rstl::ncrc_ptr< CCollidableObject > MakeCollisionSphere(const CActorMP1& actor,
                                                                      const CVector3f& center) {
  return rstl::make_ncrc_ptr< CCollidableSphere >(
      actor.GetOwnerGOC()->GetUniqueId(),
      NGamePhysicsUtilsMP1::TranslateMP1Material(actor.GetMaterialList()), CSphere(center, 1.f),
      CCollidableSphere::kTB_Unknown0);
}

static inline void PassSolids(CPhysicsActorMP1& actor, CStateManager& mgr) {
  CMaterialFilterMP1 filter = actor.GetMaterialFilter();
  filter.IncludeList().Remove(kMT_Solid);
  filter.ExcludeList().Add(kMT_Solid);
  actor.SetMaterialFilter(mgr, filter);
}

CWarWaspMP1::CWarWaspMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                         const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                         CPatternedMP1::EFlavorType flavor, CPatternedMP1::EColliderType collider,
                         const CDamageInfoMP1& dInfo, const CActorParametersMP1& actParms,
                         CObjectId projectileWeapon, const CDamageInfoMP1& projectileDamage,
                         CObjectId projectileVisorParticle, CObjectId projectileVisorSfx)
: CPatternedMP1(kPA_WarWasp, flavor, info, xf, mData, pInfo, kMT_Flyer, collider,
                CBodyStateInfoMP1::kBT_Flyer, actParms, CKnockBackMgrMP1::kCS_Small)
, mStateProg(-1)
, mPfSearch(nullptr, 3, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mAiMgr(kInvalidUniqueId)
, mTargetPos(CVector3f::skZeroVector)
, mContactDamage(dInfo)
, mInitialRot(CQuaternion::sNoRotation)
, mCircleBurstPos(CVector3f::skZeroVector)
, mCircleBurstDir(CVector3f(0.f, 0.f, 0.f))
, mCircleBurstRight(CVector3f(0.f, 0.f, 0.f))
, mProjectileInfo(projectileWeapon, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), projectileDamage)
, mInitialSpeed(mSpeed)
, mAttackRemTime(0.f)
, mDodgeDir(pas::kSD_Invalid)
, mCircleAttackTeam(-1)
, mInitialCircleAttackTeam(-1)
, mInitialCircleAttackTeamUnit(-1)
, mCircleTelegraphSeekHeight(0.f)
, mCircleBurstOffTotemAngle(1.5707964f)
, mProjectileVisorSfx(projectileVisorSfx)
, mJumpBackRepeat(true)
, mCanApplyDamage(false)
, mInitiallyInactive(info.GetOwner()->EntityGOC()->IsGenerated())
, mTeamMatesMelee(false)
, mInProjectileAttack(false)
, mPathObstructed(false)
, mIsRetreating(false)
, mHeardNoise(false) {
  if (flavor == kFT_Two) {
    mProjectileInfo.Token().Lock();
  }
  SetCoefficientOfRestitutionModifier(0.1f);
  if (projectileVisorParticle != CObjectId::Invalid()) {
    mProjectileVisorParticle = NParticleUtilsMP1::build_gen_description(
        projectileVisorParticle, GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
  }
  mNoPatternShagging = true;
  KnockBackCtrl().SetAnimReactionRange(CKnockBackMgrMP1::kAR_KnockBack,
                                       CKnockBackMgrMP1::kAR_KnockBack);
  if (CChar* chr = GetAnimationData()->GetChar()) {
    if (chr->GetInfo()->GetSubCharIdxByName(skTotemName) == chr->GetSubCharacterIdx()) {
      chr->Pose()->SetX27(false);
    }
  }
  mPfSearch.SetAllowOffMeshPathEndpointsForFliers(pInfo.AllowsOffMeshPathEndpoints());
}

CWarWaspMP1::~CWarWaspMP1() {}

void* CWarWaspMP1::TypesMatch(int type) const {
  if (type == kTI_CWarWaspMP1) {
    return const_cast< CWarWaspMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CWarWaspMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Deleted:
  case kSM_Deactivate:
    SwarmRemove(mgr);
    break;
  case kSM_Registered:
    SetCollisionObject(mgr, MakeCollisionSphere(*this, CVector3f(-0.f, 1.8f, 0.f)));
    break;
  case kSM_InitializedInArea: {
    if (mAiMgr == kInvalidUniqueId) {
      mAiMgr = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
    }

    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mPfSearch.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    if (!mCircleBurstPos.IsNonZero()) {
      SetUpCircleBurstPoint(mgr);
    }
    UpdateTouchBounds(mgr);
  } break;
  default:
    break;
  }
}

void CWarWaspMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  CPatternedMP1::Death(mgr, direction, state);
  mVerticalMovement = false;
  AddMaterial(kMT_GroundCollider, mgr);
  SwarmRemove(mgr);
}

void CWarWaspMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  if (mAttackRemTime > 0.f) {
    const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
    float multiplier = 1.f;
    if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
      const CVector3f distance = GetTranslation() - player->GetTranslation();
      const CVector3f playerForward = player->GetTransform().GetColumn(2);
      multiplier = 1.f - (CVector2f::GetAngleDiff(Flat(playerForward), Flat(distance)) /
                          CMath::skPi * 0.666f);
    }

    mAttackRemTime -= dt * multiplier;
  }

  ApplyDamage(mgr);
  CPatternedMP1::Think(dt, mgr);
}

CProjectileInfoMP1* CWarWaspMP1::ProjectileInfo() { return &mProjectileInfo; }

rstl::optional_object< CAABox > CWarWaspMP1::GetTouchBounds() const {
  return GetCollisionPrimitive()->GetTransformedAABox(GetTransform());
}

void CWarWaspMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                  EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile: {
    const CTransform4f xf = GetLctrTransform(node);
    CVector3f aimPos = GetAttackTargetPos(mgr, -0.07f);
    if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
      const CVector3f delta = aimPos - xf.GetTranslation();
      if (delta.IsNormalizable()) {
        TEntityList nearList;
        TUniqueId bestId = kInvalidUniqueId;
        const CVector3f dir = delta.AsNormalized();
        const float length = delta.Magnitude();
        CRayCastResultMP1 res = GameLogicMP1(mgr).RayWorldIntersection(
            bestId, xf.GetTranslation(), dir, length, skSolidFilter, nearList);
        if (res.IsValid()) {
          aimPos = res.GetPoint();
        }
      }
    }
    CVector3f intercept = ProjectileInfo()->PredictInterceptPos(
        mgr, xf.GetTranslation(), aimPos, *GameLogicMP1(mgr).GetPlayer(), true, dt);
    CTransform4f projectileXf =
        CTransform4f::LookAt(xf.GetTranslation(), intercept, CVector3f::skUpVector, 1.9073486e-06f);
    LaunchProjectile(projectileXf, mgr, 4, CWeaponMP1::kPA_None, false, mProjectileVisorParticle,
                     mProjectileVisorSfx, true, CVector3f(1.f, 1.f, 1.f), false);
    handled = true;
    break;
  }
  case kUE_DeGenerate:
    SendScriptMsgs(kSS_DeactivateState, mgr, kSM_None);
    GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
    handled = true;
    break;
  case kUE_GenerateEnd:
    AddMaterial(kMT_Character, kMT_Solid, mgr);
    handled = true;
    break;
  case kUE_DamageOn:
    mCanApplyDamage = true;
    break;
  case kUE_DamageOff:
    mCanApplyDamage = false;
    break;
  case kUE_BeginAction:
  default:
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

bool CWarWaspMP1::Listen(const CVector3f& pos, EListenNoiseType type) {
  switch (type) {
  case kLNT_PlayerFire:
  case kLNT_BombExplode:
  case kLNT_ProjectileExplode: {
    const CVector3f diff = GetTranslation() - pos;
    if (diff.MagSquared() < mDetectionRange * mDetectionRange) {
      mHeardNoise = true;
      return true;
    }
  } break;
  default:
    break;
  }

  return false;
}

CVector3f CWarWaspMP1::UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                          const CVector3f& aimPos) {
  if (!mCircleBurstPos.IsNonZero()) {
    const CVector3f ret = GetIdealTeamPosition(mgr, aimPos);
    return ret;
  }
  return GetTranslation();
}

bool CWarWaspMP1::PathShagged(CStateManager& mgr, float arg) {
  if (GetSearchPath()) {
    return GetSearchPath()->IsShagged();
  }
  return false;
}

bool CWarWaspMP1::HearShot(CStateManager& mgr, float arg) {
  if (mHeardNoise || mHitByPlayerProjectile) {
    return true;
  }

  if (const CScriptTeamAiMgrMP1* teamMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
    return teamMgr->GetTeamAiRoles().size() != 0;
  }

  return false;
}

bool CWarWaspMP1::InAttackPosition(CStateManager& mgr, float arg) {
  CVector3f pos = GetTranslation();
  CVector3f aimPos = GetAttackTargetPos(mgr, -1.25f);
  CVector3f delta = aimPos - pos;
  float distanceSq = delta.MagSquared();
  float minRange = mMinAttackRange - 5.f;
  bool ret = distanceSq > minRange * minRange &&
             distanceSq < (5.f + mMaxAttackRange) * (5.f + mMaxAttackRange) &&
             !ShouldTurn(mgr, 45.f);
  if (ret) {
    const CVector3f& currentPos = GetTranslation();
    ret = currentPos.GetY() > GameLogicMP1(mgr).GetPlayer()->GetTranslation().GetY() &&
          currentPos.GetY() < 2.5f + aimPos.GetY();
    if (ret && delta.IsNormalizable()) {
      float length = delta.Magnitude();
      CVector3f dir = (1.f / length) * delta;
      ret = !GameLogicMP1(mgr).RayStaticIntersection(pos, dir, length, skSightFilter).IsValid();
    }
  }
  return ret;
}

bool CWarWaspMP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (mAttackRemTime <= 0.f) {
    if (const CTeamAiRoleMP1* role =
            CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId())) {
      if (role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Melee &&
          !GameLogicMP1(mgr).GetPlayer()->IsInsideFluid()) {
        if (CScriptTeamAiMgrMP1* teamMgr =
                TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mAiMgr))) {
          if (!teamMgr->HasMeleeAttackers()) {
            return !IsPatternObstructed(mgr, GetTranslation(), GetAttackTargetPos(mgr, -1.25f));
          }
        }
      }
    } else if (mFlavor != kFT_Two && !GameLogicMP1(mgr).GetPlayer()->IsInsideFluid()) {
      return !IsPatternObstructed(mgr, GetTranslation(), GetAttackTargetPos(mgr, -1.25f));
    }
  }
  return false;
}

bool CWarWaspMP1::ShouldFire(CStateManager& mgr, float arg) {
  if (mAttackRemTime <= 0.f) {
    if (const CTeamAiRoleMP1* role =
            CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId())) {
      if (role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Projectile) {
        CVector3f aimPos = GetAttackTargetPos(mgr, -1.25f);
        CVector3f delta = aimPos - GetTranslation();
        CVector3f forward = GetTransform().GetColumn(2);
        if (delta.IsNormalizable() && CVector3f::Dot(forward, delta.AsNormalized()) >= 0.906f) {
          if (CScriptTeamAiMgrMP1* teamMgr =
                  TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mAiMgr))) {
            return !teamMgr->HasProjectileAttackers();
          }
        }
      }
    } else if (mFlavor == kFT_Two) {
      CVector3f aimPos = GetAttackTargetPos(mgr, -1.25f);
      CVector3f delta = aimPos - GetTranslation();
      CVector3f forward = GetTransform().GetColumn(2);
      if (delta.IsNormalizable()) {
        return CVector3f::Dot(forward, delta.AsNormalized()) >= 0.906f;
      }
    }
  }
  return false;
}

bool CWarWaspMP1::ShouldSpecialAttack(CStateManager& mgr, float arg) {
  if (mCircleAttackTeam == 0 && !GameLogicMP1(mgr).GetPlayer()->IsInsideFluid()) {
    if (const CScriptTeamAiMgrMP1* teamMgr =
            TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
      if (AreCircleBurstWaspsInAttackPosition(mgr, mCircleAttackTeam)) {
        TUniqueId leaderId = GetRingCaptain(mgr, mCircleAttackTeam);
        if (leaderId == GetUniqueId()) {
          if (mAttackRemTime <= 0.f) {
            const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
            const CVector2f delta(playerPos.GetX() - mCircleBurstPos.GetX(),
                                  playerPos.GetZ() - mCircleBurstPos.GetZ());
            if (delta.MagSquared() < 90.25f) {
              CVector3f fromCenter = GetTranslation() - mCircleBurstPos;
              fromCenter.SetY(0.f);
              const CVector3f dir(CMath::FastCosR(mCircleBurstOffTotemAngle), 0.f,
                                  CMath::FastSinR(mCircleBurstOffTotemAngle));
              const CTransform4f xf =
                  CTransform4f::LookAt(mCircleBurstPos, mCircleBurstPos + mCircleBurstDir,
                                       CVector3f::skUpVector, 1.9073486e-06f);
              const CVector3f threshold = xf.Rotate(dir);
              if (CVector3f::GetAngleDiff(threshold, fromCenter) <
                  CRelAngle::FromDegrees(10.f).AsRadians()) {
                return CScriptTeamAiMgrMP1::StartAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mAiMgr,
                                                        GetUniqueId());
              }
            }
          }
        } else {
          if (const CWarWaspMP1* leader = TCastToPtr< CWarWaspMP1 >(
                  const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(leaderId)))) {
            if (leader->mTeamMatesMelee) {
              return CScriptTeamAiMgrMP1::StartAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mAiMgr,
                                                      GetUniqueId());
            }
          }
        }
      }
    }
  }
  return false;
}

bool CWarWaspMP1::ShouldTurn(CStateManager& mgr, float arg) {
  CVector2f delta = Flat((GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()));
  CVector2f forward = Flat(GetTransform().GetColumn(2));
  return CVector2f::GetAngleDiff(forward, delta) > CRelAngle::FromDegrees(arg).AsRadians();
}

bool CWarWaspMP1::ShouldDodge(CStateManager& mgr, float arg) {
  CVector3f pos = GetTranslation();
  CAABox bounds(pos - CVector3f(7.5f, 7.5f, 7.5f), pos + CVector3f(7.5f, 7.5f, 7.5f));
  TEntityList nearList;
  const CMaterialFilterMP1 filter =
      CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Projectile));
  GameLogicMP1(mgr).BuildNearList(nearList, bounds, filter, nullptr);
  if (nearList.size() > 0) {
    CVector3f forward = GetTransform().GetColumn(2);
    for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
      if (const CGameProjectileMP1* proj =
              TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(*it))) {
        if (proj->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
          CVector3f delta = proj->GetTranslation() - GetTranslation();
          if (CVector3f::GetAngleDiff(forward, delta) < CMath::skPi / 4.f) {
            CVector3f right = (-GetTransform().GetColumn(0));
            mDodgeDir = CVector3f::Dot(right, delta) > 0.f ? pas::kSD_Right : pas::kSD_Left;
            return true;
          }
        }
      }
    }
  }
  return false;
}

bool CWarWaspMP1::Leash(CStateManager& mgr, float arg) {
  const CVector3f leashDelta = mLatestLeashPosition - GetTranslation();
  if (leashDelta.MagSquared() > mLeashRadius * mLeashRadius) {
    const CVector3f playerDelta =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    return playerDelta.MagSquared() > mPlayerLeashRadius * mPlayerLeashRadius &&
           mCurPlayerLeashTime > mPlayerLeashTime;
  }
  return false;
}

bool CWarWaspMP1::InPosition(CStateManager& mgr, float arg) {
  if (GetSearchPath()) {
    return GetSearchPath()->IsOver();
  }
  CVector3f delta = mTargetPos - GetTranslation();
  return delta.MagSquared() < 1.f;
}

bool CWarWaspMP1::AnimOver(CStateManager& mgr, float arg) { return mStateProg == 3; }

void CWarWaspMP1::Generate(CStateManager& mgr, EStateMsg msg, float dt) {
  CBodyControllerMP1* const bc = BodyCtrl();
  switch (msg) {
  case kStateMsg_Activate:
    bc->Activate(mgr);
    if (mInitiallyInactive) {
      RemoveMaterial(kMT_Character, kMT_Solid, mgr);
      PassSolids(*this, mgr);
      mInitialRot = CQuaternion::FromMatrix(GetTransform());
      CQuaternion rot = mInitialRot;
      rot = CQuaternion::Multiply(
          rot, CQuaternion::YawRotation(CRelAngle::FromRadians(
                   (CMath::skPi / 4.f) * Area()->Random().Float() - CMath::skPi / 8.f)));
      SetTransform((rot.BuildNormalized()).BuildTransform4f(GetTranslation()));
      mStateProg = 0;
    } else {
      mStateProg = 3;
    }
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (bc->GetCurrentStateId() == pas::kAS_KnockBack) {
        mStateProg = 3;
      } else if (bc->GetCurrentStateId() == pas::kAS_Generate) {
        mStateProg = 2;
      } else {
        const int anim = mAnim;
        CBCGenerateCmdMP1 cmd(pas::kGType_Zero, anim);
        bc->CommandMgr().DeliverCmd(cmd);
      }
      break;
    case 2:
      if (bc->GetCurrentStateId() != pas::kAS_Generate) {
        mStateProg = 3;
      } else {
        CVector3f move = CVector3f::skZeroVector;
        for (TMP1ObjectIterator< TListeningAiMP1List > it(
                 GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
             const IMP1EntityBaseGOC* object = it.Next();) {
          if (const CPatternedMP1* other =
                  TCastToConstPtr< CPatternedMP1 >(*object->GetEntityMP1())) {
            if (other != this && other->GetAreaId() == GetAreaId()) {
              move +=
                  (5.f * dt) * mSteeringBehaviors.Separation(*this, other->GetTranslation(), 5.f);
            }
          }
        }
        if (move.IsNonZero()) {
          CVector3f impulse = GetMoveToORImpulseWR(mgr, move, dt);
          ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
        }
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    if (mInitiallyInactive) {
      AddMaterial(kMT_Character, kMT_Solid, mgr);
      CMaterialFilterMP1 filter = GetMaterialFilter();
      filter.IncludeList().Add(kMT_Solid);
      filter.ExcludeList().Remove(kMT_Solid);
      SetMaterialFilter(mgr, filter);
      if (mSolidCollision) {
        mPendingDeath = true;
      }
    }
    break;
  }
}

void CWarWaspMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mTeamMatesMelee = true;
    mCanApplyDamage = false;
    if (mAiMgr != kInvalidUniqueId) {
      bool added = CScriptTeamAiMgrMP1::StartAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mAiMgr,
                                                    GetUniqueId());
      int state = 3;
      if (added) {
        state = 0;
      }
      mStateProg = state;
    } else {
      mStateProg = 0;
    }
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mStateProg = 2;
      } else {
        CVector3f aimPos = GetAttackTargetPos(mgr, -1.25f);
        CVector3f delta = aimPos - GetTranslation();
        if (delta.IsNormalizable()) {
          aimPos += 7.5f * delta.AsNormalized();
        }
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_One, aimPos));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mStateProg = 3;
      } else {
        BodyCtrl()->CommandMgr().DeliverTargetVector(
            GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mAiMgr, GetUniqueId(),
                                   false);
    mAttackRemTime = ComputeNextAttackTime(mgr);
    mTeamMatesMelee = false;
    break;
  }
}

void CWarWaspMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mInProjectileAttack = true;
    if (mAiMgr != kInvalidUniqueId) {
      bool added = CScriptTeamAiMgrMP1::StartAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr,
                                                    mAiMgr, GetUniqueId());
      int state = 3;
      if (added) {
        state = 0;
      }
      mStateProg = state;
    } else {
      mStateProg = 0;
    }
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mStateProg = 2;
      } else {
        SetDestPos(GetAttackTargetPos(mgr, -0.07f));
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCProjectileAttackCmdMP1(pas::kS_One, mDestPos, false));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        BodyCtrl()->CommandMgr().DeliverTargetVector(mDestPos - GetTranslation());
        mStateProg = 3;
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mAiMgr, GetUniqueId(),
                                   false);
    mAttackRemTime = ComputeNextAttackTime(mgr);
    mInProjectileAttack = false;
    break;
  }
}

void CWarWaspMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    SetUpPathFindBehavior(mgr);
    break;
  case kStateMsg_Update: {
    if (GameLogicMP1(mgr).GetPlayer()->GetOrbitState() != CPlayerMP1::kOS_NoOrbit &&
        GameLogicMP1(mgr).GetPlayer()->GetOrbitTargetId() == GetUniqueId()) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    } else {
      BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    }
    if (GetSearchPath() && !PathShagged(mgr, 0.f) && !GetSearchPath()->IsOver()) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      ApplyNormalSteering(mgr);
    }
    ApplySeparationBehavior(mgr, 9.f);
    CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    float range = 2.f * mMaxAttackRange;
    if (delta.MagSquared() > range * range) {
      BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
      BodyCtrl()->CommandMgr().SetSteeringSpeedRange(1.f, 1.f);
    } else {
      BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    }
    break;
  }
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    break;
  }
}

void CWarWaspMP1::Shuffle(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    mStateProg = 2;
    break;
  case kStateMsg_Update: {
    int numRoles = 0;
    if (const CScriptTeamAiMgrMP1* teamMgr =
            TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
      numRoles = teamMgr->GetNumAssignedRoles();
    }
    if (numRoles != 0u && mAttackRemTime > 0.f) {
      CVector3f shuffleDest = GetFlockPos(mgr);
      if ((shuffleDest.GetY() - GetTranslation().GetY()) *
              (shuffleDest.GetY() - GetTranslation().GetY()) >
          1.f) {
        CVector3f dest(GetTranslation().GetX(), shuffleDest.GetY(), GetTranslation().GetZ());
        CVector3f move = mSteeringBehaviors.Arrival(*this, dest, 1.f);
        if (move.MagSquared() > 0.01f) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
        }
      } else {
        CVector3f move = shuffleDest - GetTranslation();
        if (move.MagSquared() > 64.f) {
          pas::EStepDirection stepDir = FindBestStepDirection(move);
          if (stepDir != pas::kSD_Forward) {
            BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(stepDir, pas::kStep_Normal));
          } else {
            {
              const CVector3f steering = mSteeringBehaviors.Seek(*this, shuffleDest);
              BodyCtrl()->CommandMgr().DeliverCmd(
                  CBCLocomotionCmdMP1(steering, CVector3f::skZeroVector, 1.f));
            }
            ApplySeparationBehavior(mgr, 15.f);
          }
        } else {
          mStateProg = 3;
        }
      }
      const CVector3f toPlayer = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      BodyCtrl()->CommandMgr().DeliverTargetVector(toPlayer);
    } else {
      mStateProg = 3;
    }
    break;
  }
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    break;
  }
}

void CWarWaspMP1::JumpBack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    mJumpBackRepeat = true;
    SwarmRemove(mgr);
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_Normal));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        int state = 3;
        if (mJumpBackRepeat) {
          state = 0;
        }
        mStateProg = state;
        mJumpBackRepeat = false;
      } else {
        const CVector3f& playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
        BodyCtrl()->CommandMgr().DeliverTargetVector(playerPos - GetTranslation());
      }
      break;
    default:
      break;
    }
    break;
  default:
    break;
  }
}

void CWarWaspMP1::Retreat(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    SwarmRemove(mgr);
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal5);
    break;
  case kStateMsg_Update: {
    const CVector2f flee =
        mSteeringBehaviors.Flee2D(*this, Flat(GameLogicMP1(mgr).GetPlayer()->GetTranslation()));
    // The side is mirrored here, unlike in the GameCube game.
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
        CVector3f(-flee.GetX(), 0.f, flee.GetY()), CVector3f::skZeroVector, 1.f));
    break;
  }
  case kStateMsg_Deactivate:
    mHitByPlayerProjectile = false;
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    break;
  }
}

void CWarWaspMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
    if (maxSpeed > 0.f) {
      BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
      float speed =
          0.9f * GetBodyCtrl()->GetBodyStateInfo().GetLocomotionSpeed(pas::kLA_Walk) / maxSpeed;
      BodyCtrl()->CommandMgr().SetSteeringSpeedRange(speed, speed);
    }
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mHeardNoise = false;
    break;
  }
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    break;
  default:
    break;
  }
  CPatternedMP1::Patrol(mgr, msg, dt);
}

void CWarWaspMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float dt) {
  CBodyControllerMP1& bc = *BodyCtrl();
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 1;
    mIsRetreating = true;
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    SwarmRemove(mgr);
    mAiMgr = kInvalidUniqueId;
    mTargetPos = mLatestLeashPosition;
    SetDestPos(mTargetPos);
    if (GetSearchPath()) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 1:
      if (SteerToDeactivatePos(mgr, msg, dt)) {
        RemoveMaterial(kMT_Solid, mgr);
        PassSolids(*this, mgr);
        mStateProg = 0;
      }
      break;
    case 0:
      if (bc.GetCurrentStateId() == pas::kAS_Generate) {
        RemoveMaterial(kMT_Character, kMT_Target, kMT_Orbit, mgr);
        GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                       CPlayerMP1::kOB_ActivateOrbitSource, mgr);
        mStateProg = 2;
      } else {
        bc.CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::kGType_One, -1));
      }
      break;
    case 2:
      if (bc.GetCurrentStateId() != pas::kAS_Generate) {
        mStateProg = 3;
      }
      break;
    default:
      break;
    }
    break;
  default:
    break;
  }
}

void CWarWaspMP1::Dodge(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (mDodgeDir != pas::kSD_Invalid) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(mDodgeDir, pas::kStep_Dodge));
      mStateProg = 2;
    }
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
      mStateProg = 3;
    } else {
      const CVector3f toPlayer = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      BodyCtrl()->CommandMgr().DeliverTargetVector(toPlayer);
    }
    break;
  case kStateMsg_Deactivate:
    mDodgeDir = pas::kSD_Invalid;
    break;
  }
}

void CWarWaspMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    SwarmRemove(mgr);
    CPatternedMP1::Patrol(mgr, msg, dt);
    CPatternedMP1::UpdateDest(mgr);
    mTargetPos = mDestPos;
    if (GetSearchPath()) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;
  case kStateMsg_Update:
    if (GetSearchPath() && !PathShagged(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      CPatternedMP1::Patrol(mgr, msg, dt);
    }
    ApplySeparationBehavior(mgr, 9.f);
    break;
  default:
    break;
  }
}

void CWarWaspMP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    SwarmAdd(mgr);
    InitializeCircleBurstRing(mgr);
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Locomotion &&
        GetMaterialList().HasMaterial(kMT_Orbit)) {
      RemoveMaterial(kMT_Orbit, mgr);
      GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                     CPlayerMP1::kOB_ActivateOrbitSource, mgr);
    }
    if (mCircleBurstPos.IsNonZero()) {
      UpdateCircleBurstRing(mgr);
      CVector3f delta = GetTranslation() - mCircleBurstPos;
      delta.SetY(0.f);
      CVector3f move = GetTransform().GetColumn(2);
      if (delta.IsNormalizable()) {
        CVector3f dir = delta.AsNormalized();
        move = CVector3f::Cross(dir, CVector3f::skUpVector);
        CVector3f radial = mMinAttackRange * dir;
        CVector3f seekOrigin = mCircleBurstPos + radial;
        if (mCircleAttackTeam > 0) {
          move = -1.f * move;
        }
        float seekHeight = mCircleTelegraphSeekHeight + GetRingHeightOffset(mCircleAttackTeam);
        float seekMag = ComputeCircleBurstFlightSpeed(mgr);
        CVector3f seekDest = seekOrigin + 5.f * move;
        move = seekMag *
               mSteeringBehaviors.Seek(*this, seekDest + seekHeight * CVector3f(0.f, 1.f, 0.f));
      }
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
      UpdateBurstRunSpeed(mgr);
    }
    break;
  case kStateMsg_Deactivate:
    AddMaterial(kMT_Orbit, mgr);
    break;
  }
}

void CWarWaspMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mTeamMatesMelee = true;
    mCanApplyDamage = true;
    mStateProg = 0;
    mSpeed = mInitialSpeed;
    {
      CMaterialFilterMP1 filter = GetMaterialFilter();
      filter.ExcludeList().Add(CMaterialListMP1(kMT_Floor, kMT_Wall));
      SetMaterialFilter(mgr, filter);
    }
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_Eight));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mStateProg = 3;
      } else {
        CVector3f delta = mCircleBurstPos - GetTranslation();
        CVector3f forward = GetTransform().GetColumn(2);
        if (CVector3f::Dot(forward, delta) > 0.f) {
          BodyCtrl()->CommandMgr().DeliverTargetVector(delta);
        }
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mAiMgr, GetUniqueId(),
                                   false);
    mTeamMatesMelee = false;
    mCircleAttackTeam = -1;
    mCircleBurstOffTotemAngle = ComputeNextCircleBurstAttackAngle(mgr);
    break;
  }
}

void CWarWaspMP1::SetBurstRingIndex(int unit, CStateManager& mgr) {
  if (mCircleBurstPos.IsNonZero()) {
    if (mInitialCircleAttackTeam == -1) {
      mInitialCircleAttackTeamUnit = GetNumWaspsInRing(mgr, unit);
      mInitialCircleAttackTeam = unit;
    }
    mCircleAttackTeam = unit;
    mAttackRemTime = ComputeNextAttackTime(mgr);
    mCircleBurstOffTotemAngle = ComputeNextCircleBurstAttackAngle(mgr);
  }
}

void CWarWaspMP1::SwarmAdd(CStateManager& mgr) {
  if (mAiMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* teamMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mAiMgr))) {
      CTeamAiRoleMP1::ETeamAiRole role =
          mFlavor == kFT_Two ? CTeamAiRoleMP1::kTAR_Projectile : CTeamAiRoleMP1::kTAR_Melee;
      if (!teamMgr->IsPartOfTeam(GetUniqueId())) {
        teamMgr->JoinTeam(*this, role, CTeamAiRoleMP1::kTAR_Invalid, CTeamAiRoleMP1::kTAR_Invalid);
      }
    }
  }
}

void CWarWaspMP1::SwarmRemove(CStateManager& mgr) {
  if (mAiMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* teamMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mAiMgr))) {
      if (teamMgr->IsPartOfTeam(GetUniqueId())) {
        teamMgr->QuitTeam(GetUniqueId());
      }
    }
  }
}

void CWarWaspMP1::ApplySeparationBehavior(CStateManager& mgr, float sep) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
       const IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPatternedMP1* other = TCastToConstPtr< CPatternedMP1 >(*object->GetEntityMP1())) {
      if (other != this && other->GetAreaId() == GetAreaId()) {
        float useSep = sep;
        if (const CTeamAiRoleMP1* role =
                CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, other->GetUniqueId())) {
          if (role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Melee ||
              role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Projectile) {
            useSep *= 2.f;
          }
        }
        CVector3f separation =
            mSteeringBehaviors.Separation(*this, other->GetTranslation(), useSep);
        if (separation.IsNonZero()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(separation, CVector3f::skZeroVector, 1.f));
        }
      }
    }
  }
}

void CWarWaspMP1::ApplyNormalSteering(CStateManager& mgr) {
  CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId());
  CVector3f teamPos = role ? role->GetTeamPosition() : GetAttackTargetPos(mgr, -1.25f);
  const CVector3f& teamDelta = teamPos - GetTranslation();
  const CVector3f toTeamPos(teamDelta.GetX(), 0.f, teamDelta.GetZ());
  float zDelta = teamPos.GetY() - GetTranslation().GetY();
  if (toTeamPos.MagSquared() > 1.f || __builtin_fabsf(zDelta) > 2.5f) {
    pas::EStepDirection stepDir = FindBestStepDirection(toTeamPos);
    if (stepDir != pas::kSD_Forward) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(stepDir, pas::kStep_Normal));
    } else {
      {
        const CVector3f steering = mSteeringBehaviors.Arrival(*this, teamPos, 3.f);
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(steering, CVector3f::skZeroVector, 1.f));
      }
      CVector3f target(GetTranslation().GetX(), teamPos.GetY(), GetTranslation().GetZ());
      CVector3f move = mSteeringBehaviors.Arrival(*this, target, 2.5f);
      if (move.MagSquared() > 0.01f) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 3.f));
      }
    }
  } else {
    switch (Area()->Random().RangeI(0, 2)) {
    case 0:
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Left, pas::kStep_Normal));
      break;
    case 1:
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Right, pas::kStep_Normal));
      break;
    case 2:
      if (ShouldTurn(mgr, 30.f) && delta.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
      }
      break;
    default:
      break;
    }
  }
  BodyCtrl()->CommandMgr().DeliverTargetVector(delta);
}

bool CWarWaspMP1::SteerToDeactivatePos(CStateManager& mgr, EStateMsg msg, float dt) {
  CVector3f delta = mLatestLeashPosition - GetTranslation();
  float distanceSq = delta.MagSquared();
  float radius = static_cast< const CCollidableSphere* >(GetCollisionPrimitive().get())
                     ->GetSphere()
                     .GetRadius();
  if (distanceSq > 1.f + radius) {
    if (PathToHiveIsClear(mgr)) {
      CVector3f arrival = mSteeringBehaviors.Arrival(*this, mLatestLeashPosition, 15.f);
      float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
      float minMoveFactor;
      if (maxSpeed > 0.f) {
        minMoveFactor =
            (0.5f * GetBodyCtrl()->GetBodyStateInfo().GetLocomotionSpeed(pas::kLA_Walk)) / maxSpeed;
      } else {
        minMoveFactor = 1.f;
      }
      float moveFactor = CMath::Clamp(minMoveFactor, arrival.Magnitude(), 1.f);
      CVector3f move = arrival.IsNormalizable() ? moveFactor * arrival.AsNormalized()
                                                : moveFactor * GetTransform().GetColumn(2);
      BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
      BodyCtrl()->CommandMgr().SetSteeringSpeedRange(moveFactor, moveFactor);
      if (distanceSq > 64.f + radius) {
        if (GetSearchPath() && !PathShagged(mgr, 0.f) && !GetSearchPath()->IsOver()) {
          CPatternedMP1::PathFind(mgr, msg, dt);
        } else {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
        }
      } else {
        RemoveMaterial(kMT_Solid, mgr);
        PassSolids(*this, mgr);
        CVector3f target(GetTranslation().GetX(), mLatestLeashPosition.GetY(),
                         GetTranslation().GetZ());
        CVector3f verticalMove = mSteeringBehaviors.Arrival(*this, target, 2.5f);
        if (verticalMove.MagSquared() > 0.01f) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(verticalMove, CVector3f::skZeroVector, 3.f));
        }
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
      }
    }
    return false;
  } else if (distanceSq > 0.01f) {
    RemoveMaterial(kMT_Solid, mgr);
    PassSolids(*this, mgr);
    CQuaternion targetRot = CQuaternion::Multiply(
        mInitialRot, CQuaternion::YawRotation(CRelAngle::FromRadians(CMath::skPi)));
    CVector3f pos = CVector3f::Lerp(GetTranslation(), mLatestLeashPosition, PORT_PER_TICK(0.1f));
    CQuaternion rot =
        CQuaternion::SlerpLocal(CQuaternion::FromMatrix(GetTransform()), targetRot, PORT_PER_TICK(0.1f));
    SetTranslation(pos);
    SetTransform((rot.BuildNormalized()).BuildTransform4f(GetTranslation()));
    return false;
  }
  return true;
}

void CWarWaspMP1::FollowPattern(CStateManager& mgr, EStateMsg msg, float arg) {
  CPatternedMP1::FollowPattern(mgr, msg, arg);
  if (msg == kStateMsg_Activate) {
    if (const CChar* chr = GetBodyCtrl()->GetAnimData()->GetChar()) {
      if (chr->GetInfo()->GetSubCharIdxByName(skTotemName) == chr->GetSubCharacterIdx()) {
        if (const CScriptWaypointMP1* waypoint = TCastToConstPtr< CScriptWaypointMP1 >(
                GameLogicMP1(mgr).GetObjectById(mDestObj))) {
          mCurPattern = 1;
          mPatternStartPos = waypoint->GetTranslation();
        }
      }
    }
  }
}

bool CWarWaspMP1::PathToHiveIsClear(CStateManager& mgr) {
  CVector3f delta = mLatestLeashPosition - GetTranslation();
  CVector3f forward = GetTransform().GetColumn(2);
  if (CVector3f::Dot(forward, delta) > 0.f) {
    CVector3f pos = GetTranslation();
    CAABox bounds(pos - CVector3f(10.f, 10.f, 10.f), pos + CVector3f(10.f, 10.f, 10.f));
    TEntityList nearList;
    const CMaterialFilterMP1 filter =
        CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
    GameLogicMP1(mgr).BuildNearList(nearList, bounds, filter, nullptr);
    if (nearList.size() > 0) {
      float distanceSq = delta.MagSquared();
      for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
        if (const CWarWaspMP1* other = TCastToPtr< CWarWaspMP1 >(
                const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(*it)))) {
          if (other->GetUniqueId() != GetUniqueId() && other->mIsRetreating &&
              close_enough(other->mLatestLeashPosition, mLatestLeashPosition, 3.f)) {
            CVector3f otherDelta = other->GetTranslation() - GetTranslation();
            if (CVector3f::Dot(forward, otherDelta) > 0.f) {
              CVector3f toHive = other->GetTranslation() - mLatestLeashPosition;
              if (otherDelta.MagSquared() < 3.f && toHive.MagSquared() < distanceSq) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

void CWarWaspMP1::SetUpPathFindBehavior(CStateManager& mgr) {
  mPathObstructed = false;
  if (GetSearchPath()) {
    SwarmAdd(mgr);
    const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId());
    CVector3f pos =
        role ? role->GetTeamPosition() : GetIdealTeamPosition(mgr, GetAttackTargetPos(mgr, -1.25f));
    SetDestPos(pos);
    const CVector3f& destPos = mDestPos;
    CVector3f delta = destPos - GetTranslation();
    if (delta.MagSquared() > 64.f || IsPatternObstructed(mgr, GetTranslation(), destPos)) {
      CVector3f aimPos = GetAttackTargetPos(mgr, -1.25f);
      CVector3f aimDelta = mDestPos - aimPos;
      if (aimDelta.IsNormalizable()) {
        float length = aimDelta.Magnitude();
        CVector3f dir = (1.f / length) * aimDelta;
        CRayCastResultMP1 res =
            GameLogicMP1(mgr).RayStaticIntersection(aimPos, dir, length, skSightFilter);
        if (res.IsValid()) {
          SetDestPos(aimPos + 0.5f * (res.GetTime() * dir));
          mPathObstructed = true;
        }
      }
      CPatternedMP1::PathFind(mgr, kStateMsg_Activate, 0.f);
    }
  }
}

void CWarWaspMP1::UpdateTouchBounds(CStateManager& mgr) {
  CAABox bounds = GetAnimationData()->GetBoundingBox();
  const CVector3f center = bounds.GetCenterPoint();
  const rstl::ncrc_ptr< CCollidableObject > object =
      MakeCollisionSphere(*this, CVector3f(-0.f, center.GetY(), 0.f));
  SetCollisionObject(mgr, object);
  CTransform4f xf(GetTransform().BuildMatrix3f(), CVector3f::skZeroVector);
  SetBoundingBox(mgr, bounds.GetTransformedAABox(xf));
}

void CWarWaspMP1::ApplyDamage(CStateManager& mgr) {
  if (mCanApplyDamage && GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
    const float scale = GetModelData()->GetScale().GetX();
    CVector3f locator = GetLocatorTransform(rstl::string(kStingLctrName)).GetTranslation();
    CVector3f pos = scale * locator;
    pos = GetTransform() * pos;
    if (GameLogicMP1(mgr).GetPlayer()->GetBoundingBox().PointInside(pos)) {
      GameLogicMP1(mgr).ApplyDamage(
          mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
          GetContactDamage(), NStateManagerLogicDefaults::default_damage_filter(),
          NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(),
          true);
      mCanApplyDamage = false;
    }
  }
}

CVector3f CWarWaspMP1::GetAttackTargetPos(const CStateManager& mgr, float zBias) const {
  CVector3f ret = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
    ret += zBias * CVector3f(0.f, 1.f, 0.f);
  }
  return ret;
}

float CWarWaspMP1::ComputeNextAttackTime(CStateManager& mgr) {
  float multiplier = 1.f;
  if (const CScriptTeamAiMgrMP1* teamMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
    uint maxCount = mFlavor == kFT_Two ? teamMgr->GetMaxProjectileAttackerCount()
                                       : teamMgr->GetMaxMeleeAttackerCount();
    uint count = mFlavor == kFT_Two ? teamMgr->GetNumRoles(CTeamAiRoleMP1::kTAR_Projectile)
                                    : teamMgr->GetNumRoles(CTeamAiRoleMP1::kTAR_Melee);
    if (count <= maxCount) {
      multiplier *= 0.5f;
    }
  }
  return multiplier * (mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime);
}

CVector3f CWarWaspMP1::GetFlockPos(const CStateManager& mgr) const {
  CVector3f aimPos = GetAttackTargetPos(mgr, -1.25f);
  CVector3f forward = GameLogicMP1(mgr).GetPlayer()->GetTransform().GetColumn(2);
  forward.SetY(0.f);
  forward = forward.IsNormalizable() ? forward.AsNormalized()
                                     : static_cast< const CVector3f& >(CVector3f::skForwardVector);
  CVector3f dest = aimPos + (7.5f + mMaxAttackRange) * forward;
  dest.SetY(GetFlockHeight(mgr));
  return dest;
}

float CWarWaspMP1::GetFlockHeight(const CStateManager& mgr) const {
  return -0.5f + (GameLogicMP1(mgr).GetPlayer()->GetTranslation().GetY() +
                  GameLogicMP1(mgr).GetPlayer()->GetEyeHeight());
}

CVector3f CWarWaspMP1::GetIdealTeamPosition(const CStateManager& mgr,
                                            const CVector3f& aimPos) const {
  float midRange = 0.5f * (mMinAttackRange + mMaxAttackRange);
  CVector3f ret = aimPos;
  if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
    ret += midRange * GameLogicMP1(mgr).GetPlayer()->GetTransform().GetColumn(2);
  } else {
    CVector3f delta = GetTranslation() - aimPos;
    ret += delta.IsNormalizable() ? midRange * delta.AsNormalized()
                                  : midRange * GetTransform().GetColumn(2);
  }
  ret.SetY(0.5f + GetFlockHeight(mgr));
  return ret;
}

void CWarWaspMP1::SetUpCircleBurstPoint(const CStateManager& mgr) {
  for (auto it = (GetConnectionList().begin()); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_CloseIn, kSM_Follow, true)) {
      if (const CScriptWaypointMP1* waypoint =
              TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(
                  mgr.GetObjectManager().GetUniqueIdForConnection(it->mTarget)))) {
        mCircleBurstPos = waypoint->GetTranslation();
        const CVector3f dir = waypoint->GetTransform().GetColumn(2);
        mCircleBurstDir = CVector3f(dir.GetX(), 0.f, dir.GetZ()).AsNormalizedOrZero();
        const CVector3f right = -waypoint->GetTransform().GetColumn(0);
        mCircleBurstRight = CVector3f(right.GetX(), 0.f, right.GetZ()).AsNormalizedOrZero();
        break;
      }
    }
  }
}

float CWarWaspMP1::ComputeCircleBurstFlightSpeed(const CStateManager& mgr) const {
  float ret = 0.9f;
  ret *=
      ((mCircleAttackTeam >= 0 && mCircleAttackTeam < 3) ? skSeekMagTable[mCircleAttackTeam] : 1.f);
  if (const CScriptTeamAiMgrMP1* teamMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
    if (teamMgr->IsPartOfTeam(GetUniqueId()) && teamMgr->GetMaxMeleeAttackerCount() > 1) {
      if (GetUniqueId() != GetRingCaptain(mgr, mCircleAttackTeam)) {
        float count = GetNumWaspsInRing(mgr, mCircleAttackTeam) - 1;
        float spacing = CRelAngle::FromDegrees(60.f).AsRadians();
        float angle = (spacing * count) / count;
        float targetAngle = CMath::NeonMax(angle, skMinAngle);
        CVector3f forward = GetTransform().GetColumn(2);
        CVector3f fromCenter = GetTranslation() - mCircleBurstPos;
        float minAngle = 6.2831855f;
        const rstl::vector< CTeamAiRoleMP1 >& roles = teamMgr->GetTeamAiRoles();
        for (auto it = (roles.begin()); it != roles.end(); ++it) {
          if (it->GetOwnerId() == GetUniqueId()) {
            continue;
          }
          if (const CWarWaspMP1* other = TCastToPtr< CWarWaspMP1 >(
                  const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(it->GetOwnerId())))) {
            if (other->mCircleAttackTeam == mCircleAttackTeam) {
              CVector3f delta = other->GetTranslation() - GetTranslation();
              if (CVector3f::Dot(forward, delta) > 0.f) {
                CVector3f otherFromCenter = other->GetTranslation() - mCircleBurstPos;
                float angle = CVector3f::GetAngleDiff(fromCenter, otherFromCenter);
                if (angle < minAngle) {
                  minAngle = angle;
                }
              }
            }
          }
        }
        float tolerance = CRelAngle::FromDegrees(10.f).AsRadians();
        if (minAngle < targetAngle - tolerance) {
          ret = 0.8f;
        } else if (minAngle > tolerance + targetAngle) {
          ret = 1.f;
        }
      }
    }
  }
  return ret;
}

bool CWarWaspMP1::AreCircleBurstWaspsInAttackPosition(CStateManager& mgr, int team) const {
  if (const CScriptTeamAiMgrMP1* teamMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
    int teamSize = GetNumWaspsInRing(mgr, team);
    if (teamSize == 1) {
      return true;
    }
    TUniqueId leaderId = GetRingCaptain(mgr, team);
    if (const CWarWaspMP1* leader = TCastToPtr< CWarWaspMP1 >(
            const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(leaderId)))) {
      CVector3f leaderPos = leader->GetTranslation();
      CVector3f leaderForward = leader->GetTransform().GetColumn(2);
      CVector3f fromCenter = leaderPos - mCircleBurstPos;
      float maxAngle = 0.f;
      for (auto it = (teamMgr->GetTeamAiRoles().begin()); it != teamMgr->GetTeamAiRoles().end();
           ++it) {
        if (it->GetOwnerId() == leaderId) {
          continue;
        }
        if (const CWarWaspMP1* other = TCastToPtr< CWarWaspMP1 >(
                const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(it->GetOwnerId())))) {
          if (team == other->mCircleAttackTeam) {
            CVector3f otherPos = other->GetTranslation();
            CVector3f delta = otherPos - leaderPos;
            if (CVector3f::Dot(leaderForward, delta) > 0.f) {
              return false;
            }
            CVector3f otherFromCenter = otherPos - mCircleBurstPos;
            float angle = CVector3f::GetAngleDiff(otherFromCenter, fromCenter);
            if (angle > maxAngle) {
              maxAngle = angle;
            }
          }
        }
      }
      float count = teamSize - 1;
      float spacing = CRelAngle::FromDegrees(60.f).AsRadians();
      return maxAngle < spacing * count + CRelAngle::FromDegrees(20.f).AsRadians();
    }
  }
  return false;
}

void CWarWaspMP1::InitializeCircleBurstRing(CStateManager& mgr) {
  if (mCircleAttackTeam == -1) {
    if (const CScriptTeamAiMgrMP1* teamMgr =
            TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
      if (teamMgr->IsPartOfTeam(GetUniqueId())) {
        const int maxCount = teamMgr->GetMaxMeleeAttackerCount();
        if (maxCount > 0) {
          int unit = 0;
          int count = 0;
          bool rejoinInitial = false;
          const rstl::vector< CTeamAiRoleMP1 >& roles = teamMgr->GetTeamAiRoles();
          for (auto it = (roles.begin()); it != roles.end(); ++it) {
            if (const CWarWaspMP1* other = TCastToPtr< CWarWaspMP1 >(
                    const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(it->GetOwnerId())))) {
              if (mInitialCircleAttackTeam != -1 &&
                  mInitialCircleAttackTeam == other->mInitialCircleAttackTeam &&
                  other->mCircleAttackTeam >= 0) {
                unit = other->mCircleAttackTeam;
                rejoinInitial = true;
                break;
              }
              if (other->mCircleAttackTeam > unit) {
                unit = other->mCircleAttackTeam;
                count = 1;
              } else if (unit == other->mCircleAttackTeam) {
                ++count;
              }
            }
          }
          if (!rejoinInitial && (mInitialCircleAttackTeam != -1 || count >= maxCount)) {
            ++unit;
          }
          SetBurstRingIndex(unit, mgr);
          mCircleTelegraphSeekHeight = -0.5f * Area()->Random().Float();
        }
      }
    }
  }
}

void CWarWaspMP1::UpdateCircleBurstRing(CStateManager& mgr) {
  int team = mCircleAttackTeam;
  if (team > 0) {
    if (const CScriptTeamAiMgrMP1* const teamMgr =
            TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
      if (teamMgr->IsPartOfTeam(GetUniqueId())) {
        if (GetRingCaptain(mgr, team) == GetUniqueId() && GetNumWaspsInRing(mgr, team - 1) == 0) {
          const rstl::vector< CTeamAiRoleMP1 >& roles = teamMgr->GetTeamAiRoles();
          for (auto it = (roles.begin()); it != roles.end(); ++it) {
            if (CWarWaspMP1* other =
                    TCastToPtr< CWarWaspMP1 >(GameLogicMP1(mgr).ObjectById(it->GetOwnerId()))) {
              if (team == other->mCircleAttackTeam) {
                other->SetBurstRingIndex(team - 1, mgr);
              }
            }
          }
        }
      }
    }
  }
}

TUniqueId CWarWaspMP1::GetRingCaptain(const CStateManager& mgr, int team) const {
  if (const CScriptTeamAiMgrMP1* teamMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
    if (teamMgr->IsPartOfTeam(GetUniqueId())) {
      for (auto it = (teamMgr->GetTeamAiRoles().begin()); it != teamMgr->GetTeamAiRoles().end();
           ++it) {
        if (const CWarWaspMP1* other = TCastToPtr< CWarWaspMP1 >(
                const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(it->GetOwnerId())))) {
          if (team == other->mCircleAttackTeam) {
            return it->GetOwnerId();
          }
        }
      }
    }
  }
  return kInvalidUniqueId;
}

bool CWarWaspMP1::IsRingCapacityFull(const CStateManager& mgr, int team) const {
  if (const CScriptTeamAiMgrMP1* teamMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
    if (teamMgr->IsPartOfTeam(GetUniqueId())) {
      return GetNumWaspsInRing(mgr, team) == teamMgr->GetMaxMeleeAttackerCount();
    }
  }
  return false;
}

int CWarWaspMP1::GetNumWaspsInRing(const CStateManager& mgr, int team) const {
  int count = 0;
  if (const CScriptTeamAiMgrMP1* teamMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mAiMgr))) {
    if (teamMgr->IsPartOfTeam(GetUniqueId())) {
      for (auto it = (teamMgr->GetTeamAiRoles().begin()); it != teamMgr->GetTeamAiRoles().end();
           ++it) {
        if (const CWarWaspMP1* other = TCastToPtr< CWarWaspMP1 >(
                const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(it->GetOwnerId())))) {
          if (team == other->mCircleAttackTeam) {
            ++count;
          }
        }
      }
    }
  }
  return count;
}

float CWarWaspMP1::GetRingHeightOffset(int team) const {
  float ret = 0.f;
  if (team > 0) {
    if ((team & 1) == 1) {
      ret = -3.f - 3.f * static_cast< float >(team >> 1);
    } else {
      ret = 3.f * static_cast< float >(team >> 1);
    }
  }
  return ret;
}

float CWarWaspMP1::ComputeNextCircleBurstAttackAngle(CStateManager& mgr) {
  return 6.2831855f * Area()->Random().Float();
}

void CWarWaspMP1::UpdateBurstRunSpeed(const CStateManager& mgr) {
  TUniqueId leaderId = GetRingCaptain(mgr, mCircleAttackTeam);
  if (const CWarWaspMP1* leader = TCastToPtr< CWarWaspMP1 >(
          const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(leaderId)))) {
    if (leaderId == GetUniqueId()) {
      float time = mStateMachineState.GetTime();
      float cycleTime = time - float(int(time * (1.f / 2.8f))) * 2.8f;
      if (cycleTime < 2.f) {
        mSpeed = mInitialSpeed;
      } else {
        float t = (cycleTime - 2.f) / 0.8f;
        mSpeed = ((1.f - t) * 0.7f + 2.f * t) * mInitialSpeed;
      }
    } else {
      mSpeed = leader->mSpeed;
    }
  } else {
    mSpeed = mInitialSpeed;
  }
}

bool CWarWaspMP1::IsListening() const { return true; }

CPathFindSearchAdapterMP1* CWarWaspMP1::GetSearchPath() { return &mPfSearch; }
