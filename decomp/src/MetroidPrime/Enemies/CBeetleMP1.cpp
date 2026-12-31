#include "MetroidPrime/Enemies/CBeetleMP1.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

#include <float.h>
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

static inline CVector2f Flat(const CVector3f& v) { return CVector2f(v.GetX(), v.GetZ()); }

static inline float FlatDistSquared(const CVector2f& a, const CVector3f& b) {
  const CVector2f delta(a.GetX() - b.GetX(), a.GetY() - b.GetZ());
  return delta.GetX() * delta.GetX() + delta.GetY() * delta.GetY();
}

static bool IsNamed(const char* name, const rstl::string& other) {
  ulong length = 0;
  while (name[length] != '\0') {
    ++length;
  }
  if (length != other.size()) {
    return false;
  }
  for (ulong i = 0; i < length; ++i) {
    if (name[i] != other[i]) {
      return false;
    }
  }
  return true;
}

static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

static const char* const kBiteLctrName = "LCTR_GARMOUTH";
static const char* const kDamageLctrName = "Target_Tail";
static const char* const kBetaLctrName = "Target_Tail";

CBeetleMP1::CBeetleMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
    const CPatternedInfoMP1& pInfo, CPatternedMP1::EFlavorType flavor,
    CBeetleMP1::EEntranceType entranceType, float initialAttackDelay, float retreatTime,
    const CDamageInfoMP1& touchDamage, const CDamageVulnerabilityMP1& platingVuln,
    const CVector3f& tailAimReference, float f3, const CDamageVulnerabilityMP1& tailVuln, bool b,
    const CActorParametersMP1& actorParams, const rstl::optional_object< CStaticResMPT >& tailModel)
: CPatternedMP1(kPA_Beetle, flavor, info, xf, mData, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actorParams,
                flavor != kFT_Zero ? CKnockBackMgrMP1::kCS_Medium : CKnockBackMgrMP1::kCS_Small)
, mStateProg(-1)
, mEntranceType(entranceType)
, mAiMgr(kInvalidUniqueId)
, mTailAimReference(tailAimReference)
, mF3(f3)
, mTouchDamage(touchDamage)
, mHeadbuttDist(FLT_MAX)
, mJumpBackwardDist(FLT_MAX)
, mAnimTimeRem(0.f)
, mTailModel(tailModel.valid()
                 ? rstl::optional_object< CModelDataMP1 >(CModelDataMP1(
                       *GetOwnerGOC(), *tailModel, CModelLightingDataMP1::FromParams(actorParams)))
                 : rstl::optional_object< CModelDataMP1 >())
, mPathFindSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mRetreatPoints()
, mPlatingVuln(platingVuln)
, mTailVuln(tailVuln)
, mAttackDelayTimer(initialAttackDelay)
, mStateFinishTimer(FLT_MAX)
, mSpeedBackup(mSpeed)
, mPosDeviationCounter(0)
, mPredictPos(CVector3f::skZeroVector)
, mIntoGroundFactor(1.f)
, mRetreatTime(retreatTime)
, mHitSomething(false)
, mBurrowing(false)
, mCanSkid(false)
, xb78_3_(false)
, xb78_4_(b) {
  CPASAnimParmData headbuttParms(pas::kAS_MeleeAttack, CPASAnimParm::FromEnum(0),
                                 CPASAnimParm::FromEnum(1));
  mHeadbuttDist = GetAnimationDistance(headbuttParms);

  CPASAnimParmData jumpBackParms(pas::kAS_Step, CPASAnimParm::FromEnum(1),
                                 CPASAnimParm::FromEnum(0));
  const CVector3f scale = ModelData()->GetScale();
  const float jumpBackDist = GetAnimationDistance(jumpBackParms);
  mJumpBackwardDist = scale.GetX() * jumpBackDist;

  EnableDualRenderMode();
  if (mFlavor == kFT_One) {
    KnockBackCtrl().SetLocomotionDuringElectrocution(true);
  }

  if (Shadow() != nullptr) {
    static const CAABox skShadowBounds[] = {
        CAABox(CVector3f(-2.1f, -3.f, -2.1f), CVector3f(2.1f, 3.f, 2.1f)),
        CAABox(CVector3f(-3.f, -4.5f, -3.f), CVector3f(3.f, 4.5f, 3.f)),
    };
    NSimpleShadow::setup_for_anchor_sampled_mode(*Shadow(), 2.f, -2.f, 0.5f);
    Shadow()->SetOverrideCasterBounds(&skShadowBounds[flavor]);
  }
}

CBeetleMP1::~CBeetleMP1() {}

void* CBeetleMP1::TypesMatch(int type) const {
  if (type == kTI_CBeetleMP1) {
    return const_cast< CBeetleMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CBeetleMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  bool forward = true;

  switch (msg) {
  case kSM_Activate:
    SquadAdd(mgr);
    break;
  case kSM_Deactivate:
  case kSM_Deleted:
    SquadRemove(mgr);
    mTailModel.clear();
    break;
  case kSM_Reset:
    xb78_3_ = true;
    break;
  case kSM_OnFloor:
    forward = false;
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    mOnGround = true;
    break;
  case kSM_Falling:
    if (!GetBodyCtrl()->IsFrozen()) {
      const float momentum = GetGravityConstant() * GetMass(mgr);
      SetConstantForceWR(mgr, CVector3f(0.f, -momentum, 0.f));
      mOnGround = false;
    }
    forward = false;
    break;
  case kSM_InitializedInArea: {
    if (mAiMgr == kInvalidUniqueId) {
      mAiMgr = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
      if (GetActive()) {
        SquadAdd(mgr);
      }
    }

    InitDigUpPoints(mgr);

    const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = GameLogicMP1(mgr).AreaGameLogic(GetAreaId());
    mPathFindSearch.SetArea(area->GetPathArea());
    TrySetupModernPathFindSearch(mgr);
    break;
  }
  case kSM_AddSplashInhabitant:
    if (CChar* character = AnimationData()->GetChar()) {
      character->SetCurrentMaterial(29);
    }
    break;
  case kSM_RemoveSplashInhabitant:
    if (CChar* character = AnimationData()->GetChar()) {
      character->SetCurrentMaterial(0);
    }
    break;
  default:
    break;
  }

  if (forward) {
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  }
}

CVector3f CBeetleMP1::GetOrbitPosition(const CStateManager& mgr) const {
  CVector3f ret = CPatternedMP1::GetOrbitPosition(mgr);
  ret.SetY(GetBoundingBox().GetCenterPoint().GetY());
  return ret;
}

void CBeetleMP1::Generate(CStateManager& mgr, EStateMsg msg, float dt) {
  CBodyControllerMP1* bodyCtrl = BodyCtrl();

  switch (msg) {
  case kStateMsg_Activate:
    if (mEntranceType == kET_FacePlayer || bodyCtrl->GetIsActive()) {
      bodyCtrl->CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::kGType_Zero, -1));

      CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
      playerPos.SetY(GetTranslation().GetY());
      CTransform4f lookAt =
          CTransform4f::LookAt(GetTranslation(), playerPos, CVector3f::skUpVector, 1.9073486e-06f);
      lookAt.SetTranslation(GetTranslation());
      SetTransform(lookAt);
    } else {
      bodyCtrl->CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::kGType_Zero, mAnim));
    }

    if (!bodyCtrl->GetIsActive()) {
      bodyCtrl->Activate(mgr);
    }

    RemoveMaterial(kMT_Character, kMT_Solid, mgr);
    EnableBurrowPhysics(mgr);
    mStateProg = 0;
    break;

  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (bodyCtrl->GetCurrentStateId() == pas::kAS_Generate) {
        mStateProg = 2;
        mAnimTimeRem = GetBodyCtrl()->GetAnimTimeRemaining();
      } else {
        bodyCtrl->CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::kGType_Zero, -1));
      }
      break;

    case 2:
      if (bodyCtrl->GetCurrentStateId() != pas::kAS_Generate) {
        mStateProg = 4;
      } else if (GetMaterialList().HasMaterial(kMT_Solid)) {
        if (xb78_3_) {
          mStateProg = 4;
          BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
        } else if (mAnimTimeRem > 0.f) {
          TEntityList nearList;

          const CVector3f pos = GetTranslation();
          CAABox box(pos - CVector3f(5.f, 5.f, 5.f), pos + CVector3f(5.f, 5.f, 5.f));
          CMaterialFilterMP1 solidFilter =
              CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid));

          GameLogicMP1(mgr).BuildNearList(nearList, box, solidFilter, this);

          if (nearList.size() != 0) {
            CVector3f total = CVector3f::skZeroVector;
            const float sepFactor = 5.f * dt / mAnimTimeRem;

            for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
              if (CActorMP1* act = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(*it))) {
                CVector3f separation =
                    mSteeringBehaviors.Separation(*this, act->GetTranslation(), 5.f);
                separation.SetY(CMath::NeonMax(separation.GetY(), 0.f));
                total += separation * sepFactor;
              }
            }

            SetTranslation(GetTranslation() + total);
          }
        }
      }
      break;

    default:
      break;
    }
    break;

  case kStateMsg_Deactivate:
    AddMaterial(kMT_Character, kMT_Solid, kMT_GroundCollider, mgr);
    DisableBurrowPhysics(mgr);
    mBurrowing = false;
    if (mSolidCollision) {
      mPendingDeath = true;
    }
    break;

  default:
    break;
  }
}

void CBeetleMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float dt) {
  CBodyControllerMP1* bodyCtrl = BodyCtrl();

  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    SquadRemove(mgr);
    mStateFinishTimer = 0.f;
    break;

  case kStateMsg_Update:
    if (BodyCtrl()->IsFrozen()) {
      break;
    }
    switch (mStateProg) {
    case 0:
      if (bodyCtrl->GetCurrentStateId() == pas::kAS_Generate) {
        RemoveMaterial(kMT_Character, kMT_Solid, kMT_Target, kMT_Orbit, mgr);
        EnableBurrowPhysics(mgr);
        GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                       CPlayerMP1::kOB_ActivateOrbitSource, mgr);
        mBurrowing = true;
        mAnimTimeRem = GetBodyCtrl()->GetAnimTimeRemaining();
        mStateProg = 2;
      } else if (IsOnGround()) {
        bodyCtrl->CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::kGType_One, -1));
      } else {
        const CVector3f move =
            mSteeringBehaviors.Seek(*this, GameLogicMP1(mgr).GetPlayer()->GetTranslation());
        bodyCtrl->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
      }
      break;

    case 2:
      if (bodyCtrl->GetCurrentStateId() != pas::kAS_Generate) {
        mStateProg = 3;
        mIntoGroundFactor = 0.f;

        CAABox aabb = GetBoundingBox();
        const CVector3f downMove = CVector3f::skDownVector *
                                   (4.f * (aabb.GetMaxPoint().GetY() - aabb.GetMinPoint().GetY()));
        SetTranslation(GetTranslation() + downMove);
      } else {
        const float remTime = GetBodyCtrl()->GetAnimTimeRemaining();
        mIntoGroundFactor = mAnimTimeRem > 0.f ? remTime / mAnimTimeRem : 0.f;
      }
      break;

    case 3:
      mStateFinishTimer += dt;
      if (mStateFinishTimer >= 0.75f) {
        SendScriptMsgs(kSS_DeactivateState, mgr, kSM_None);
        GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
        mStateProg = 4;
        mIntoGroundFactor = 0.f;
      } else {
        CAABox aabb = GetBoundingBox();
        const CVector3f downMove = CVector3f::skDownVector *
                                   (4.f * (aabb.GetMaxPoint().GetY() - aabb.GetMinPoint().GetY()));
        SetTranslation(GetTranslation() + downMove * dt);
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

void CBeetleMP1::TargetPlayer(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (const CTeamAiRoleMP1* role =
            CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId())) {
      mDestPos = role->GetTeamPosition();
    } else {
      mDestPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    }
    mDestObj = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
    mReflectedDestPos = GetTranslation();
    mInPosition = false;
    break;

  default:
    break;
  }
}

void CBeetleMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    target.SetY(GetTranslation().GetY());
    mHitSomething = mCanSkid = false;
    mDestPos = target;
    mStateProg = 0;
    break;
  }

  case kStateMsg_Update:
    switch (mStateProg) {
    case 0: {
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mStateProg = 1;
        mCanSkid = true;
      } else if (IsOnGround()) {
        CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
        aimPos.SetY(GetTranslation().GetY());

        CVector3f aimDelta = aimPos - GetTranslation();
        if (aimDelta.IsNormalizable()) {
          aimPos += 5.f * aimDelta.AsNormalized();
        }

        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_One, aimPos));
      }
      break;
    }
    case 1: {
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mStateProg = 4;
      } else if (IsOnGround()) {
        BodyCtrl()->CommandMgr().DeliverTargetVector(mDestPos - GetTranslation());
      } else {
        mStateProg = 2;
      }
      break;
    }
    case 2: {
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mStateProg = 4;
      }
      break;
    }
    default:
      break;
    }

    if (mSolidCollision) {
      mHitSomething = true;
    }
    break;

  case kStateMsg_Deactivate:
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mAiMgr, GetUniqueId(),
                                   true);
    mAttackDelayTimer = Area()->Random().Float() * mAttackTimeVariation + mAverageAttackTime;
    break;

  default:
    break;
  }
}

void CBeetleMP1::FollowPattern(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 1;
    break;

  case kStateMsg_Update:
    switch (mStateProg) {
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mStateProg = 3;
      } else if (IsOnGround()) {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Left, pas::kStep_Normal));
      }
      break;

    case 3:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step && IsOnGround()) {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Right, pas::kStep_Normal));
        mStateProg = 2;
      }
      break;

    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mStateProg = mAttackDelayTimer <= 0.f ? 4 : 1;
      }
      break;

    default:
      break;
    }

    {
      const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      BodyCtrl()->CommandMgr().DeliverTargetVector(delta);
    }
    break;

  default:
    break;
  }
}

bool CBeetleMP1::HasAttackPattern(CStateManager& mgr, float arg) { return true; }

bool CBeetleMP1::InRange(CStateManager& mgr, float arg) {
  CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetTranslation();

  if (const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId())) {
    if (role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Melee) {
      target = role->GetTeamPosition();
    }
  }

  const CVector3f delta = target - GetTranslation();
  return delta.MagSquared() < 100.f;
}

bool CBeetleMP1::InAttackPosition(CStateManager& mgr, float arg) {
  bool inAttackPos = false;

  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CVector3f& delta = player->GetTranslation() - GetTranslation();
  float distSq = delta.MagSquared();

  const float minRange = mMinAttackRange;
  if (distSq > minRange * minRange) {
    const float maxRange = mMaxAttackRange;
    if (distSq < maxRange * maxRange && SpotPlayer(mgr, mLeashRadius)) {
      inAttackPos = true;
    }
  }

  return inAttackPos;
}

bool CBeetleMP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (mAttackDelayTimer <= 0.f) {
    if (CScriptTeamAiMgrMP1* aiMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mAiMgr))) {
      if (aiMgr->HasTeamAiRole(GetUniqueId())) {
        return aiMgr->StartMeleeAttack(GetUniqueId());
      }
    }

    return true;
  }

  return false;
}

bool CBeetleMP1::ShouldJumpBack(CStateManager& mgr, float arg) {
  const CVector3f backDir = -GetTransform().GetColumn(2);
  const CAABox& aabb = GetBaseBoundingBox();

  const float minZ = aabb.GetMinPoint().GetY();
  const float maxZ = aabb.GetMaxPoint().GetY();
  const float halfHeight = 0.5f * (maxZ - minZ);
  const CVector3f pos = GetTranslation() + CVector3f(-0.f, halfHeight, 0.f);

  bool doJumpBack = false;
  TEntityList nearList;
  CMaterialFilterMP1 charFilter = CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
  GameLogicMP1(mgr).BuildNearList(nearList, pos, backDir, mJumpBackwardDist, charFilter, this);

  TUniqueId id = kInvalidUniqueId;
  CRayCastResultMP1 result = GameLogicMP1(mgr).RayWorldIntersection(
      id, pos, backDir, mJumpBackwardDist, skSolidFilter, nearList);
  if (!result.IsValid()) {
    doJumpBack = true;
  }

  return doJumpBack;
}

void CBeetleMP1::JumpBack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Step) {
        mStateProg = 2;
      } else if (IsOnGround()) {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_Normal));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Step) {
        mStateProg = 4;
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

bool CBeetleMP1::ShouldDoubleSnap(CStateManager& mgr, float arg) {
  bool doDoubleSnap = false;
  if (!GetSearchPath() && IsOnGround()) {
    const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
    const float dist = mHeadbuttDist + mMaxAttackRange;
    const float distSq = dist * dist;
    CVector3f targetPos = player->GetTranslation();
    if (const CTeamAiRoleMP1* role =
            CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId())) {
      targetPos = role->GetTeamPosition();
    }

    const CVector3f delta = targetPos - GetTranslation();
    if (delta.MagSquared() > distSq) {
      const CVector3f forward = GetTransform().GetColumn(2);
      if (CVector3f::Dot(forward, delta.AsNormalized()) > 0.98f) {
        TEntityList nearList;
        CMaterialFilterMP1 charFilter =
            CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
        GameLogicMP1(mgr).BuildNearList(nearList, GetTranslation(), forward, mHeadbuttDist,
                                        charFilter, this);

        TUniqueId id = kInvalidUniqueId;
        CRayCastResultMP1 result = GameLogicMP1(mgr).RayWorldIntersection(
            id, GetTranslation(), forward, mHeadbuttDist, skSolidFilter, nearList);
        if (!result.IsValid()) {
          doDoubleSnap = true;
        }
      }
    }
  }

  return doDoubleSnap;
}

void CBeetleMP1::DoubleSnap(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_Zero));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mStateProg = 4;
      } else {
        BodyCtrl()->CommandMgr().DeliverTargetVector(mDestPos - GetTranslation());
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

void CBeetleMP1::Shuffle(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mInPosition = false;
    break;
  case kStateMsg_Update: {
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    const float midRange = (mMinAttackRange + mMaxAttackRange) * 0.5f;
    const CVector3f playerToThis = GetTranslation() - playerPos;
    const CVector3f& playerLimit = playerToThis.IsNormalizable()
                                       ? playerPos + midRange * playerToThis.AsNormalized()
                                       : playerPos + midRange * GetTransform().GetColumn(2);

    const CVector3f dist = GetTranslation() - playerLimit;
    if (dist.MagSquared() > 4.f) {
      const int stepDir = FindBestStepDirection(-playerToThis);
      switch (stepDir) {
      case pas::kSD_Forward:
      case pas::kSD_Backward: {
        const CVector3f move = mSteeringBehaviors.Arrival(*this, mDestPos, mMaxAttackRange);
        const CVector3f forward = GetTransform().GetColumn(2);

        if (CVector3f::Dot(forward, move) >= 0.f || CVector3f::Dot(forward, playerToThis) >= 0.f) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
        } else {
          const CVector3f faceDir =
              playerToThis.IsNormalizable() ? -playerToThis.AsNormalized() : forward;
          BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, faceDir, 1.f));
        }
        break;
      }
      case pas::kSD_Left:
      case pas::kSD_Right:
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCStepCmdMP1(static_cast< pas::EStepDirection >(stepDir), pas::kStep_Normal));
        break;
      default:
        break;
      }

      BodyCtrl()->CommandMgr().DeliverTargetVector(-playerToThis);
    } else {
      mInPosition = true;
    }
    break;
  }
  default:
    break;
  }
}

bool CBeetleMP1::HitSomething(CStateManager& mgr, float arg) { return mHitSomething; }

bool CBeetleMP1::Stuck(CStateManager& mgr, float arg) {
  return ShouldDegenerateFromPlayerInWater(mgr) || mPosDeviationCounter > 30;
}

bool CBeetleMP1::ShouldDegenerateFromPlayerInWater(const CStateManager& mgr) const {
  return xb78_4_ && GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate &&
         GameLogicMP1(mgr).GetPlayer()->GetDistanceUnderWater() > 0.25f;
}

bool CBeetleMP1::TooClose(CStateManager& mgr, float arg) {
  if (IsStuckOnPlayer(mgr)) {
    return false;
  }
  return CPatternedMP1::TooClose(mgr, arg);
}

// Whether the player stands on it.
bool CBeetleMP1::IsStuckOnPlayer(const CStateManager& mgr) const {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  if (object != nullptr) {
    const CPhysicsObject* playerObject = player->GetPhysicsObject(mgr);
    if (playerObject != nullptr) {
      NPhysicsTypes::CPhysicsNearList nearList;
      nearList.push_back(object->GetId());
      CCollisionInfoList list;
      float distance = 0.1f;
      return NPhysicsCollision::GetSweptCollision(
                 *mgr.PhysicsWorld(), *playerObject->GetState().GetCollisionObject(),
                 playerObject->GetTransform(), nearList,
                 *playerObject->GetState().GetCollisionFilter(),
                 static_cast< const CUnitVector3f& >(CVector3f::skUpVector), distance,
                 list) == NCollisionRayCast::kRR_Inside;
    }
  }
  return false;
}

bool CBeetleMP1::Leash(CStateManager& mgr, float arg) {
  if (ShouldDegenerateFromPlayerInWater(mgr)) {
    return true;
  }
  return CPatternedMP1::Leash(mgr, arg);
}

bool CBeetleMP1::ShouldTurn(CStateManager& mgr, float arg) {
  CVector2f delta2f = Flat((GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()));
  CVector2f forward2f = Flat(GetTransform().GetColumn(2));
  return CVector2f::GetAngleDiff(forward2f, delta2f) > 0.5235988f;
}

void CBeetleMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    break;

  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Turn) {
        mStateProg = 2;
      } else {
        CVector3f thisToPlayer = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
        CVector3f faceVec = thisToPlayer.Magnitude() > FLT_EPSILON ? thisToPlayer.AsNormalized()
                                                                   : CVector3f::skZeroVector;
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, faceVec, 1.f));
      }
      break;

    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Turn) {
        mStateProg = 4;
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

bool CBeetleMP1::AnimOver(CStateManager& mgr, float arg) { return mStateProg == 4; }

bool CBeetleMP1::ShouldTaunt(CStateManager& mgr, float arg) {
  if (const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId())) {
    if (role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Unknown ||
        role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Unassigned) {
      const CVector3f delta = role->GetTeamPosition() - GetTranslation();
      return delta.MagSquared() < 100.f;
    }
  }

  return false;
}

bool CBeetleMP1::ShotAt(CStateManager& mgr, float arg) {
  if (mFlavor == kFT_Two && mRetreatPoints.size() > 0) {
    return mHitByPlayerProjectile != 0;
  }

  return false;
}
bool CBeetleMP1::PatternOver(CStateManager& mgr, float arg) { return AnimOver(mgr, arg); }

void CBeetleMP1::Skid(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    if (IsOnGround() && mCanSkid) {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCSlideCmdMP1(pas::kSlide_Zero, GetTransform().GetColumn(2)));
      mStateProg = 2;
    }
    break;

  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Slide) {
      mStateProg = 4;
    }
    break;

  case kStateMsg_Deactivate:
    mCanSkid = false;
    break;

  default:
    break;
  }
}

void CBeetleMP1::Taunt(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    const pas::ETauntType type =
        Area()->Random().Float() < 0.75f ? pas::kTT_One : pas::kTT_Zero;
    BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(type));
    mStateProg = 2;
    break;
  }

  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Taunt) {
      mStateProg = 4;
    } else {
      BodyCtrl()->CommandMgr().DeliverTargetVector(GameLogicMP1(mgr).GetPlayer()->GetTranslation() -
                                                   GetTranslation());
    }
    break;

  default:
    break;
  }
}

void CBeetleMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (GetSearchPath()) {
      GetPathDestination(mgr, mDestPos);
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;

  case kStateMsg_Update: {
    CVector3f dest = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    GetPathDestination(mgr, dest);

    const CVector3f delta = dest - GetTranslation();
    CVector3f move;
    if (!PathShagged(mgr, 0.f) && !mPathFindSearch.IsOver()) {
      CPatternedMP1::PathFind(mgr, msg, dt);
      move = GetBodyCtrl()->GetCommandMgr().GetMoveVector();
    } else {
      move = mSteeringBehaviors.Arrival(*this, dest, 5.f);
    }

    const CVector3f forward = GetTransform().GetColumn(2);
    if (CVector3f::Dot(forward, move) >= 0.f || CVector3f::Dot(forward, delta) <= 0.f) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
    } else {
      const CVector3f face = delta.IsNormalizable() ? delta.AsNormalized() : forward;
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, face, 1.f));
    }

    ApplySeparationBehavior(mgr);
    break;
  }

  default:
    break;
  }
}

void CBeetleMP1::Retreat(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    SquadRemove(mgr);
    mStateFinishTimer = 0.f;
    mSpeed = 2.f * mSpeedBackup;
    break;

  case kStateMsg_Update:
    if (BodyCtrl()->IsFrozen()) {
      break;
    }
    switch (mStateProg) {
    case 0:
      if (BodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Generate) {
        RemoveMaterial(kMT_Character, kMT_Solid, kMT_Target, kMT_Orbit, mgr);
        EnableBurrowPhysics(mgr);
        GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                       CPlayerMP1::kOB_ActivateOrbitSource, mgr);
        mBurrowing = true;
        mAnimTimeRem = GetBodyCtrl()->GetAnimTimeRemaining();
        mStateProg = 2;
      } else if (IsOnGround()) {
        CBCGenerateCmdMP1 cmd(pas::kGType_One, CVector3f::skZeroVector, true);
        cmd.Set_xc(false);
        BodyCtrl()->CommandMgr().DeliverCmd(cmd);
      } else {
        const CVector3f move =
            mSteeringBehaviors.Seek(*this, GameLogicMP1(mgr).GetPlayer()->GetTranslation());
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
      }
      break;

    case 2:
      if (BodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Generate ||
          BodyCtrl()->IsAnimationOver()) {
        mStateProg = 3;
        mIntoGroundFactor = 0.f;

        CAABox aabb = GetBoundingBox();
        const float downScale = 3.f * (aabb.GetMaxPoint().GetY() - aabb.GetMinPoint().GetY());
        const CVector3f downMove = downScale * CVector3f::skDownVector;
        SetTranslation(GetTranslation() + downMove);
      } else {
        const float remTime = GetBodyCtrl()->GetAnimTimeRemaining();
        mIntoGroundFactor = mAnimTimeRem > 0.f ? remTime / mAnimTimeRem : 0.f;
      }
      break;

    case 3:
      mStateFinishTimer += dt;
      if (mStateFinishTimer >= mRetreatTime) {
        mStateProg = 4;
        mIntoGroundFactor = 0.f;
      } else {
        CAABox aabb = GetBoundingBox();
        const float downScale = 3.f * (aabb.GetMaxPoint().GetY() - aabb.GetMinPoint().GetY());
        const CVector3f downMove = downScale * CVector3f::skDownVector;
        const CVector3f retreatMove =
            mRetreatTime > 0.f ? downMove * (1.f / mRetreatTime) : downMove;
        SetTranslation(GetTranslation() + dt * retreatMove);
      }
      break;

    default:
      break;
    }
    break;

  case kStateMsg_Deactivate: {
    if (!mAlive) {
      break;
    }
    const int point = PickRandomDigUpPointIndex(mgr);
    if (point != -1) {
      SetTranslation(mRetreatPoints[point]);
      AddMaterial(kMT_Character, kMT_Solid, kMT_Target, kMT_Orbit, mgr);
      DisableBurrowPhysics(mgr);
    } else {
      SendScriptMsgs(kSS_DeactivateState, mgr, kSM_None);
      GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
    }

    mHitByPlayerProjectile = false;
    mSpeed = mSpeedBackup;
    mBurrowing = false;
    BodyCtrl()->BodyStateInfo().GetCurrentState()->SetAllowTransitionToLocomotion(true);
    break;
  }

  default:
    break;
  }
}

void CBeetleMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                 EUserEventType type, float dt) {
  bool handled = false;

  switch (type) {
  case kUE_ChangeMaterial:
    AddMaterial(kMT_Character, kMT_Solid, mgr);
    DisableBurrowPhysics(mgr);
    mVerticalMovement = true;
    RemoveMaterial(kMT_GroundCollider, mgr);
    handled = true;
    break;

  case kUE_GenerateEnd:
    mVerticalMovement = false;
    AddMaterial(kMT_GroundCollider, mgr);
    handled = true;
    break;

  case kUE_DamageOn: {
    const float scale = ModelData()->GetScale().GetX();
    CVector3f bite = GetLocatorTransform(rstl::string_l(kBiteLctrName)).GetTranslation();

    CVector3f bitePos = bite * scale;
    bitePos = GetTransform() * bitePos;
    const CVector3f extent = CVector3f(-2.f, 0.5f, 2.f) * scale;
    const CAABox biteBox(bitePos - extent, bitePos + extent);
    if (biteBox.DoBoundsOverlap(GameLogicMP1(mgr).GetPlayer()->GetBoundingBox())) {
      GameLogicMP1(mgr).ApplyDamage(
          mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
          mTouchDamage, NStateManagerLogicDefaults::default_damage_filter(),
          NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(),
          true);
    }

    handled = true;
    break;
  }

  case kUE_Delete:
    handled = true;
    break;

  default:
    break;
  }

  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

void CBeetleMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  if (const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId())) {
    pas::ELocomotionType locomotion = pas::kLT_Relaxed;
    if (role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Melee) {
      locomotion = pas::kLT_Lurk;
    }
    BodyCtrl()->SetLocomotionType(locomotion);
  } else {
    SquadAdd(mgr);
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
  }

  KnockBackCtrl().EnableKnockBackPhysics(IsOnGround());

  if (mAttackDelayTimer > 0.f) {
    mAttackDelayTimer -= dt;
  }

  CVector2f predictPos = Flat((mPredictPos - GetTranslation()));
  if (CVector2f::Dot(predictPos, predictPos) > 0.1f * dt) {
    ++mPosDeviationCounter;
  } else {
    mPosDeviationCounter = 0;
  }

  CPatternedMP1::Think(dt, mgr);

  mPredictPos = GetTranslation() + GetVelocityWR(mgr) * dt;

  if (xb78_4_ && !IsNamed(mStateMachineState.GetName(), rstl::string_l("Deactivate"))) {
    if (const CScriptWaterMP1* water =
            TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(InFluidId()))) {
      const CAABox bounds = water->GetTriggerBoundsWR();
      if (GetTranslation().GetY() < bounds.GetMaxPoint().GetY()) {
        MassiveDeath(mgr, kPS_Yes);
      }
    }
  }
}

void CBeetleMP1::CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                              CStateManager& mgr) {
  static CMaterialListMP1 skEnvList(kMT_Ceiling, kMT_Wall);

  for (int i = 0; i < list.GetCount(); ++i) {
    if (list.GetItem(i).GetMaterialLeft().SharesMaterials(skEnvList) &&
        GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
      SetVelocityWR(mgr, CVector3f::skZeroVector);
    }
  }

  CPatternedMP1::CollidedWith(id, list, mgr);
}

void CBeetleMP1::Burn(CStateManager& mgr, float duration, float damage) {
  CDamageVulnerabilityMP1 dVuln = *GetDamageVulnerability();
  if (!mBurrowing && mFlavor == kFT_One) {
    dVuln = mTailVuln;
  }

  switch (dVuln.GetVulnerability(CWeaponModeMP1(kWT_Wave), CDamageVulnerabilityMP1::kRD_No)) {
  case kVN_Weak:
    BodyCtrl()->SetOnFire(mgr, 1.5f * duration);
    mPendingFireDamage = 1.5f * damage;
    break;
  case kVN_Normal:
    BodyCtrl()->SetOnFire(mgr, duration);
    mPendingFireDamage = damage;
    break;
  default:
    break;
  }
}

void CBeetleMP1::Shock(CStateManager& mgr, float duration, float damage) {
  CDamageVulnerabilityMP1 dVuln = *GetDamageVulnerability();
  if (!mBurrowing && mFlavor == kFT_One) {
    dVuln = mTailVuln;
  }

  switch (dVuln.GetVulnerability(CWeaponModeMP1(kWT_Wave), CDamageVulnerabilityMP1::kRD_No)) {
  case kVN_Weak:
    BodyCtrl()->SetElectrocuting(mgr, 1.5f * duration);
    mPendingShockDamage = 1.5f * damage;
    break;
  case kVN_Normal:
    BodyCtrl()->SetElectrocuting(mgr, duration);
    mPendingShockDamage = damage;
    break;
  default:
    break;
  }
}

const CDamageVulnerabilityMP1*
CBeetleMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& position,
                                   const CVector3f& direction, const CDamageInfoMP1& damage) const {
  if (mBurrowing) {
    return &CDamageVulnerabilityMP1::sPassThruVulnerability;
  }

  if (mFlavor == kFT_One) {
    const CWeaponModeMP1& mode = damage.GetWeaponMode();
    if (mode.IsComboed() && mode.GetType() == kWT_Wave) {
      return &mTailVuln;
    }

    CUnitVector3f centerToPositionDir(position - GetBoundingBox().GetCenterPoint());
    const CVector3f forward = GetTransform().GetColumn(2);
    float forwardDotDirection = CVector3f::Dot(forward, direction);
    float forwardDotCenterPos = CVector3f::Dot(forward, centerToPositionDir);

    if (forwardDotDirection > 0.f && forwardDotCenterPos < -0.5f) {
      return &mTailVuln;
    }

    return &mPlatingVuln;
  }

  return static_cast< const CActorMP1* >(this)->GetDamageVulnerability();
}

const CDamageVulnerabilityMP1* CBeetleMP1::GetDamageVulnerability() const {
  if (mBurrowing) {
    return &CDamageVulnerabilityMP1::sPassThruVulnerability;
  }

  if (mFlavor == kFT_One) {
    if (GetBodyCtrl()->IsOnFire()) {
      return &mTailVuln;
    }
    return &mPlatingVuln;
  }

  return CAiMP1::GetDamageVulnerability();
}

EWeaponCollisionResponseTypes CBeetleMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                   const CVector3f& position,
                                                                   const CVector3f& direction,
                                                                   const CWeaponModeMP1& mode,
                                                                   int attrib) const {
  EWeaponCollisionResponseTypes ret = kWCR_Unknown20;

  if (GetBodyCtrl()->IsFrozen() && mode.GetType() == kWT_Ice) {
    ret = kWCR_None;
  } else if (mBurrowing) {
    ret = kWCR_Unknown84;
  } else if (mFlavor == kFT_One) {
    CUnitVector3f centerToPositionDir(position - GetBoundingBox().GetCenterPoint());
    const CVector3f forward = GetTransform().GetColumn(2);
    float forwardDotDirection = CVector3f::Dot(GetTransform().GetColumn(2), direction);
    float forwardDotCenterPos = CVector3f::Dot(forward, centerToPositionDir);

    if (forwardDotDirection > 0.f && forwardDotCenterPos < -0.5f) {
      ret = kWCR_Unknown52;
    } else if (!mPlatingVuln.WeaponHurts(mode, CDamageVulnerabilityMP1::kRD_No)) {
      ret = kWCR_Unknown84;
    }
  }

  return ret;
}

void CBeetleMP1::TakeDamage(const CVector3f& direction, float magnitude) {
  mDamageCooldownTimer = CPatternedMP1::skDamageHitTime;
}

CVector3f CBeetleMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (mFlavor == kFT_One || mFlavor == kFT_Two) {
    CTransform4f tailXf = GetLctrTransform(rstl::string_l(kDamageLctrName));

    float minFactor = 10.f;
    CVector3f scaleRange = tailXf * mTailAimReference - GetTranslation();
    const CAABox& aabb = GetBoundingBox();
    for (int i = 0; i < 3; ++i) {
      if (scaleRange[i] < 0.f) {
        float factor = (aabb.GetMinPoint()[i] - GetTranslation()[i]) / scaleRange[i];
        if (factor < minFactor) {
          minFactor = factor;
        }
      } else if (scaleRange[i] > 0.f) {
        float factor = (aabb.GetMaxPoint()[i] - GetTranslation()[i]) / scaleRange[i];
        if (factor < minFactor) {
          minFactor = factor;
        }
      }
    }

    return GetTranslation() + minFactor * scaleRange;
  }

  return CPatternedMP1::GetAimPosition(mgr, dt);
}

void CBeetleMP1::Render(const CStateManager& mgr) const {
  if (mFlavor == kFT_One && mAlive && mTailModel.valid() &&
      GameLogicMP1(mgr).GetThermalFlag() != 1) {
    const CTransform4f tailXf = GetLctrTransform(rstl::string_l(kBetaLctrName));
    CModelFlagsMPT flags = CModelFlagsMPT::Normal();
    if (mDamageCooldownTimer >= 0.f && static_cast< int >(mColor.GetAlpha() * 255.f) == 255) {
      flags = CModelFlagsMPT::ColorAdd(mColor).WithOtherFlags(
          CModelFlagsMPT::TFlags(1 << kMF_Unknown14));
    }
    mTailModel->Render(*GameLogicMP1(mgr).RenderCommandState(), mgr, tailXf, flags, nullptr);
  }

  CPatternedMP1::Render(mgr);
}

void CBeetleMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  if (mAlive) {
    if (mFlavor == kFT_One) {
      CTransform4f backupXf = GetTransform();
      SetTransform(GetLctrTransform(rstl::string_l(kBetaLctrName)));
      SendScriptMsgs(kSS_DeathRattle, mgr, kSM_None);
      SetTransform(backupXf);
      CPatternedMP1::Death(mgr, direction, kSS_Any);
    } else {
      CPatternedMP1::Death(mgr, direction, state);
    }
  }
}

void CBeetleMP1::EnableBurrowPhysics(CStateManager& mgr) {
  CMaterialFilterMP1 filter = GetMaterialFilter();
  filter.ExcludeList().Add(kMT_NoStaticCollision);
  SetMaterialFilter(mgr, filter);
  mVerticalMovement = true;
}

void CBeetleMP1::DisableBurrowPhysics(CStateManager& mgr) {
  CMaterialFilterMP1 filter = GetMaterialFilter();
  filter.ExcludeList().Remove(kMT_NoStaticCollision);
  SetMaterialFilter(mgr, filter);
  mVerticalMovement = false;
}
void CBeetleMP1::SquadAdd(CStateManager& mgr) {
  if (mAiMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* aiMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mAiMgr))) {
      aiMgr->JoinTeam(*this, CTeamAiRoleMP1::kTAR_Melee, CTeamAiRoleMP1::kTAR_Unknown,
                      CTeamAiRoleMP1::kTAR_Invalid);
    }
  }
}

void CBeetleMP1::SquadRemove(CStateManager& mgr) {
  if (mAiMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* aiMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mAiMgr))) {
      if (aiMgr->IsPartOfTeam(GetUniqueId())) {
        aiMgr->QuitTeam(GetUniqueId());
      }
    }
  }
}

CVector3f CBeetleMP1::UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                         const CVector3f& aimPos) {
  const float midRange = 0.5f * (mMinAttackRange + mMaxAttackRange);
  const CVector3f playerToThis = GetTranslation() - aimPos;
  const CVector3f ret = playerToThis.IsNormalizable()
                            ? aimPos + midRange * playerToThis.AsNormalized()
                            : aimPos + midRange * GetTransform().GetColumn(2);
  return ret;
}

void CBeetleMP1::ApplySeparationBehavior(CStateManager& mgr) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
       const IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPatternedMP1* ai = TCastToConstPtr< CPatternedMP1 >(*object->GetEntityMP1())) {
      if (ai != this && ai->GetAreaId() == GetAreaId()) {
        float dist = 4.f;
        if (const CTeamAiRoleMP1* role =
                CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, ai->GetUniqueId())) {
          if (role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Melee) {
            dist *= 2.f;
          }
        }

        const CVector3f move = mSteeringBehaviors.Separation(*this, ai->GetTranslation(), dist);
        if (move.IsNonZero()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
        }
      }
    }
  }
}

void CBeetleMP1::InitDigUpPoints(CStateManager& mgr) {
  for (rstl::vector< SConnection >::const_iterator conn = GetConnectionList().begin();
       conn != GetConnectionList().end(); ++conn) {
    if (IsMP1Connection(mgr, *conn, kSS_Retreat, kSM_Follow, true)) {
      TUniqueId wpId = mgr.GetObjectManager().GetUniqueIdForConnection(conn->mTarget);
      if (const CScriptWaypointMP1* wp =
              TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(wpId))) {
        mRetreatPoints.push_back(wp->GetTranslation());
        if (mRetreatPoints.size() == 8) {
          break;
        }
      }
    }
  }
}

int CBeetleMP1::PickRandomDigUpPointIndex(CStateManager& mgr) {
  int ret = -1;
  if (mRetreatPoints.size() > 0) {
    CVector2f playerPos = Flat(GameLogicMP1(mgr).GetPlayer()->GetTranslation());

    ret = Area()->Random().RangeI(0, mRetreatPoints.size() - 1);

    float maxDist = FlatDistSquared(playerPos, mRetreatPoints[ret]);
    if (maxDist < 100.f) {
      for (int i = 0; i < mRetreatPoints.size(); ++i) {
        const float dist = FlatDistSquared(playerPos, mRetreatPoints[i]);
        if (dist > maxDist) {
          maxDist = dist;
          ret = i;
        }
      }
    }
  }

  return ret;
}

void CBeetleMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  if (mAlive) {
    switch (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr)) {
    case CPlayerStateMP1::kPV_XRay:
      mColor.SetAlpha(0.3f);
      break;
    case CPlayerStateMP1::kPV_Thermal:
      if (mBurrowing) {
        mColor.SetAlpha(mIntoGroundFactor);
      } else {
        mColor.SetAlpha(1.f);
      }
      break;
    default:
      mColor.SetAlpha(1.f);
      break;
    }
  }

  CPatternedMP1::PreRender(mgr, frustum);
}

CActorMP1::TShadowSources CBeetleMP1::ResolveShadowSources() {
  TShadowSources sources = CPatternedMP1::ResolveShadowSources();
  if (!sources.empty() && mTailModel.valid()) {
    sources.push_back(
        NSimpleShadow::SModelInfo(&*mTailModel, GetLctrTransform(rstl::string_l(kBetaLctrName))));
  }
  return sources;
}

void CBeetleMP1::GetPathDestination(CStateManager& mgr, CVector3f& dest) const {
  dest = GameLogicMP1(mgr).GetPlayer()->GetTranslation();

  if (const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mAiMgr, GetUniqueId())) {
    dest = role->GetTeamPosition();
  } else {
    CVector3f thisToDest = dest - GetTranslation();
    const CVector3f thisToDestNorm =
        thisToDest.IsNormalizable() ? -thisToDest.AsNormalized() : GetTransform().GetColumn(2);
    const float midRange = 0.5f * (mMinAttackRange + mMaxAttackRange);
    dest += midRange * thisToDestNorm;
  }
}

float CBeetleMP1::GetGravityConstant() const { return 4.f * kGravityAccel; }

bool CBeetleMP1::IsListening() const { return true; }

bool CBeetleMP1::PathShagged(CStateManager& mgr, float arg) { return false; }

bool CBeetleMP1::NoPathNodes(CStateManager& mgr, float arg) { return false; }

CPathFindSearchAdapterMP1* CBeetleMP1::GetSearchPath() { return &mPathFindSearch; }
