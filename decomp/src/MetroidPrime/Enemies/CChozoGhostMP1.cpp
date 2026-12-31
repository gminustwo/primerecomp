#include "MetroidPrime/Enemies/CChozoGhostMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFar_MP1Typedef.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCoverPointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"

const rstl::string CChozoGhostMP1::skSpeedSwooshName = rstl::string_l("SpeedSwoosh");


#include "libm.h"

static const CIncludeExcludeCollisionFilterMP1
    skFloorFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Floor)));
static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

const float CChozoGhostMP1::skGravityConstant = 60.0f;
const float CChozoGhostMP1::skFluidGravityConstant = -2.0f;

CChozoGhostMP1::CBehaveChance::CBehaveChance(const SLdrFar_MP1Typedef& properties)
: mLurk(properties.mLurk)
, mTaunt(properties.mTaunt)
, mAttack(properties.mAttack)
, mMove(properties.mMove)
, mLurkTime(properties.mLurkTime)
, mChargeAttack(properties.mChargeAttack * 0.01f)
, mNumBolts(properties.mNumBolts) {
  const float average = 1.f / (mLurk + mTaunt + mAttack + mMove);
  mLurk *= average;
  mTaunt *= average;
  mAttack *= average;
  mMove *= average;
}

CChozoGhostMP1::EBehaveType CChozoGhostMP1::CBehaveChance::GetBehave(CEntityMP1& entity,
                                                                     EBehaveType type,
                                                                     CStateManager& mgr) const {
  float lurkChance = mLurk;
  float tauntChance = mTaunt;
  float attackChance = mAttack;
  switch (type) {
  case kBT_Lurk: {
    const float delta = lurkChance / 3.f;
    lurkChance = 0.f;
    tauntChance += delta;
    attackChance += delta;
  } break;
  case kBT_Taunt: {
    const float delta = tauntChance / 3.f;
    tauntChance = 0.f;
    lurkChance += delta;
    attackChance += delta;
  } break;
  case kBT_Attack: {
    const float delta = attackChance / 3.f;
    attackChance = 0.f;
    lurkChance += delta;
    tauntChance += delta;
  } break;
  case kBT_Move: {
    const float delta = mMove / 3.f;
    lurkChance += delta;
    tauntChance += delta;
    attackChance += delta;
  } break;
  default:
    break;
  }

  const float rnd = entity.Area()->Random().Float();
  EBehaveType ret = kBT_Move;
  if (rnd < lurkChance) {
    ret = kBT_Lurk;
  } else if (rnd - lurkChance < tauntChance) {
    ret = kBT_Taunt;
  } else if (rnd - lurkChance - tauntChance < attackChance) {
    ret = kBT_Attack;
  }
  return ret;
}

CChozoGhostMP1::CChozoGhostMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
    const CActorParametersMP1& actParms, const CPatternedInfoMP1& pInfo, float hearingRadius,
    float fadeOutDelay, float attackDelay, float freezeTime, CObjectId wpsc1,
    const CDamageInfoMP1& dInfo1, CObjectId wpsc2, const CDamageInfoMP1& dInfo2,
    const CChozoGhostMP1::CBehaveChance& chance1, const CChozoGhostMP1::CBehaveChance& chance2,
    const CChozoGhostMP1::CBehaveChance& chance3, CObjectId soundImpact, float x8f4,
    CObjectId sfxFadeIn, CObjectId sfxFadeOut, uint behaviorEnabled, float x918,
    CChozoGhostMP1::EStartStyle startStyle, float hurlRecoverTime, CObjectId projectileVisor,
    CObjectId soundProjectileVisor, float x950, float x954, int nearChance, int midChance,
    bool atFloorLevel)
: CPatternedMP1(kPA_ChozoGhost, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_Zero,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Medium)
, mHearingRadius(hearingRadius)
, mFadeOutDelay(fadeOutDelay)
, mAttackDelay(attackDelay)
, mFreezeTime(freezeTime)
, mProjectileInfo1(wpsc1, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), dInfo1)
, mProjectileInfo2(wpsc2, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), dInfo2)
, mBehaveChance1(chance1)
, mBehaveChance2(chance2)
, mBehaveChance3(chance3)
, mSoundImpact(soundImpact)
, x8f4_(x8f4)
, mSfxFadeIn(sfxFadeIn)
, mSfxFadeOut(sfxFadeOut)
, x918_(x918)
, mHurlRecoverTime(hurlRecoverTime)
, mStartStyle(startStyle)
, mSoundProjectileVisor(soundProjectileVisor)
, x950_(x950)
, x954_(x954)
, mNearChance(nearChance)
, mMidChance(midChance)
, mBehaviorEnabled((behaviorEnabled & 1) != 0)
, mFlinch((behaviorEnabled & 2) != 0)
, mAlert(false)
, mOnGround(false)
, x960_4_(false)
, mFadedIn(false)
, mFadedOut(false)
, x960_7_(false)
, x961_0_(true)
, x961_1_(false)
, mShouldSwoosh(false)
, mInRange(false)
, mAggressive(false)
, mSwooshActive(false)
, mStepDistance(0.f)
, mWallHangDistance(0.f)
, x96c_(0.f)
, mCoverPoint(kInvalidUniqueId)
, mFloorLevel(atFloorLevel ? GetTranslation().GetY() : 0.f)
, mAttackType(-1)
, mBehaveType(mBehaviorEnabled ? kBT_Attack : kBT_None)
, mLurkDelay(1.f)
, mLookTracking(*this, 80.f, 80.f, string_hashed_case_l("head_tracking"),
                string_hashed_case_l("head_tracking.X"), string_hashed_case_l("head_tracking.Y"),
                string_hashed_case_l("neck_stabilizer_bind"), 1.f)
, mTeamMgr(kInvalidUniqueId)
, mSpaceWarpTime(0.f)
, mSpaceWarpPosition(CVector3f::skZeroVector)
, x9f4_(1) {
  mProjectileInfo1.Token().Lock();
  mProjectileInfo2.Token().Lock();

  const float scale = GetModelData()->GetScale().GetX();
  const CPASAnimParmData jumpAnimParms(pas::kAS_Jump, CPASAnimParm::FromEnum(3),
                                       CPASAnimParm::FromEnum(0));
  mStepDistance = scale * GetAnimationDistance(jumpAnimParms);
  const CPASAnimParmData slideAnimParms(pas::kAS_Slide, CPASAnimParm::FromEnum(1),
                                        CPASAnimParm::FromReal32(90.f));
  mWallHangDistance = scale * GetAnimationDistance(slideAnimParms);
  const CPASAnimParmData meleeAnimParms(pas::kAS_MeleeAttack, CPASAnimParm::FromEnum(2),
                                        CPASAnimParm::FromEnum(1));
  x96c_ = scale * GetAnimationDistance(meleeAnimParms);

  if (projectileVisor != gkInvalidAssetId) {
    mProjectileVisor = NParticleUtilsMP1::build_gen_description(
        projectileVisor, GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
  }

  KnockBackCtrl().SetEnableBurn(false);
  KnockBackCtrl().SetEnableLaggedBurnDeath(false);
  KnockBackCtrl().SetEnableShock(false);
  KnockBackCtrl().SetEnableFreeze(false);
  SetDrawShadow(false);
  EnableDualRenderMode();
}

CChozoGhostMP1::~CChozoGhostMP1() {}

void* CChozoGhostMP1::TypesMatch(int type) const {
  if (type == kTI_CChozoGhostMP1) {
    return const_cast< CChozoGhostMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CChozoGhostMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    for (int i = 0; i < 5; ++i) {
      if (CSkinnedModelSceneNodeProxyMP1* proxy =
              ModelData()->PickAnimatedModelProxy(static_cast< NModelDataMP1::EWhichModel >(i))) {
        proxy->RenderState().mOverrides |= CModelRenderState::kOM_SortedDepthFirst;
      }
    }
    break;
  case kSM_InitializedInArea:
    if (GetActive()) {
      SquadAdd(mgr);
    }
    break;
  case kSM_Activate:
    SquadAdd(mgr);
    break;
  case kSM_Alert:
    if (!mAlert) {
      mAlert = true;
      SetWasHit(true);
    }
    break;
  case kSM_Action:
    if (mFlinch) {
      mAggressive = true;
    }
    break;
  case kSM_Deactivate:
  case kSM_Deleted:
    SquadRemove(mgr);
    break;
  case kSM_Falling:
  case kSM_Jumped:
    if (!GetVerticalMovement()) {
      SetConstantForceWR(mgr, CVector3f(-0.f, -GetGravityConstant() * GetMass(mgr), 0.f));
    }
    break;
  default:
    break;
  }
}

void CChozoGhostMP1::Touch(CActorMP1& act, CStateManager& mgr) {
  if (IsVisible(mgr)) {
    if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(act)) {
      if (mCurDamageRemTime <= 0.f) {
        GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                      GetContactDamage(),
                                      NStateManagerLogicDefaults::default_damage_filter(),
                                      NStateManagerLogicDefaults::default_knockback_dir(),
                                      rstl::optional_object< CVector3f >(), true);
        mCurDamageRemTime = mDamageWaitTime;
      }
    }
  }
  CPatternedMP1::Touch(act, mgr);
}

bool CChozoGhostMP1::CanBeShot(const CStateManager& mgr, int w1) { return IsVisible(mgr); }

EWeaponCollisionResponseTypes CChozoGhostMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                       const CVector3f& p2,
                                                                       const CVector3f& p3,
                                                                       const CWeaponModeMP1& p4,
                                                                       int p5) const {
  return kWCR_ChozoGhost;
}

const CDamageVulnerabilityMP1* CChozoGhostMP1::GetDamageVulnerability() const {
  if (x961_0_) {
    return &CDamageVulnerabilityMP1::sPassThruVulnerability;
  }

  return CAiMP1::GetDamageVulnerability();
}

uchar CChozoGhostMP1::GetModelAlphau8(const CStateManager& mgr) const {
  if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay &&
      IsAlive()) {
    return 255;
  }
  return static_cast< uchar >(static_cast< int >(mColor.GetAlpha() * 255.f));
}
void CChozoGhostMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  const bool xray =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay;
  mDrawParticles = !xray;
  const CColor4f current = mColor;
  CColor4i color = CColor4i::FromColor4f(current);
  const uchar alpha = GetModelAlphau8(mgr);
  if (!xray && (alpha != 255 || color.GetRed() != 0)) {
    if (color.GetRed() != 0) {
      // Remastered: red much faster than on the GameCube
      const uchar value = static_cast< uchar >(static_cast< int >(
          powf(1.f - static_cast< float >(color.GetRed()) / 255.f, 50.f) * 255.f));
      color = CColor4i(255, value, value, alpha);
    } else {
      color = CColor4i(255, 255, 255, alpha);
    }
    SetModelFlags(CModelFlagsMPT::AlphaBlended(color.AsColor4f())
                      .DepthCompareUpdate(true, true)
                      .SetWriteZBufferBeforeRender(true, false));
  } else {
    SetModelFlags(CModelFlagsMPT::Normal());
  }
  CActorMP1::PreRender(mgr, frustum);
}

void CChozoGhostMP1::Render(const CStateManager& mgr) const {
  if (mSpaceWarpTime > 0.f) {
    GameLogicMP1(mgr).DrawSpaceWarp(mgr, mSpaceWarpPosition,
                                    CMath::FastSinR(mSpaceWarpTime * CMath::skPi / mFadeOutDelay),
                                    false);
  }
  CPatternedMP1::Render(mgr);
}

bool CChozoGhostMP1::IsVisible(const CStateManager& mgr) const { return GetModelAlphau8(mgr) > 31; }

CVector3f CChozoGhostMP1::UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                             const CVector3f& aimPos) {
  return GetTranslation();
}

void CChozoGhostMP1::SquadAdd(CStateManager& mgr) {
  if (mTeamMgr == kInvalidUniqueId) {
    mTeamMgr = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
  }

  if (mTeamMgr == kInvalidUniqueId) {
    return;
  }

  if (CScriptTeamAiMgrMP1* teamMgr =
          TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
    teamMgr->JoinTeam(*this, CTeamAiRoleMP1::kTAR_Projectile, CTeamAiRoleMP1::kTAR_Unknown,
                      CTeamAiRoleMP1::kTAR_Invalid);
  }
}

void CChozoGhostMP1::SquadRemove(CStateManager& mgr) {
  if (mTeamMgr == kInvalidUniqueId) {
    return;
  }

  CScriptTeamAiMgrMP1* teamMgr =
      TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr));
  if (teamMgr && teamMgr->IsPartOfTeam(GetUniqueId())) {
    teamMgr->QuitTeam(GetUniqueId());
    mTeamMgr = kInvalidUniqueId;
  }
}

void CChozoGhostMP1::FloatToLevel(float f1, float dt) {
  CVector3f translation = GetTranslation();
  const float floatAmt = ((f1 - translation.GetY()) * 4.f);
  translation.SetY(translation.GetY() + floatAmt * dt);
  SetTranslation(translation);
}

bool CChozoGhostMP1::IsOnGround() const { return mOnGround; }

void CChozoGhostMP1::FindBestAnchor(CStateManager& mgr) {
  float bestScore = 3.4028235e38f;
  mPlayerInLeashRange = false;
  CScriptCoverPointMP1* target = nullptr;
  const int random = Area()->Random().Next() % 100;
  const int range = random < mNearChance ? 0 : (random < mNearChance + mMidChance ? 1 : 2);
  float nearWeight = 10.f * x954_;
  float midWeight = nearWeight;
  float farWeight = nearWeight;
  switch (range) {
  case 0:
    farWeight *= 10.f;
    midWeight *= 5.f;
    break;
  case 1:
    nearWeight *= 10.f;
    farWeight *= 5.f;
    break;
  case 2:
    nearWeight *= 10.f;
    midWeight *= 5.f;
    break;
  }
  for (TMP1ObjectIterator< TAiWaypointMP1List > it(
           GameLogicMP1(mgr).GameObjectSmallList(kGOL_AiWaypoint));
       IMP1EntityBaseGOC* object = it.Next();) {
    if (CScriptCoverPointMP1* cover = TCastToPtr< CScriptCoverPointMP1 >(*object->EntityMP1())) {
      if (cover->GetActive() && !cover->GetInUse(kInvalidUniqueId) &&
          cover->GetAreaId() == GetAreaId()) {
        const float distance = (cover->GetTranslation() - GetTranslation()).Magnitude();
        if (!(distance < 2.f * mWallHangDistance)) {
          float score = CMath::FastMax(0.f, x950_ - distance);
          CVector3f delta =
              cover->GetTranslation() - GameLogicMP1(mgr).GetPlayer()->GetTranslation();
          const float playerDistance = delta.Magnitude();
          if (!(playerDistance < mMinAttackRange)) {
            if (__builtin_fabsf(delta.GetY()) / playerDistance > 0.2f) {
              score += (20.f * x954_) * (__builtin_fabsf(delta.GetY()) / playerDistance - 0.2f);
            }
            if (playerDistance < x950_) {
              score += nearWeight;
              if (score < bestScore) {
                delta *= 1.f / playerDistance;
                score +=
                    (10.f * x954_) *
                    (1.f - CVector3f::Dot(
                               GameLogicMP1(mgr).GetPlayer()->GetTransform().GetColumn(2), delta));
              }
            } else if (playerDistance < x954_) {
              score += midWeight;
              if (score < bestScore) {
                delta *= 1.f / playerDistance;
                score +=
                    (10.f * x954_) *
                    (1.f - CVector3f::Dot(
                               GameLogicMP1(mgr).GetPlayer()->GetTransform().GetColumn(2), delta));
              }
            } else {
              score += farWeight;
            }
            if (score < bestScore) {
              score += x954_ * Area()->Random().Float();
              if (score < bestScore) {
                bestScore = score;
                target = cover;
                mPlayerInLeashRange = playerDistance > mLeashRadius;
              }
            }
          }
        }
      }
    }
  }
  if (target) {
    mDestObj = target->GetUniqueId();
    SetDestPos(target->GetTranslation());
    ReleaseCoverPoint(mgr, mCoverPoint);
    SetCoverPoint(target, mCoverPoint);
  } else if (GameLogicMP1(mgr).GetPlayer()->GetAreaId() == GetAreaId()) {
    mDestObj = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
    CVector3f destPos =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() -
        x950_ * (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized();
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
        destPos, CVector3f::skDownVector, 8.f, skFloorFilter);
    if (result.IsValid()) {
      destPos = result.GetPoint();
    }
    SetDestPos(destPos);
  } else {
    mDestObj = kInvalidUniqueId;
    mDestPos = GetTranslation();
  }
}

const CChozoGhostMP1::CBehaveChance& CChozoGhostMP1::ChooseBehaveRange(CStateManager& mgr) const {
  const float dist =
      (GetTranslation() - GameLogicMP1(mgr).GetPlayer()->GetTranslation()).Magnitude();
  if (dist < x950_) {
    return mBehaveChance1;
  }
  if (dist < x954_) {
    return mBehaveChance2;
  }

  return mBehaveChance3;
}

void CChozoGhostMP1::SetWarpPosition(const CStateManager& mgr, const CVector3f& dir) {
  const CVector3f center = GetBoundingBox().GetCenterPoint();
  const CRayCastResultMP1 result =
      GameLogicMP1(mgr).RayStaticIntersection(center + dir * 8.f, -dir, 8.f, skSolidFilter);
  if (result.IsValid()) {
    mSpaceWarpPosition = result.GetPoint();
  } else {
    mSpaceWarpPosition = center + dir;
  }
}

void CChozoGhostMP1::InActive(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    if (!GetBodyCtrl()->GetIsActive()) {
      BodyCtrl()->Activate(mgr);
    }

    if (mStartStyle == 3) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
      mColor.SetAlpha(1.f);
    } else {
      BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
      mColor.SetAlpha(0.f);
    }
    RemoveMaterial(kMT_Solid, mgr);
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Add(CMaterialListMP1(kMT_Player, kMT_Character, kMT_NoStaticCollision,
                                              kMT_AIBlock, kMT_Platform));
    SetMaterialFilter(mgr, filter);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    x961_0_ = true;
  } break;
  case kStateMsg_Update:
    break;
  default:
    break;
  }
}
bool CChozoGhostMP1::AIStage(CStateManager& mgr, float arg) {
  return static_cast< int >(arg) == mStartStyle;
}
void CChozoGhostMP1::Growth(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    StateMachineState().SetDelay(mFadeOutDelay);
    BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    mAlphaDelta = 1.f;
    mFadedIn = true;
    if (mFadeOutDelay > 0.f) {
      mSpaceWarpTime = mFadeOutDelay;
      SetWarpPosition(mgr, CVector3f::skUpVector);
    }
  } break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    x961_0_ = false;
    mLookTracking.StartLookTracking(false);
    break;
  }
}

void CChozoGhostMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    StateMachineState().SetDelay(mFadeOutDelay);
    SetAnimationState(kAS_Ready);
    mOnGround = false;
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
        GetTranslation(), CVector3f::skDownVector, 100.f, skFloorFilter);
    if (result.IsValid()) {
      mFloorLevel = result.GetPoint().GetY();
    } else {
      mFloorLevel = GameLogicMP1(mgr).GetPlayer()->GetTranslation().GetY();
    }

    mAlphaDelta = 1.f;
    mFadedIn = true;

    if (mFadeOutDelay > 0.f) {
      mSpaceWarpTime = mFadeOutDelay;
      SetWarpPosition(mgr, CVector3f::skDownVector);
    }
  } break;
  case kStateMsg_Update: {
    TryCommand(mgr, pas::kAS_Jump, &CPatternedMP1::TryJump, 0);
    switch (GetAnimationState()) {
    case kAS_Repeat: {
      BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
      if (mOnGround) {
        break;
      }

      if (GetTranslation().GetY() < mFloorLevel + mStepDistance) {
        CVector3f newPos = GetTranslation();
        newPos.SetY(mFloorLevel + mStepDistance);
        SetTranslation(newPos);
        mOnGround = true;
      }
    } break;
    case kAS_Over: {
      mLookTracking.StartLookTracking(false);
      FloatToLevel(mFloorLevel, arg);
    } break;
    default:
      break;
    }
  } break;
  case kStateMsg_Deactivate: {
    SetAnimationState(kAS_NotReady);
    x961_0_ = false;
    mOnGround = false;
  } break;
  }
}

void CChozoGhostMP1::WallDetach(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    StateMachineState().SetDelay(mFadeOutDelay);
    mAlphaDelta = 1.f;
    mFadedIn = false;

    if (mFadeOutDelay > 0.f) {
      mSpaceWarpTime = mFadeOutDelay;
      SetWarpPosition(mgr, GetTransform().GetColumn(2));
    }

    const CActorMP1* wp = nullptr;
    const TUniqueId wpId = GetConnectedObject(mgr, kSS_Attack, kSM_Follow);
    if (wpId != kInvalidUniqueId) {
      wp = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(wpId));
    }

    if (wp) {
      SetDestPos(wp->GetTranslation());
    } else {
      SetDestPos(GetTranslation() + GetTransform().GetColumn(2) * (2.f * mWallHangDistance));
    }

    SendScriptMsgs(kSS_Attack, mgr, kSM_Follow);
  } break;
  case kStateMsg_Update: {

  } break;
  case kStateMsg_Deactivate: {
    mLookTracking.StartLookTracking(false);
    x961_0_ = false;
    mBehaveType = kBT_Move;
  } break;
  }
}
void CChozoGhostMP1::Run(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    SetWasHit(false);
    KnockBackCtrl().EnableAnimReaction(CKnockBackMgrMP1::kAR_KnockBack, false);
    mInRange = false;
  } break;
  case kStateMsg_Update: {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
        mSteeringBehaviors.Seek(*this, mDestPos), CVector3f::skZeroVector, 1.f));
    if (!mShouldSwoosh) {
      break;
    }

    mFloorLevel = mDestPos.GetY();
    FloatToLevel(mFloorLevel, arg);
    if (!mSwooshActive) {
      AnimationData()->SetEffectState(skSpeedSwooshName, true, mgr);
      mSwooshActive = true;
    }
    x961_0_ = false;
    if (mInRange) {
      break;
    }

    const float movement = GetVelocityWR(mgr).Magnitude() * arg;
    const float range = mWallHangDistance + movement * 2.5f;
    const CVector3f& translation = GetTranslation();
    const CVector3f& delta = translation - mDestPos;
    mInRange = delta.MagSquared() < range * range;
  } break;
  case kStateMsg_Deactivate:
    if (IsAlive()) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
      SetDestPos(GameLogicMP1(mgr).GetPlayer()->GetTranslation());
    } else {
      MassiveDeath(mgr, kPS_Yes);
    }
    if (HasModelData()) {
      AnimationData()->SetEffectState(skSpeedSwooshName, false, mgr);
      mSwooshActive = false;
    }
    KnockBackCtrl().EnableAnimReaction(CKnockBackMgrMP1::kAR_KnockBack, true);
    mInRange = false;
    break;
  }
}

bool CChozoGhostMP1::InRange(CStateManager& mgr, float arg) { return mInRange; }

void CChozoGhostMP1::SelectTarget(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    FindBestAnchor(mgr);
    break;
  }
  }
}

bool CChozoGhostMP1::ShouldAttack(CStateManager& mgr, float arg) {
  return mBehaveType == kBT_Attack;
}

void CChozoGhostMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    CScriptTeamAiMgrMP1::StartAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamMgr,
                                     GetUniqueId());
    SetAnimationState(kAS_Ready);
    switch (x9f4_) {
    case 1:
      mAttackType = 3;
      break;
    case 2:
      mAttackType = 4;
      break;
    case 3:
      mAttackType = 5;
      break;
    }
    if (x961_1_) {
      if (!(x96c_ > 0.f) ||
          !GameLogicMP1(mgr)
               .RayStaticIntersection(GetTranslation() + CVector3f(0.f, 0.5f, 0.f),
                                      CVector3f::skUpVector, x96c_, skSolidFilter)
               .IsValid()) {
        mAttackType = 2;
        KnockBackCtrl().EnableAnimReaction(CKnockBackMgrMP1::kAR_KnockBack, false);
      }
    }
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    SetMomentumWR(mgr, CVector3f::skZeroVector);
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, mAttackType);
    BodyCtrl()->CommandMgr().DeliverTargetVector(GameLogicMP1(mgr).GetPlayer()->GetTranslation() -
                                                 GetTranslation());
    if (mAttackType != 2) {
      FloatToLevel(mFloorLevel, arg);
    }
    break;
  case kStateMsg_Deactivate:
    SetAnimationState(kAS_NotReady);
    mShouldSwoosh = false;
    KnockBackCtrl().EnableAnimReaction(CKnockBackMgrMP1::kAR_KnockBack, true);
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamMgr,
                                   GetUniqueId(), true);
    break;
  }
}

void CChozoGhostMP1::Land(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Update: {
    FloatToLevel(mFloorLevel, arg);
    if (__builtin_fabsf(mFloorLevel - GetTranslation().GetY()) < 0.05f) {
      StateMachineState().SetCodeTrigger();
    }
    break;
  }
  }
}

void CChozoGhostMP1::Shuffle(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    const CBehaveChance& chance = ChooseBehaveRange(mgr);
    const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamMgr, GetUniqueId());
    if (role && (role->GetTeamAiRole() != CTeamAiRoleMP1::kTAR_Projectile ||
                 !CScriptTeamAiMgrMP1::CanStartAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr,
                                                      mTeamMgr, GetUniqueId()))) {
      mBehaveType = kBT_Attack;
    }
    mBehaveType = ChooseBehaveRange(mgr).GetBehave(*this, mBehaveType, mgr);
    switch (mBehaveType) {
    case kBT_Lurk:
      mLurkDelay = chance.GetLurkTime();
      break;
    case kBT_Attack:
      x961_1_ = Area()->Random().Float() < chance.GetChargeAttack();
      x9f4_ = Area()->Random().Next() % chance.GetNumBolts() + 1;
      break;
    default:
      break;
    }
    x960_7_ = false;
    mPlayerInLeashRange = false;
    break;
  }
  }
}

bool CChozoGhostMP1::ShouldTaunt(CStateManager& mgr, float arg) { return mBehaveType == kBT_Taunt; }

void CChozoGhostMP1::Taunt(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetAnimationState(kAS_Ready);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Taunt, &CPatternedMP1::TryTaunt, 0);
    FloatToLevel(mFloorLevel, arg);
    break;
  case kStateMsg_Deactivate:
    SetAnimationState(kAS_NotReady);
    mShouldSwoosh = false;
    break;
  }
}

void CChozoGhostMP1::Hurled(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetVerticalMovement(false);
    mOnGround = false;
    x961_0_ = true;
    break;
  case kStateMsg_Update:
    mAlphaDelta = 2.f;
    if (!mOnGround) {
      if (GetVelocityWR(mgr).GetY() < 0.f) {
        const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
            GetTranslation() + CVector3f::skUpVector, CVector3f::skDownVector, 2.f, skFloorFilter);
        if (result.IsValid() && result.GetTime() < 1.05f) {
          mOnGround = true;
          SetConstantForceWR(mgr, CVector3f::skZeroVector);
          const CVector3f& velocity = GetVelocityWR(mgr);
          SetVelocityWR(mgr, CVector3f(velocity.GetX(), 0.f, velocity.GetZ()));
          mFloorLevel = result.GetPoint().GetY();
          StateMachineState().SetCodeTrigger();
        }
      }
      if (!mOnGround && GetStateMachineTime() > mHurlRecoverTime) {
        BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
        BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
        StateMachineState().SetCodeTrigger();
      }
    }
    break;
  case kStateMsg_Deactivate:
    SetVerticalMovement(true);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    break;
  }
}

void CChozoGhostMP1::Lurk(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    StateMachineState().SetDelay(mLurkDelay);
    break;
  case kStateMsg_Update:
    FloatToLevel(mFloorLevel, arg);
    break;
  }
}

bool CChozoGhostMP1::ShouldMove(CStateManager& mgr, float arg) { return mBehaveType == kBT_Move; }

bool CChozoGhostMP1::Leash(CStateManager& mgr, float arg) {
  return mPlayerInLeashRange || CPatternedMP1::Leash(mgr, arg);
}

bool CChozoGhostMP1::ShouldFlinch(CStateManager& mgr, float arg) { return mFlinch; }

bool CChozoGhostMP1::AggressionCheck(CStateManager& mgr, float arg) { return mAggressive; }

void CChozoGhostMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mLookTracking.StopLookTracking();
    ReleaseCoverPoint(mgr, mCoverPoint);
    SetAnimationState(kAS_Ready);
    x961_0_ = true;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Generate, &CPatternedMP1::TryGenerate, 1);
    if (GetAnimationState() == kAS_Repeat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    }
    break;
  case kStateMsg_Deactivate:
    SetAnimationState(kAS_NotReady);
    break;
  }
}

void CChozoGhostMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    ReleaseCoverPoint(mgr, mCoverPoint);
    mAlphaDelta = 4.f;
    mFadedOut = false;
    mFadedIn = false;
    mLookTracking.StopLookTracking();
    Stop(mgr);
    break;
  case kStateMsg_Update:
    Stop(mgr);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    break;
  }
}

CProjectileInfoMP1* CChozoGhostMP1::ProjectileInfo() {
  if (mAttackType == 2) {
    return &mProjectileInfo1;
  }
  return &mProjectileInfo2;
}

void CChozoGhostMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                     EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile: {
    const CTransform4f locator = GetLctrTransform(node);
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CTransform4f projectileXf = CTransform4f::LookAt(locator.GetTranslation(), aimPos,
                                                           CVector3f::skUpVector, 1.9073486e-06f);
    switch (mAttackType) {
    case 2: {
      CGameProjectileMP1* projectile = LaunchProjectile(
          projectileXf, mgr, 2,
          static_cast< CWeaponMP1::EProjectileAttrib >(CWeaponMP1::kPA_BigStrike |
                                                       CWeaponMP1::kPA_StaticInterference),
          true, mProjectileVisor, mSoundProjectileVisor, false, CVector3f(1.f, 1.f, 1.f), false);
      if (projectile) {
        projectile->SetDamageDuration(x8f4_);
        projectile->SetInterferenceDuration(x8f4_);
        projectile->SetMinHomingDistance(x918_);
      }
      break;
    }
    default: {
      CGameProjectileMP1* projectile = LaunchProjectile(
          projectileXf, mgr, 5,
          static_cast< CWeaponMP1::EProjectileAttrib >(CWeaponMP1::kPA_DamageFalloff |
                                                       CWeaponMP1::kPA_StaticInterference),
          true, mProjectileVisor, mSoundProjectileVisor, false, CVector3f(1.f, 1.f, 1.f), false);
      if (projectile) {
        const float speed = ProjectileInfo()->GetInitialSpeed();
        if (speed > 0.f) {
          projectile->SetWeakenTime(80.f / speed);
        }
        projectile->SetDamageDuration(x8f4_);
        projectile->SetInterferenceDuration(x8f4_);
        projectile->SetMinHomingDistance(x918_);
      }
      break;
    }
    }
    handled = true;
    break;
  }
  case kUE_FadeIn:
    if (mFadedOut) {
      mAlphaDelta = 2.f;
      NMP1AudioUtils::CSfxManager::AddEmitter(mSfxFadeIn, *GetOwnerGOC(),
                                              GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                              false, false, 0x7f, 0);
    }
    AddMaterial(kMT_Target, mgr);
    mFadedOut = false;
    mFadedIn = true;
    handled = true;
    break;
  case kUE_FadeOut:
    if (mFadedIn) {
      mAlphaDelta = -2.f;
      NMP1AudioUtils::CSfxManager::AddEmitter(mSfxFadeOut, *GetOwnerGOC(),
                                              GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                              false, false, 0x7f, 0);
    }
    RemoveMaterial(kMT_Target, mgr);
    mFadedIn = false;
    mFadedOut = true;
    mShouldSwoosh = true;
    handled = true;
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
  if (type == kUE_Delete) {
    mAlphaDelta = -1.f;
  }
}

void CChozoGhostMP1::KnockBack(const CVector3f& dir, CStateManager& mgr, const CDamageInfoMP1& info,
                               float magnitude, bool direct, bool inDeferred) {
  if (!IsAlive()) {
    KnockBackCtrl().EnableAnimReaction(CKnockBackMgrMP1::kAR_Hurled, false);
  } else if (!KnockBackCtrl().IsAnimReactionEnabled(CKnockBackMgrMP1::kAR_KnockBack) &&
             info.GetWeaponMode().IsCharged()) {
    KnockBackCtrl().SetAnimReactionRange(CKnockBackMgrMP1::kAR_Hurled, CKnockBackMgrMP1::kAR_Fall);
  }
  CPatternedMP1::KnockBack(dir, mgr, info, magnitude, direct, inDeferred);
  KnockBackCtrl().SetAnimReactionRange(CKnockBackMgrMP1::kAR_Flinch, CKnockBackMgrMP1::kAR_Fall);
  if (IsAlive()) {
    if (KnockBackCtrl().GetActiveParms().mAnimReaction == CKnockBackMgrMP1::kAR_Hurled) {
      StateMachineState().SetState(mgr, *this, GetStateMachine(), rstl::string_l("Hurled"));
    }
  } else {
    Stop(mgr);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
  }
}

void CChozoGhostMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CPatternedMP1::Think(dt, mgr);
  SetPatternedHot(false);
  mLookTracking.UpdateLookTracking(mgr, dt);
  mSpaceWarpTime = CMath::FastMax(0.f, mSpaceWarpTime - dt);
  SetTargetable(IsVisible(mgr));
  if (GetTargetable()) {
    AddMaterial(kMT_NonSolidDamageable, mgr);
  } else {
    RemoveMaterial(kMT_NonSolidDamageable, mgr);
  }
}

float CChozoGhostMP1::GetGravityConstant() const { return 60.f; }
