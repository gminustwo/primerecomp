#include "MetroidPrime/Enemies/COmegaPirateMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CGenericSplineControlGOC.hpp"
#include "MetroidPrime/Enemies/CSpacePirateMP1.hpp"
#include "MetroidPrime/Enemies/CElitePirateGrenadeLauncherMP1.hpp"
#include "MetroidPrime/Enemies/CElitePirateMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionUtilsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericSplineControl.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CAuxWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CShockWaveInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

static const char* const skpGrenadeLauncher2LCTR = "grenadeLauncher2_LCTR";
static const char* const skpOmegaLauncher2LCTR = "omega_r_grenadeLauncher_LCTR";

static const CPatternedCollisionUtilsMP1::SSphereJointInfo skCrystalJointList[1] = {
    {"lockon_target_LCTR", 1.f}};
static const CPatternedCollisionUtilsMP1::SOBBoxJointInfo skOBBJointList[11] = {
    {"Spine_2", "Collar", 1.f, 1.f, 1.f},          {"R_ankle", "R_toe_1", 1.f, 1.f, 1.f},
    {"L_ankle", "L_toe_1", 1.f, 1.f, 1.f},         {"R_knee", "R_ankle", 1.f, 1.f, 1.f},
    {"L_knee", "L_ankle", 1.f, 1.f, 1.f},          {"R_elbow", "R_wrist", 1.f, 1.f, 1.f},
    {"L_elbow", "L_wrist", 1.f, 1.f, 1.f},         {"R_wrist", "R_index_1", 1.f, 1.f, 1.f},
    {"L_wrist", "L_index_1", 1.f, 1.f, 1.f},       {"R_index_1", "R_index_3_SDK", 2.f, 2.f, 2.f},
    {"L_index_1", "L_index_3_SDK", 2.f, 2.f, 2.f},
};

static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

COmegaPirateMP1::COmegaPirateMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                                 const CTransform4f& xf, const CModelDataMP1& mData,
                                 const CPatternedInfoMP1& pInfo,
                                 const CActorParametersMP1& actParms,
                                 const CElitePirateDataMP1& data, const CObjectId&,
                                 const CObjectId& skeletonModel,
                                 const CObjectId&, const CObjectId& thermalSpot,
                                 const CObjectId& teleportOut, const CObjectId& teleportIn)
: CElitePirateMP1(info, xf, mData, pInfo, actParms, data)
, mExternalDataHelper(mgr)
, mLauncherId2(kInvalidUniqueId)
, mNormalFadeState(kNFS_Zero)
, mNormalFadeTime(0.f)
, mNormalAlpha(1.f)
, mVisible(true)
, mFadeIn(true)
, mLostAllHp(false)
, mScaleState(kSS_None)
, mScaleTime(0.f)
, mInitialScale(mData.GetScale())
, mDecrement(false)
, mSkeletonModelId(skeletonModel)
, mSkeletonAlpha(0.f)
, mSkeletonFadeState(kSFS_None)
, mSkeletonStateTime(0.f)
, mHearPlayer(false)
, mLocomotionType(pas::kLT_Relaxed)
, mTargetable(false)
, xe8c_(kInvalidUniqueId)
, xe90_(kInvalidUniqueId)
, mHeartVisible(false)
, mInitialXf(CTransform4f::skIdentity)
, mXrayAlphaState(kXFS_None)
, mXrayAlpha(1.f)
, mXrayAlphaStateTime(0.f)
, mXrayFadeInTrigger(false)
, mXrayFadeOutTime(3.f)
, mXrayFadeInTime(1.f)
, mXrayFadeTriggerTime(1.f)
, mMaxEnergy(0.f)
, xef0_(0.f)
, xf08_(0)
, xf0c_(0)
, xf10_(0)
, mScaleUpTrigger(false)
, mCachedSpeed(1.f)
, mCover(false)
, mLastWaypointId(kInvalidUniqueId)
, xf24_(0)
, xf25_(0)
, mArmorPiecesDestroyed(0)
, mLauncher1FollowPlayer(true)
, mLauncher2FollowPlayer(true)
, mPlatformVuln(CDamageVulnerabilityMP1::sNormalVulnerability)
, mArmorPiecesHealed(4)
, mArmorPieceHealTime(0.f)
, mPlatformColor(1.f, 1.f, 1.f, 1.f)
, mHealTime(2.5f)
, mHpLost(0.f)
, mHpLostInPhase(0.f)
, mStateTime(17.f)
, xfbc_(0)
, mExit1Sent(false)
, mExit2Sent(false)
, mArmorPieceActivated(false)
, mCodeTrigger(false)
, mBossPhaseActive(0)
, mDriverId(kInvalidUniqueId)
, mTeleportOutDesc(NParticleUtilsMP1::build_gen_description(
      teleportOut, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mTeleportInDesc(NParticleUtilsMP1::build_gen_description(
      teleportIn, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, x1028_(false)
, x102c_(kInvalidUniqueId)
, x1030_(false)
, x1031_(false) {
  mScriptWaypointPlatforms.reserve(3);
  mScriptPlatforms.reserve(4);
  xef8_.reserve(3);
  xfe0_.reserve(4);
  for (uint i = 0; i < 4; ++i) {
    xfe0_.push_back(0);
  }
  GetSearchPath()->SetMaxSearchRadiusOutsideRegion(20.f);
  if (gpResourceStore != nullptr) {
    const CObjectId area = info.GetOwner()->EntityGOC()->GetArea()->GetAssetId();
    mThermalSpot = gpResourceStore->GetObj(NTextureFormat::build_texture_tag(thermalSpot, area));
    mThermalSpot->Lock();
  }
  if (CSimpleShadowMP1* shadow = Shadow()) {
    shadow->SetMaxObjectHeight(40.f);
  }
}

COmegaPirateMP1::~COmegaPirateMP1() {}

void COmegaPirateMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered: {
    CElitePirateMP1::AcceptScriptMsg(msg, uid, mgr);
    mExternalDataHelper.SetupProxy(mgr, *GetOwnerGOC());
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(CMaterialListMP1(kMT_Character, kMT_CollisionActor, kMT_Platform));
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));
    mLauncherId2 = CreateGrenadeLauncher(mgr);
    InitializeOmegaPirateCollisionManagers(mgr);
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal8);
    mNoXrayModel = false;
    mInitialXf = GetTransform();
    mMaxEnergy = HealthInfo(mgr)->GetHP();
    CActorMP1* launcher1 = static_cast< CActorMP1* >(logic.ObjectById(GetLauncherId()));
    CActorMP1* launcher2 = static_cast< CActorMP1* >(logic.ObjectById(mLauncherId2));
    if (launcher1) {
      launcher1->RemoveMaterial(kMT_Scannable, mgr);
    }
    if (launcher2) {
      launcher2->RemoveMaterial(kMT_Scannable, mgr);
    }
    KnockBackCtrl().EnableKnockBackPhysics(false);
    UpdateTouchBounds(mgr);
    AnimationData()->EnableSkinnedModel(mSkeletonModelId);
    if (Character()->GetNodeId(rstl::string_l(skpOmegaLauncher2LCTR), NAnim::kAS_Any) != -1) {
      x1028_ = true;
    }
    break;
  }
  case kSM_Activate:
    CElitePirateMP1::AcceptScriptMsg(msg, uid, mgr);
    mCollisionActorMgr1->SetActive(mgr, true);
    mCollisionActorMgr2->SetActive(mgr, true);
    KnockBackCtrl().EnableKnockBackPhysics(false);
    if (CEntityMP1* entity = logic.ObjectById(mLauncherId2)) {
      entity->SetActive(true);
    }
    break;
  case kSM_Deactivate:
    CElitePirateMP1::AcceptScriptMsg(msg, uid, mgr);
    mCollisionActorMgr1->SetActive(mgr, false);
    mCollisionActorMgr2->SetActive(mgr, false);
    if (CEntityMP1* entity = logic.ObjectById(mLauncherId2)) {
      entity->SetActive(false);
    }
    break;
  case kSM_Deleted:
    CElitePirateMP1::AcceptScriptMsg(msg, uid, mgr);
    mCollisionActorMgr1->Destroy(mgr);
    mCollisionActorMgr2->Destroy(mgr);
    logic.DeleteObjectRequest(mLauncherId2);
    break;
  case kSM_InitializedInArea: {
    CElitePirateMP1::AcceptScriptMsg(msg, uid, mgr);
    SetMass(mgr, 100000.f);
    const SConnectionList& ownConnections = GetConnectionList();
    const uint count = ownConnections.size();
    for (uint i = 0; i < count; ++i) {
      const SConnection& conn = ownConnections[i];
      const TUniqueId connId = logic.GetIdForScript(conn.mTarget);
      if (connId != kInvalidUniqueId) {
        if (IsMP1Connection(mgr, conn, kSS_Attack, kSM_Activate, true)) {
          if (TCastToPtr< CScriptEffectMP1 >(logic.ObjectById(connId)) == nullptr) {
            if (CScriptPlatformMP1* platform =
                    TCastToPtr< CScriptPlatformMP1 >(logic.ObjectById(connId))) {
              mScriptPlatforms.push_back(connId);
              platform->AddMaterial(kMT_Character, mgr);
              platform->RemoveMaterial(kMT_Scannable, mgr);
              platform->Set_x1a8_29(true);
              platform->SetModelFlags(
                  CModelFlagsMPT::Normal().SetWriteZBufferBeforeRender(true, false));
              CMaterialListMP1 exclude = platform->GetMaterialFilter().GetExcludeList();
              exclude.Add(CMaterialListMP1(kMT_Player, kMT_Character, kMT_CollisionActor));
              platform->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                                   GetMaterialFilter().GetIncludeList(), exclude));
              mPlatformVuln = *platform->GetDamageVulnerability();
              mPlatformColor = platform->GetModelFlags().GetColor();
            }
          }
        } else if (IsMP1Connection(mgr, conn, kSS_Attack, kSM_Follow, true)) {
          if (CScriptWaypointMP1* waypoint =
                  TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(connId))) {
            const auto& connections = waypoint->GetConnectionList();
            const uint waypointCount = connections.size();
            rstl::vector< TUniqueId > platformIds;
            platformIds.reserve(3);
            for (uint j = 0; j < waypointCount; ++j) {
              const TUniqueId platformId = logic.GetIdForScript(connections[j].mTarget);
              if (CScriptPlatformMP1* platform =
                      TCastToPtr< CScriptPlatformMP1 >(logic.ObjectById(platformId))) {
                platform->AddMaterial(kMT_Target, mgr);
                platform->AddMaterial(kMT_Orbit, mgr);
                platformIds.push_back(platformId);
              }
            }
            mScriptWaypointPlatforms.push_back(
                rstl::pair< TUniqueId, rstl::vector< TUniqueId > >(connId, platformIds));
          }
        }
      }
    }
    break;
  }
  case kSM_Touched: {
    CElitePirateMP1::AcceptScriptMsg(msg, uid, mgr);
    if (uid == mLauncherId2 && mLauncherId2 != kInvalidUniqueId) {
      SetShotAt(true, mgr);
    }
    if (const CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(uid))) {
      CEntityMP1* touched = logic.ObjectById(actor->GetLastTouchedObject());
      if (const CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(touched)) {
        if (mCurDamageRemTime <= 0.f) {
          logic.ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                            GetContactDamage(),
                            CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid),
                                                                   CMaterialListMP1()),
                            NStateManagerLogicDefaults::default_knockback_dir(),
                            rstl::optional_object< CVector3f >(), true);
          mCurDamageRemTime = mDamageWaitTime;
        }
      } else if (CSpacePirateMP1* pirate = TCastToPtr< CSpacePirateMP1 >(touched)) {
        pirate->TouchedByOmegaPirate(mgr);
      }
    }
    break;
  }
  case kSM_Damage:
    if (uid == mLauncherId2 && mLauncherId2 != kInvalidUniqueId) {
      DeliverGrenadeLauncherKnockBackCmd();
    }
    CElitePirateMP1::AcceptScriptMsg(msg, uid, mgr);
    if (uid == xe8c_ && mXrayAlphaState == kXFS_WaitForTrigger) {
      mXrayAlphaState = kXFS_FadeOut;
      mXrayAlphaStateTime = 0.f;
      x1030_ = true;
    }
    break;
  case kSM_InvulnDamage:
    if (const CGameProjectileMP1* projectile =
            TCastToConstPtr< CGameProjectileMP1 >(logic.GetObjectById(uid))) {
      if (mHeartVisible) {
        logic.ApplyDamage(mgr, uid, xe8c_, projectile->GetOwnerId(),
                          projectile->GetCurrentDamageInfo(),
                          NStateManagerLogicDefaults::default_damage_filter(),
                          NStateManagerLogicDefaults::default_knockback_dir(),
                          rstl::optional_object< CVector3f >(), true);
      }
    }
    SetShotAt(true, mgr);
    break;
  case kSM_Decrement:
    mDecrement = true;
    break;
  case kSM_Increment:
    SetShotAt(true, mgr);
    break;
  case kSM_SetToMax:
    mHearPlayer = true;
    break;
  case kSM_Stop:
    KillOmegaPirate(mgr);
    break;
  case kSM_Start:
    mSpeed = 1.f;
    ++mArmorPiecesDestroyed;
    if (mArmorPiecesDestroyed < 4) {
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentAdditiveStateId() ==
          pas::kAS_AdditiveReaction) {
        BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_StopReaction));
      }
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCKnockBackCmdMP1(GetTransform().GetColumn(0), pas::kS_One));
    }
    break;
  case kSM_Action:
    mSpeed = 1.f;
    ++mArmorPiecesDestroyed;
    if (mArmorPiecesDestroyed < 4) {
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentAdditiveStateId() ==
          pas::kAS_AdditiveReaction) {
        BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_StopReaction));
      }
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCKnockBackCmdMP1(-GetTransform().GetColumn(0), pas::kS_One));
    }
    break;
  case kSM_Reset: {
    mCodeTrigger = true;
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    const uint count = mScriptPlatforms.size();
    for (uint i = 0; i < count; ++i) {
      CActorMP1* platform = static_cast< CActorMP1* >(logic.ObjectById(mScriptPlatforms[i]));
      if ((mCodeTrigger || mBossPhaseActive) && !mHeartVisible) {
        platform->AddMaterial(kMT_Target, kMT_Orbit, mgr);
      }
    }
    break;
  }
  case kSM_Open:
    if (xfe0_[3] != 0) {
      --xfe0_[3];
    } else {
      xfe0_[3] = 0;
    }
    break;
  case kSM_SetToZero:
    if (xfe0_[2] != 0) {
      --xfe0_[2];
    } else {
      xfe0_[2] = 0;
    }
    break;
  case kSM_StopAndReset:
    if (xfe0_[1] != 0) {
      --xfe0_[1];
    } else {
      xfe0_[1] = 0;
    }
    break;
  case kSM_UNKM18:
    if (xfe0_[0] != 0) {
      --xfe0_[0];
    } else {
      xfe0_[0] = 0;
    }
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorMgr1.get() != nullptr) {
      mCollisionActorMgr1->ProcessAIUpdateDisabled(mgr);
    }
    if (mCollisionActorMgr2.get() != nullptr) {
      mCollisionActorMgr2->ProcessAIUpdateDisabled(mgr);
    }
    break;
  default:
    CElitePirateMP1::AcceptScriptMsg(msg, uid, mgr);
    break;
  }
}

void COmegaPirateMP1::InitializeOmegaPirateCollisionManagers(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > spheres;
  spheres.reserve(1);
  AddOmegaPirateSphereCollisionList(skCrystalJointList, 1, spheres);
  mCollisionActorMgr1.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), spheres, true));
  SetOmegaPirateCrystalCollisionMaterialProperties(mCollisionActorMgr1, mgr);
  xe8c_ = mCollisionActorMgr1->GetCollisionDescFromIndex(0).mActorId;
  if (CActorMP1* actor = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(xe8c_))) {
    const CHealthInfoMP1* health = HealthInfo(mgr);
    *actor->HealthInfo(mgr) = *health;
  }
  rstl::vector< SJointCollisionDescriptionMP1 > boxes;
  boxes.reserve(11);
  AddOBBCollisionList(skOBBJointList, 11, boxes);
  mCollisionActorMgr2.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), boxes, true));
  SetOmegaPirateOBBCollisionMaterialProperties(mCollisionActorMgr2, mgr);
  xe90_ = mCollisionActorMgr2->GetCollisionDescFromIndex(0).mActorId;
  x102c_ = mCollisionActorMgr2->GetCollisionDescFromIndex(10).mActorId;
}

void COmegaPirateMP1::KillOmegaPirate(CStateManager& mgr) {
  StopLoopedSounds();
  SetTransform(mInitialXf);
  mFadeIn = true;
  mHeartVisible = false;
  SendScriptMsgs(kSS_DeathRattle, mgr, kSM_None);
  SendScriptMsgs(kSS_Dead, mgr, kSM_None);
  SendScriptMsgs(kSS_Inside, mgr, kSM_None);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const uint numPlatforms = mScriptPlatforms.size();
  for (uint i = 0; i < numPlatforms; ++i) {
    if (CActorMP1* platform = static_cast< CActorMP1* >(logic.ObjectById(mScriptPlatforms[i]))) {
      platform->SetActive(false);
      platform->RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
      platform->SetEnableRender(false);
      logic.DeleteObjectRequest(mScriptPlatforms[i]);
    }
  }
  mScriptPlatforms.clear();
  CEntityMP1* launcher1 = logic.ObjectById(GetLauncherId());
  CEntityMP1* launcher2 = logic.ObjectById(mLauncherId2);
  if (launcher1 != nullptr) {
    launcher1->SetActive(false);
  }
  if (launcher2 != nullptr) {
    launcher2->SetActive(false);
  }
  SetActive(false);
  logic.SetEnergyBarActorInfo(kInvalidUniqueId, 0.f, CStateManagerGameLogicMP1::EBossType(3), true);
  mCollisionActorMgr1->SetActive(mgr, false);
  mCollisionActorMgr2->SetActive(mgr, false);
  if (!gpGameState->GameOptions().IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(57))) {
    gpGameState->GameOptions().SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(57),
                                                        NGalleryItemsMP1::EGalleryItemState(1));
  }
}

CVector3f COmegaPirateMP1::GetOrbitPosition(const CStateManager& mgr) const {
  if (mLauncherId2 != kInvalidUniqueId &&
      GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal) {
    if (const CActorMP1* actor =
            static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(mLauncherId2))) {
      return GetGrenadeLaunchPos(*actor);
    }
  }
  return CElitePirateMP1::GetOrbitPosition(mgr);
}

void COmegaPirateMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                      EUserEventType type, float dt) {
  switch (type) {
  case kUE_Projectile:
    CElitePirateMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  case kUE_DamageOn:
    CElitePirateMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  case kUE_DamageOff:
    CElitePirateMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  case kUE_ScreenShake:
    CElitePirateMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  case kUE_BeginAction:
    CElitePirateMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  case kUE_BecomeShootThrough:
    CElitePirateMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  case kUE_EggLay:
    if (mLauncherId2 != kInvalidUniqueId) {
      if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(mLauncherId2)) {
        GameLogicMP1(mgr).DeliverScriptMsg(entity, GetUniqueId(), kSM_Action);
      }
    }
    break;
  case kUE_FadeOut:
    if (mNormalFadeState != kNFS_Two && mFadeIn &&
        GetBodyCtrl()->GetCurrentStateId() != pas::kAS_KnockBack) {
      mNormalFadeState = kNFS_One;
      mSkeletonFadeState = kSFS_FadeIn;
    }
    break;
  case kUE_FadeIn:
    mFadeIn = true;
    break;
  case kUE_ObjectPickUp:
    if (x1031_) {
      x1031_ = false;
      ObjectPickup(mgr);
    }
    break;
  case kUE_ObjectDrop:
    if (CGenericSplineControlGOC* spline =
            CGenericSplineControlGOC::CastToPtr(mgr.ObjectManager().GetComponentById(mDriverId))) {
      spline->SetTime(mgr, 0.f);
      spline->SetDirection(CTimePlaybackManager::kD_Forward);
      spline->Start();
    }
    break;
  default:
    CElitePirateMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  }
}

void COmegaPirateMP1::ObjectPickup(CStateManager& mgr) {
  xef8_.clear();
  xf0c_ = 0;
  ++xf10_;
  switch (xf08_) {
  case 0:
    QueueTrooperPiratesOfOneRandomColor(2, mgr);
    break;
  case 1:
    QueueTrooperPiratesOfOneRandomColor(1, mgr);
    QueueTrooperPiratesOfOneRandomColor(1, mgr);
    break;
  case 2:
    QueueTrooperPiratesOfOneRandomColor(2, mgr);
    QueueTrooperPiratesOfOneRandomColor(1, mgr);
    break;
  case 3:
    QueueTrooperPiratesOfOneRandomColor(1, mgr);
    QueueTrooperPiratesOfOneRandomColor(1, mgr);
    QueueTrooperPiratesOfOneRandomColor(1, mgr);
    break;
  }
  SendScriptMsgs(kSS_Arrived, mgr, kSM_None);
}

void COmegaPirateMP1::QueueTrooperPiratesOfOneRandomColor(uint count, CStateManager& mgr) {
  const int type = Area()->Random().Next() % 4;
  const uint available = 3 - (xef8_.size() + GetNumActiveTrooperPirates());
  const int numToQueue = rstl::min_val(count, available);
  if (GetNumTypesOfActiveAndQueuedTrooperPirates() < 2) {
    for (int i = 0; i < numToQueue; ++i) {
      xef8_.push_back(type);
    }
  } else {
    QueueTrooperPiratesOfActiveType(numToQueue, mgr);
  }
}

bool COmegaPirateMP1::ShouldFire(CStateManager& mgr, float arg) {
  return CElitePirateMP1::ShouldFire(mgr, arg) || ShouldFireLauncher(mgr, mLauncherId2);
}

bool COmegaPirateMP1::ShouldCallForBackup(CStateManager& mgr, float arg) {
  return CElitePirateMP1::ShouldCallForBackup(mgr, arg) &&
         ShouldCallForBackupForLauncher(mgr, arg, mLauncherId2);
}

bool COmegaPirateMP1::ShotAt(CStateManager& mgr, float arg) {
  return CElitePirateMP1::ShotAt(mgr, arg);
}

bool COmegaPirateMP1::AggressionCheck(CStateManager& mgr, float arg) {
  return mLauncherId2 == kInvalidUniqueId && CElitePirateMP1::AggressionCheck(mgr, arg);
}

void COmegaPirateMP1::SetupHealthInfo(CStateManager& mgr) {
  CElitePirateMP1::SetupHealthInfo(mgr);
  SetupHealthInfoForLauncher(mgr, mLauncherId2);
}

void COmegaPirateMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  const bool wasInCover = mCover;
  mAlert = true;
  CElitePirateMP1::Think(dt, mgr);
  const float maxHp = mMaxEnergy;
  if (HealthInfo(mgr)->GetHP() <= 0.2f * maxHp) {
    xf08_ = 3;
  } else if (HealthInfo(mgr)->GetHP() <= 0.7f * maxHp) {
    xf08_ = 2;
  } else if (xf10_ > 4) {
    xf08_ = 1;
  }
  UpdateGrenadeLauncher(mgr, mLauncherId2,
                        rstl::string_l(x1028_ ? skpOmegaLauncher2LCTR : skpGrenadeLauncher2LCTR));
  UpdateInvisibility(mgr, dt);
  UpdateVeinsModel(mgr, dt);
  UpdateVeinsModelGlowEffect(mgr, dt);
  if (mTeleportOutGen.get() != nullptr) {
    mTeleportOutGen->Update(dt, NParticle::TUpdateFlags(1));
  }
  if (mTeleportInGen.get() != nullptr) {
    mTeleportInGen->Update(dt, NParticle::TUpdateFlags(1));
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if ((!mFadeIn || mHeartVisible) &&
      logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay && mTargetable) {
    AddMaterial(kMT_Target, mgr);
    AddMaterial(kMT_Orbit, mgr);
    if (mScaleState == kSS_WaitForTrigger) {
      mCollisionActorMgr2->SetActive(mgr, false);
      mCollisionActorMgr1->SetActive(mgr, false);
      SetArmorCollisionActive(mgr, false);
      SetGrenadeLauncherCollisionActive(mgr, false);
    } else {
      mCollisionActorMgr1->SetActive(mgr, true);
      mCollisionActorMgr2->SetActive(mgr, true);
      if (CEntityMP1* entity = logic.ObjectById(xe90_)) {
        entity->SetActive(false);
      }
      SetArmorCollisionActive(mgr, true);
      SetGrenadeLauncherCollisionActive(mgr, false);
    }
  } else {
    RemoveMaterial(kMT_Target, mgr);
    RemoveMaterial(kMT_Orbit, mgr);
    mCollisionActorMgr1->SetActive(mgr, false);
    if (mFadeIn && mNormalFadeState == kNFS_Zero) {
      mCollisionActorMgr2->SetActive(mgr, true);
      if (CEntityMP1* entity = logic.ObjectById(xe90_)) {
        entity->SetActive(true);
      }
      if (mCollisionActorMgr->GetActive()) {
        if (CCollisionActorMP1* actor =
                TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(x102c_))) {
          actor->SetActive(false);
        }
      }
      SetArmorCollisionActive(mgr, true);
      SetGrenadeLauncherCollisionActive(mgr, true);
    } else {
      mCollisionActorMgr2->SetActive(mgr, false);
      if (CEntityMP1* entity = logic.ObjectById(xe90_)) {
        entity->SetActive(false);
      }
      SetArmorCollisionActive(mgr, false);
      SetGrenadeLauncherCollisionActive(mgr, false);
    }
  }
  UpdateTeleportEffect(mgr, dt);
  mCollisionActorMgr1->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  mCollisionActorMgr2->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  if (CActorMP1* actor = static_cast< CActorMP1* >(logic.ObjectById(xe8c_))) {
    const float hp = HealthInfo(mgr)->GetHP();
    const CHealthInfoMP1* health = actor->HealthInfo(mgr);
    *HealthInfo(mgr) = *health;
    const float damage = hp - HealthInfo(mgr)->GetHP();
    mHpLost += damage;
    mHpLostInPhase += damage;
  }
  if (HealthInfo(mgr)->GetHP() <= 0.f) {
    KillOmegaPirate(mgr);
  } else if (mHpLost > 100.f) {
    mLostAllHp = true;
  } else if (mHpLostInPhase > 20.f) {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCAdditiveReactionCmdMP1(pas::kART_One, 1.f, false));
    mHpLostInPhase = 0.f;
  }
  SpawnNextQueuedTrooperPirate(mgr, dt);
  const CPlayerStateMP1* playerState = logic.GetPlayerState();
  if (mCollisionActorMgr->GetActive() && playerState->GetIsFiringComboBeam() &&
      playerState->GetCurrentBeam() == CPlayerStateMP1::kBI_Wave && mCover) {
    AddMaterial(kMT_Target, mgr);
    logic.GetPlayer()->SetAimTargetId(GetUniqueId());
    const uint count = mScriptPlatforms.size();
    for (uint i = 0; i < count; ++i) {
      if (CActorMP1* platform = static_cast< CActorMP1* >(logic.ObjectById(mScriptPlatforms[i]))) {
        platform->RemoveMaterial(kMT_Target, mgr);
      }
    }
    logic.GetPlayer()->PlayerGun()->AuxWeapon().SetNewTarget(GetUniqueId(), mgr);
  } else if (wasInCover) {
    RemoveMaterial(kMT_Target, mgr);
    const uint count = mScriptPlatforms.size();
    for (uint i = 0; i < count; ++i) {
      if (CActorMP1* platform = static_cast< CActorMP1* >(logic.ObjectById(mScriptPlatforms[i]))) {
        if (mCodeTrigger || mBossPhaseActive) {
          platform->AddMaterial(kMT_Target, mgr);
        }
      }
    }
    if (logic.GetPlayer()->PlayerGun()->AuxWeapon().HasTarget(mgr) == GetUniqueId()) {
      CPlayerMP1& player = *logic.GetPlayer();
      if (player.ValidateOrbitTargetId(player.GetOrbitTargetId(), mgr) == CPlayerMP1::kOVR_OK) {
        logic.GetPlayer()->PlayerGun()->AuxWeapon().SetNewTarget(player.GetOrbitTargetId(), mgr);
      } else {
        logic.GetPlayer()->PlayerGun()->AuxWeapon().SetNewTarget(kInvalidUniqueId, mgr);
      }
    }
  }
  if (CElitePirateGrenadeLauncherMP1* launcher =
          static_cast< CElitePirateGrenadeLauncherMP1* >(logic.ObjectById(GetLauncherId()))) {
    launcher->SetFollowPlayer(mLauncher1FollowPlayer);
  }
  if (CElitePirateGrenadeLauncherMP1* launcher =
          static_cast< CElitePirateGrenadeLauncherMP1* >(logic.ObjectById(mLauncherId2))) {
    launcher->SetFollowPlayer(mLauncher2FollowPlayer);
  }
  if (mDecrement) {
    mDecrement = false;
    if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentAdditiveStateId() ==
        pas::kAS_AdditiveReaction) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_StopReaction));
    }
    ReactToArmorDestroyed(mgr);
  }
  if (xfbc_ >= 2) {
    ObjectPickup(mgr);
    xfbc_ = 0;
  }
  if (mAvoidStaticCollisionTime > 0.f) {
    const CAABox bounds = GetBoundingBox();
    NCollisionMP1::PushActorAwayFromWalls(
        mgr, *this, dt, 0.5f, (bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX()) * 1.6875f,
        100000.f, 8, 0.5f);
    mAvoidStaticCollisionTime = 0.f;
  }
  mAvoidStaticCollisionTime += dt;
}

void COmegaPirateMP1::UpdateInvisibility(CStateManager& mgr, float dt) {
  switch (mNormalFadeState) {
  case kNFS_One: {
    const float duration = 1.25f;
    mNormalAlpha = 1.f - rstl::min_val(duration, mNormalFadeTime) / duration;
    if (mNormalFadeTime > duration) {
      mNormalFadeState = kNFS_Two;
      mNormalFadeTime = 0.f;
      mFadeIn = false;
    }
    mNormalFadeTime += dt;
    mVisible = true;
    break;
  }
  case kNFS_Three: {
    const float duration = 1.f;
    mNormalAlpha = rstl::min_val(duration, mNormalFadeTime) / 1.25f;
    if (mNormalFadeTime > duration) {
      mNormalFadeState = kNFS_Zero;
      mNormalFadeTime = 0.f;
      mTeleportInGen.reset(nullptr);
    }
    mNormalFadeTime += dt;
    mVisible = true;
    break;
  }
  case kNFS_Two:
    mNormalAlpha = 0.f;
    if (mNormalFadeTime > 1.5f && mFadeIn) {
      mNormalFadeState = kNFS_Three;
      mNormalFadeTime = 0.f;
      SpawnTeleportInFX(mgr);
    }
    mNormalFadeTime += dt;
    mVisible = false;
    break;
  default:
    mNormalAlpha = 1.f;
    mVisible = true;
    break;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  float alpha = mNormalAlpha;
  if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
    alpha = 0.f;
    mNormalAlpha = 1.f;
    mVisible = true;
  }
  mColor.SetAlpha(mNormalAlpha);
  if (alpha < 1.f) {
    if (CElitePirateGrenadeLauncherMP1* launcher =
            static_cast< CElitePirateGrenadeLauncherMP1* >(logic.ObjectById(GetLauncherId()))) {
      launcher->SetAlpha(alpha);
      launcher->SetVisible(alpha != 0.f);
    }
    if (CElitePirateGrenadeLauncherMP1* launcher =
            static_cast< CElitePirateGrenadeLauncherMP1* >(logic.ObjectById(mLauncherId2))) {
      launcher->SetAlpha(alpha);
      launcher->SetVisible(alpha != 0.f);
    }
  } else {
    if (CElitePirateGrenadeLauncherMP1* launcher =
            static_cast< CElitePirateGrenadeLauncherMP1* >(logic.ObjectById(GetLauncherId()))) {
      launcher->SetVisible(true);
      launcher->SetAlpha(1.f);
    }
    if (CElitePirateGrenadeLauncherMP1* launcher =
            static_cast< CElitePirateGrenadeLauncherMP1* >(logic.ObjectById(mLauncherId2))) {
      launcher->SetAlpha(1.f);
      launcher->SetVisible(true);
    }
  }
}

void COmegaPirateMP1::UpdateVeinsModel(CStateManager& mgr, float dt) {
  switch (mSkeletonFadeState) {
  case kSFS_FadeOut: {
    const float fadeOutTime = 1.f;
    mSkeletonAlpha = 1.f - rstl::min_val(fadeOutTime, mSkeletonStateTime);
    if (mSkeletonStateTime > fadeOutTime) {
      mSkeletonFadeState = kSFS_None;
      mSkeletonStateTime = 0.f;
    }
    mSkeletonStateTime += dt;
    break;
  }
  case kSFS_FadeIn: {
    const float fadeInTime = 1.f;
    mSkeletonAlpha = rstl::min_val(fadeInTime, mSkeletonStateTime);
    if (mSkeletonStateTime > fadeInTime) {
      mSkeletonFadeState = kSFS_Flash;
      mSkeletonStateTime = 0.f;
    }
    mSkeletonStateTime += dt;
    break;
  }
  case kSFS_Flash:
    mSkeletonAlpha = 1.f;
    if (mSkeletonStateTime > 1.f) {
      mSkeletonFadeState = kSFS_FadeOut;
      mSkeletonStateTime = 0.f;
    }
    mSkeletonStateTime += dt;
    break;
  default:
    mSkeletonAlpha = 0.f;
    break;
  }
}

void COmegaPirateMP1::UpdateVeinsModelGlowEffect(CStateManager& mgr, float dt) {
  switch (mXrayAlphaState) {
  case kXFS_FadeOut:
    mXrayAlpha = 1.f - rstl::min_val(mXrayFadeOutTime, mXrayAlphaStateTime) / mXrayFadeOutTime;
    if (mXrayAlphaStateTime > mXrayFadeOutTime) {
      mXrayAlphaState = kXFS_WaitForTrigger;
      mXrayAlphaStateTime = 0.f;
      x1030_ = false;
    }
    mXrayAlphaStateTime += dt;
    break;
  case kXFS_FadeIn:
    mXrayAlpha = rstl::min_val(mXrayFadeInTime, mXrayAlphaStateTime) / mXrayFadeInTime;
    if (mXrayAlphaStateTime > mXrayFadeInTime) {
      mXrayAlphaState = kXFS_None;
      mXrayAlphaStateTime = 0.f;
    }
    mXrayAlphaStateTime += dt;
    break;
  case kXFS_WaitForTrigger:
    mXrayAlpha = 0.f;
    if (mXrayAlphaStateTime > mXrayFadeTriggerTime && !mXrayFadeInTrigger) {
      mXrayAlphaState = kXFS_FadeIn;
      mXrayAlphaStateTime = 0.f;
    }
    mXrayAlphaStateTime += dt;
    break;
  default:
    mXrayAlpha = 1.f;
    break;
  }
}

void COmegaPirateMP1::SetArmorCollisionActive(CStateManager& mgr, bool active) {
  const uint count = mScriptPlatforms.size();
  for (uint i = 0; i < count; ++i) {
    if (CPhysicsActorMP1* platform =
            static_cast< CPhysicsActorMP1* >(GameLogicMP1(mgr).ObjectById(mScriptPlatforms[i]))) {
      const bool platformActive = active && (mFadeIn || i < mArmorPiecesHealed);
      platform->SetPhysicsActive(mgr, platformActive);
      if (platformActive) {
        platform->RemoveMaterial(kMT_ProjectilePassthrough, mgr);
      } else {
        platform->AddMaterial(kMT_ProjectilePassthrough, mgr);
      }
    }
  }
}

void COmegaPirateMP1::SetGrenadeLauncherCollisionActive(CStateManager& mgr, bool active) {
  CPhysicsActorMP1* launcher1 =
      static_cast< CPhysicsActorMP1* >(GameLogicMP1(mgr).ObjectById(GetLauncherId()));
  CPhysicsActorMP1* launcher2 =
      static_cast< CPhysicsActorMP1* >(GameLogicMP1(mgr).ObjectById(mLauncherId2));
  if (launcher1 != nullptr) {
    launcher1->SetPhysicsActive(mgr, active);
    if (active) {
      launcher1->RemoveMaterial(kMT_ProjectilePassthrough, mgr);
    } else {
      launcher1->AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
  }
  if (launcher2 != nullptr) {
    launcher2->SetPhysicsActive(mgr, active);
    if (active) {
      launcher2->RemoveMaterial(kMT_ProjectilePassthrough, mgr);
    } else {
      launcher2->AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
  }
}

// The game inlines it; the name is a guess.
static inline void SetModelScale(CActorMP1& actor, const CVector3f& scale) {
  CModelDataMP1* const model = actor.ModelData();
  if (!close_enough(scale, model->GetScale(), 0.0001f)) {
    model->SetScale(scale);
  }
}

void COmegaPirateMP1::UpdateTeleportEffect(CStateManager& mgr, float dt) {
  CVector3f scale = GetModelData()->GetScale();
  switch (mScaleState) {
  case kSS_ScaleDownX: {
    const float duration = 0.25f;
    scale.SetX(mInitialScale.GetX() *
               rstl::min_val(1.f - rstl::min_val(duration, mScaleTime) / duration + 0.005f, 1.f));
    if (mScaleTime > duration) {
      mScaleState = kSS_ScaleDownZ;
      mScaleTime = 0.f;
    }
    mScaleTime += dt;
    break;
  }
  case kSS_ScaleDownY: {
    const float duration = 0.25f;
    scale.SetZ(mInitialScale.GetZ() *
               rstl::min_val(1.f - rstl::min_val(duration, mScaleTime) / duration + 0.005f, 1.f));
    if (mScaleTime > duration) {
      mScaleState = kSS_ScaleDownX;
      mScaleTime = 0.f;
    }
    mScaleTime += dt;
    break;
  }
  case kSS_ScaleDownZ: {
    const float duration = 0.25f;
    scale.SetY(mInitialScale.GetY() *
               rstl::min_val(1.f - rstl::min_val(duration, mScaleTime) / duration + 0.005f, 1.f));
    if (mScaleTime > duration) {
      mScaleState = kSS_WaitForTrigger;
      mScaleTime = 0.f;
      mTeleportOutGen.reset(nullptr);
    }
    mScaleTime += dt;
    break;
  }
  case kSS_WaitForTrigger:
    if (mScaleTime > 0.1f && mScaleUpTrigger) {
      mScaleState = kSS_ScaleUpZ;
      mScaleTime = 0.f;
      SpawnTeleportInFX(mgr);
    }
    mScaleTime += dt;
    break;
  case kSS_ScaleUpX: {
    const float duration = 0.25f;
    scale.SetX(mInitialScale.GetX() *
               rstl::min_val(rstl::min_val(duration, mScaleTime) / duration + 0.005f, 1.f));
    if (mScaleTime > duration) {
      mScaleState = kSS_ScaleUpY;
      mScaleTime = 0.f;
    }
    mScaleTime += dt;
    break;
  }
  case kSS_ScaleUpY: {
    const float duration = 0.25f;
    scale.SetZ(mInitialScale.GetZ() *
               rstl::min_val(rstl::min_val(duration, mScaleTime) / duration + 0.005f, 1.f));
    if (mScaleTime > duration) {
      mScaleState = kSS_None;
      mScaleTime = 0.f;
      mTeleportInGen.reset(nullptr);
    }
    mScaleTime += dt;
    break;
  }
  case kSS_ScaleUpZ: {
    const float duration = 0.25f;
    scale.SetY(mInitialScale.GetY() *
               rstl::min_val(rstl::min_val(duration, mScaleTime) / duration + 0.005f, 1.f));
    if (mScaleTime > duration) {
      mScaleState = kSS_ScaleUpX;
      mScaleTime = 0.f;
    }
    mScaleTime += dt;
    break;
  }
  case kSS_None:
  default:
    return;
  }
  CActorMP1* launcher1 = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(GetLauncherId()));
  CActorMP1* launcher2 = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(mLauncherId2));
  SetModelScale(*this, scale);
  if (launcher1 != nullptr) {
    SetModelScale(*launcher1, scale);
  }
  if (launcher2 != nullptr) {
    SetModelScale(*launcher2, scale);
  }
  const uint numPlatforms = mScriptPlatforms.size();
  for (uint i = 0; i < numPlatforms; ++i) {
    if (CActorMP1* platform =
            static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(mScriptPlatforms[i]))) {
      SetModelScale(*platform, scale);
    }
  }
}

void COmegaPirateMP1::SpawnNextQueuedTrooperPirate(CStateManager& mgr, float dt) {
  if (static_cast< int >(xf0c_) < xef8_.size()) {
    if (xef0_ <= 0.f) {
      switch (static_cast< int >(xef8_[xf0c_++])) {
      case 1:
        SendScriptMsgs(kSS_Open, mgr, kSM_None);
        ++xfe0_[1];
        break;
      case 2:
        SendScriptMsgs(kSS_CloseIn, mgr, kSM_None);
        ++xfe0_[2];
        break;
      case 0:
        SendScriptMsgs(kSS_Closed, mgr, kSM_None);
        ++xfe0_[0];
        break;
      case 3:
        SendScriptMsgs(kSS_Modify, mgr, kSM_None);
        ++xfe0_[3];
        break;
      }
      xef0_ = 1.5f;
    }
    xef0_ -= dt;
  }
}

void COmegaPirateMP1::ActivateGrenadeLauncher(CStateManager& mgr, bool val) {
  CElitePirateMP1::ActivateGrenadeLauncher(mgr, val);
  ActivateGrenadeLauncherById(mgr, val, mLauncherId2);
}

bool COmegaPirateMP1::AllowKnockBack(const CDamageInfoMP1& info) const {
  if (mArmorPiecesDestroyed < 4 && mNormalFadeState == kNFS_Zero) {
    return CElitePirateMP1::AllowKnockBack(info);
  }
  return false;
}

void COmegaPirateMP1::SetCanGrenadeLauncherTrackPlayer(CStateManager& mgr, bool canTrack) {
  CElitePirateMP1::SetCanGrenadeLauncherTrackPlayer(mgr, canTrack);
  SetCanGrenadeLauncherTrackPlayerById(mgr, canTrack, mLauncherId2);
}

int COmegaPirateMP1::GetGrenadeLauncherKnockBackSeverity() const {
  if (mArmorPiecesDestroyed == 4) {
    return 5;
  }
  return CElitePirateMP1::GetGrenadeLauncherKnockBackSeverity();
}

void COmegaPirateMP1::SpawnTeleportInFX(CStateManager& mgr) {
  CEntityGOC* const entity = GetOwnerGOC()->EntityGOC();
  mTeleportInGen.reset(NParticleUtilsMP1::elementgen_build(
      entity->GetArea()->GetSceneProxy(), mTeleportInDesc,
      NParticleUtilsMP1::build_params(mgr, *entity->GetArea(), entity, mExternalDataHelper.mData)));
  NParticleUtilsMP1::elementgen_set_translation(*mTeleportInGen, GetTeleportFxPosition());
}

void COmegaPirateMP1::SpawnTeleportOutFX(CStateManager& mgr) {
  CEntityGOC* const entity = GetOwnerGOC()->EntityGOC();
  mTeleportOutGen.reset(NParticleUtilsMP1::elementgen_build(
      entity->GetArea()->GetSceneProxy(), mTeleportOutDesc,
      NParticleUtilsMP1::build_params(mgr, *entity->GetArea(), entity, mExternalDataHelper.mData)));
  NParticleUtilsMP1::elementgen_set_translation(*mTeleportOutGen, GetTeleportFxPosition());
}

void COmegaPirateMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CElitePirateMP1::PreRender(mgr, frustum);
  if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
    const float color = 1.f - mXrayAlpha;
    SetModelFlags((x1030_ ? CModelFlagsMPT::ColorModulate(CColor4f(color, color, color, 1.f))
                          : CModelFlagsMPT::Normal())
                      .DepthCompareUpdate(true, true));
  }
}

void COmegaPirateMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const bool thermal = logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal;
  const bool xray = logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay;
  if (!thermal) {
    if (mTeleportOutGen.get() != nullptr) {
      NParticleUtilsMP1::render_particle(mgr, *logic.RenderCommandState(), *mTeleportOutGen, 1.f);
    }
    if (mTeleportInGen.get() != nullptr && (xray || mNormalFadeState != kNFS_Two)) {
      NParticleUtilsMP1::render_particle(mgr, *logic.RenderCommandState(), *mTeleportInGen, 1.f);
    }
  }
  const CVector3f& scale = GetModelData()->GetScale();
  if (scale[scale.GetLargestMagnitudeDim()] < 0.05f) {
    return;
  }
  const CTransform4f xf =
      GetTransform() * CTransform4f::Scale(reinterpret_cast< const CScale3f& >(GetModelData()->GetScale()));
  if (!xray && mSkeletonAlpha > 0.f) {
    if (CSkinnedModelSceneNodeProxyMP1* proxy =
            GetAnimationData()->PickRenderProxy(mSkeletonModelId)) {
      if (mSkeletonAlpha < 0.99999f) {
        const CModelFlagsMPT flags =
            CModelFlagsMPT::AlphaBlended(mSkeletonAlpha).DepthCompareUpdate(true, true);
        proxy->RenderState().mOverrides |= CModelRenderState::kOM_UnsortedDepthFirst;
        proxy->QueueRenderDefault_Sorted(*logic.RenderCommandState(), flags);
      } else {
        const CModelFlagsMPT flags = CModelFlagsMPT::Normal().DepthCompareUpdate(true, true);
        proxy->QueueRenderDefault_Unsorted(*logic.RenderCommandState(), flags);
      }
    }
  }
  if (mVisible) {
    CPatternedMP1::Render(mgr);
    if (xray) {
      if (CSkinnedModelSceneNodeProxyMP1* proxy =
              GetAnimationData()->PickRenderProxy(CAnimDataMP1::EWhichModel(0))) {
        proxy->SetTransform(xf);
      }
    }
  }
}

CVector3f COmegaPirateMP1::GetFloorPosition(const CVector3f& pos, CStateManager& mgr) {
  const CRayCastResultMP1 result =
      NCollisionMP1::RayStaticIntersection(mgr, pos, CVector3f::skDownVector, 30.f, skSolidFilter);
  return result.IsValid() ? result.GetPoint() : pos;
}

void COmegaPirateMP1::TeleportToPhazonPool(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f playerPos = logic.GetPlayer()->GetTranslation();
  uint waypointIdx = 0;
  float maxDist = 0.f;
  CVector3f pos = CVector3f::skZeroVector;
  const uint count = mScriptWaypointPlatforms.size();
  for (uint i = 0; i < count; ++i) {
    if (const CScriptWaypointMP1* const waypoint = TCastToConstPtr< CScriptWaypointMP1 >(
            logic.GetObjectById(mScriptWaypointPlatforms[i].first))) {
      const CVector3f waypointPos = waypoint->GetTranslation();
      const float dist = (playerPos - waypointPos).Magnitude();
      if (dist > maxDist && waypoint->GetUniqueId() != mLastWaypointId) {
        waypointIdx = i;
        maxDist = dist;
        pos = waypointPos;
      }
    }
  }
  SetTranslation(GetFloorPosition(pos, mgr));
  mLastWaypointId = mScriptWaypointPlatforms[waypointIdx].first;
  if (CScriptWaypointMP1* waypoint = TCastToPtr< CScriptWaypointMP1 >(
          logic.ObjectById(mScriptWaypointPlatforms[waypointIdx].first))) {
    waypoint->SendScriptMsgs(kSS_Arrived, mgr, kSM_None);
  }
  const CVector3f selfPos = GetTranslation();
  const CVector2f dir =
      CVector2f(playerPos.GetX() - selfPos.GetX(), playerPos.GetZ() - selfPos.GetZ())
          .AsNormalized();
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector2f forward = CVector2f(front.GetX(), front.GetZ()).AsNormalized();
  const CQuaternion rotation = CQuaternion::ShortestRotationArc(
      CVector3f(forward.GetX(), 0.f, forward.GetY()), CVector3f(dir.GetX(), 0.f, dir.GetY()));
  const CMatrix3f matrix = GetTransform().BuildMatrix3f() * rotation.BuildTransform();
  SetTransform(CTransform4f(matrix, GetTranslation()));
}

bool COmegaPirateMP1::CoverBlown(CStateManager& mgr, float p2) {
  if (mLostAllHp) {
    mLostAllHp = false;
    mHpLost = 0.f;
    return true;
  }
  return false;
}

bool COmegaPirateMP1::HearPlayer(CStateManager& mgr, float p2) { return mHearPlayer; }

bool COmegaPirateMP1::CodeTrigger(CStateManager& mgr, float p2) { return mCodeTrigger; }

void COmegaPirateMP1::Shuffle(CStateManager& mgr, EStateMsg p2, float p3) {}

void COmegaPirateMP1::Skid(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Forward, pas::kStep_Normal));
      }
      break;
    case kState_One:
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mState = kState_Over;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void COmegaPirateMP1::Suck(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    mXrayAlphaState = kXFS_FadeOut;
    mXrayFadeInTrigger = true;
    x1031_ = true;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_Normal));
        BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
      }
      break;
    case kState_One:
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mState =
            GetBodyCtrl()->GetCurrentStateId() == pas::kAS_KnockBack ? kState_Zero : kState_Over;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate: {
    const uint count = mScriptPlatforms.size();
    for (uint i = 0; i < count; ++i) {
      if (CScriptPlatformMP1* platform = static_cast< CScriptPlatformMP1* >(
              GameLogicMP1(mgr).ObjectById(mScriptPlatforms[i]))) {
        platform->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneVulnerability);
        platform->RemoveMaterial(kMT_Orbit, mgr);
        platform->RemoveMaterial(kMT_Target, mgr);
        platform->SetXrayDrawFlags(true);
        platform->SetModelFlags(CModelFlagsMPT::AlphaBlended(0.f).DepthCompareUpdate(true, true));
      }
    }
    mArmorPieceHealTime = 0.f;
    mHealTime = 2.5f;
    mArmorPiecesHealed = 0;
    break;
  }
  }
}

void COmegaPirateMP1::Explode(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    mScaleUpTrigger = false;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Forward, pas::kStep_Dodge));
      }
      break;
    case kState_One:
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mState = kState_Over;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(mLocomotionType);
    break;
  }
}

void COmegaPirateMP1::Growth(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mScaleState = kSS_ScaleDownY;
    mScaleUpTrigger = false;
    RemoveMaterial(kMT_RadarObject, mgr);
    RemoveMaterial(kMT_Scannable, mgr);
    mExit1Sent = false;
    mExit2Sent = false;
    SpawnTeleportOutFX(mgr);
    ProcessSoundEvent(NMP1AudioSounds::SFXopr_b_teleport_00_oneshot, 0, 1.f, 0, 0.1f, 1000.f, 20,
                      127, CVector3f::skZeroVector, GetAudioEmitterTransform().GetTranslation(),
                      GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr, kTU_No);
    break;
  case kStateMsg_Update:
    if (xfbc_ == 0) {
      if (GetStateMachineTime() > 0.3f * mStateTime && !mExit1Sent) {
        SendScriptMsgs(kSS_Exited, mgr, kSM_None);
        mExit1Sent = true;
      }
      if (GetStateMachineTime() > 0.6f * mStateTime && !mExit2Sent) {
        SendScriptMsgs(kSS_Exited, mgr, kSM_None);
        mExit2Sent = true;
      }
    } else if (GetStateMachineTime() > 0.5f * mStateTime && !mExit1Sent) {
      SendScriptMsgs(kSS_Exited, mgr, kSM_None);
      mExit1Sent = true;
    }
    UpdateArmorVisibility(mgr, p3);
    break;
  case kStateMsg_Deactivate:
    TeleportToPhazonPool(mgr);
    mScaleUpTrigger = true;
    AddMaterial(kMT_RadarObject, mgr);
    ProcessSoundEvent(NMP1AudioSounds::SFXopr_b_teleport_01_oneshot, 0, 1.f, 0, 0.1f, 1000.f, 20,
                      127, CVector3f::skZeroVector, GetAudioEmitterTransform().GetTranslation(),
                      GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr, kTU_No);
    break;
  }
}

void COmegaPirateMP1::UpdateArmorVisibility(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const uint count = mScriptPlatforms.size();
  for (uint i = 0; i < count; ++i) {
    if (CActorMP1* platform = static_cast< CActorMP1* >(logic.ObjectById(mScriptPlatforms[i]))) {
      if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
        if (i < mArmorPiecesHealed) {
          if (mNormalFadeState == kNFS_Two) {
            platform->SetModelFlags(
                CModelFlagsMPT::AlphaBlended(1.f).DepthCompareUpdate(true, true));
          } else {
            platform->SetModelFlags(
                CModelFlagsMPT::Normal().SetWriteZBufferBeforeRender(true, false));
          }
        } else if (i == mArmorPiecesHealed && mHealTime >= 2.5f) {
          if (!mArmorPieceActivated) {
            SendScriptMsgs(kSS_Entered, mgr, kSM_None);
            mArmorPieceActivated = true;
          }
          platform->SetModelFlags(
              CModelFlagsMPT::AlphaBlended(rstl::min_val(1.f, mArmorPieceHealTime))
                  .DepthCompareUpdate(true, true));
        }
      } else if (mNormalFadeState != kNFS_Zero) {
        platform->SetModelFlags(CModelFlagsMPT::AlphaBlended(mNormalAlpha)
                                    .DepthCompareUpdate(true, true)
                                    .SetWriteZBufferBeforeRender(true, false));
      }
    }
  }
  if (mArmorPiecesHealed < 4 && mScaleState == kSS_None && mHealTime >= 2.5f) {
    if (mArmorPieceHealTime > 1.f) {
      ++mArmorPiecesHealed;
      mArmorPieceHealTime = 0.f;
      mHealTime = 0.f;
      mArmorPieceActivated = false;
    }
    mArmorPieceHealTime += dt;
  }
}

void COmegaPirateMP1::Dizzy(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mTargetable = true;
    break;
  case kStateMsg_Update:
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopReactionCmdMP1(pas::kRT_Two));
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    break;
  }
}

void COmegaPirateMP1::Faint(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopReactionCmdMP1(pas::kRT_Zero));
    mTargetable = true;
    mHeartVisible = true;
    if (mXrayAlphaState == kXFS_WaitForTrigger) {
      mXrayFadeOutTime = 0.333f;
    }
    const uint count = mScriptPlatforms.size();
    for (uint i = 0; i < count; ++i) {
      if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(mScriptPlatforms[i])) {
        entity->SetActive(true);
      }
    }
    break;
  }
  case kStateMsg_Update:
    UpdateArmorVisibility(mgr, dt);
    mHealTime += dt;
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopReactionCmdMP1(pas::kRT_Zero));
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    break;
  }
}

void COmegaPirateMP1::DoubleSnap(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
    SetShotAt(false, mgr);
    mState = kState_Zero;
    mTargetable = false;
    mHeartVisible = false;
    mXrayFadeInTrigger = false;
    mXrayFadeOutTime = 3.f;
    mArmorPiecesDestroyed = 0;
    if (CGenericSplineControlGOC* spline =
            CGenericSplineControlGOC::CastToPtr(mgr.ObjectManager().GetComponentById(mDriverId))) {
      spline->SetTime(mgr, static_cast< const SLdrGenericSplineControl& >(spline->GetProperties())
                               .mSpline.GetMaxTime());
      spline->SetDirection(CTimePlaybackManager::kD_Backward);
      spline->Start();
    }
    mStateTime = 17.f;
    AddMaterial(kMT_Scannable, mgr);
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_BreakDodge));
      }
      break;
    case kState_One:
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mState = kState_Over;
      }
      break;
    }
    UpdateArmorVisibility(mgr, p3);
    break;
  case kStateMsg_Deactivate: {
    const uint count = mScriptPlatforms.size();
    for (uint i = 0; i < count; ++i) {
      if (CScriptPlatformMP1* platform = static_cast< CScriptPlatformMP1* >(
              GameLogicMP1(mgr).ObjectById(mScriptPlatforms[i]))) {
        platform->SetActive(true);
        platform->SetDamageVulnerability(mPlatformVuln);
        platform->AddMaterial(kMT_Orbit, mgr);
        platform->AddMaterial(kMT_Target, mgr);
        platform->SetXrayDrawFlags(false);
        platform->SetModelFlags(CModelFlagsMPT::Normal().SetWriteZBufferBeforeRender(true, false));
      }
    }
    if (CElitePirateGrenadeLauncherMP1* launcher = static_cast< CElitePirateGrenadeLauncherMP1* >(
            GameLogicMP1(mgr).ObjectById(GetLauncherId()))) {
      launcher->SetFollowPlayer(true);
    }
    if (CElitePirateGrenadeLauncherMP1* launcher = static_cast< CElitePirateGrenadeLauncherMP1* >(
            GameLogicMP1(mgr).ObjectById(mLauncherId2))) {
      launcher->SetFollowPlayer(true);
    }
    break;
  }
  }
}

void COmegaPirateMP1::Retreat(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    SetShotAt(false, mgr);
    mState = kState_Zero;
    SendScriptMsgs(kSS_Inside, mgr, kSM_None);
    mScaleUpTrigger = false;
    mTargetable = false;
    mHeartVisible = false;
    mHpLost = 0.f;
    mHpLostInPhase = 0.f;
    mStateTime = 5.f;
    ++xfbc_;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Forward, pas::kStep_BreakDodge));
      }
      break;
    case kState_One:
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mState = kState_Over;
      }
      break;
    }
    UpdateArmorVisibility(mgr, p3);
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void COmegaPirateMP1::JumpBack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    SetShotAt(false, mgr);
    mState = kState_Two;
    mLauncher1FollowPlayer = false;
    mLauncher2FollowPlayer = false;
    xfbc_ = 0;
    mLocomotionType = BodyCtrl()->GetLocomotionType();
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal5);
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCKnockBackCmdMP1(GetTransform().GetColumn(2), pas::kS_Five, true));
    const uint count = mScriptPlatforms.size();
    for (uint i = 0; i < count; ++i) {
      if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(mScriptPlatforms[i])) {
        entity->SetActive(false);
      }
    }
    break;
  }
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_KnockBack) {
        mState = kState_Over;
      }
      break;
    case kState_One:
      return;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void COmegaPirateMP1::WallDetach(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mState = kState_Two;
        BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Left, pas::kStep_Dodge));
      }
      break;
    case kState_One:
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mState = kState_Over;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    logic.SetEnergyBarActorInfo(GetUniqueId(), mMaxEnergy, CStateManagerGameLogicMP1::EBossType(3),
                                true);
    mBossPhaseActive = 1;
    const uint count = mScriptPlatforms.size();
    for (uint i = 0; i < count; ++i) {
      CActorMP1* platform = static_cast< CActorMP1* >(logic.ObjectById(mScriptPlatforms[i]));
#ifdef REPRIMED
      // The game crashes here when the room goes while this state is on (left during his first scene): the platforms
      // are deleted before him.
      if (platform == nullptr) {
        continue;
      }
#endif
      if ((mCodeTrigger || mBossPhaseActive) && !mHeartVisible) {
        platform->AddMaterial(kMT_Target, kMT_Orbit, mgr);
      }
    }
    break;
  }
  }
}

void COmegaPirateMP1::WallHang(CStateManager& mgr, EStateMsg p2, float p3) {}

void COmegaPirateMP1::ReactToArmorDestroyed(CStateManager& mgr) {
  mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("JumpBack"));
}

void COmegaPirateMP1::AddOmegaPirateSphereCollisionList(
    const CPatternedCollisionUtilsMP1::SSphereJointInfo* joints, int count,
    rstl::vector< SJointCollisionDescriptionMP1 >& list) const {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId seg = animData.GetLocatorSegId(rstl::string_l(joints[i].name));
    if (seg.IsValid() == false) {
      continue;
    }
    const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
        seg, joints[i].radius, rstl::string_l(joints[i].name), 0.001f);
    list.push_back(desc);
  }
}

void COmegaPirateMP1::SetOmegaPirateCrystalCollisionMaterialProperties(
    rstl::single_ptr< CCollisionActorManagerMP1, rstl::single_ptr_details::default_traits >& actors,
    CStateManager& mgr) const {
  for (uint i = 0; i < actors->GetNumCollisionActors(); ++i) {
    const TUniqueId uid = actors->GetCollisionDescFromIndex(i).mActorId;
    CCollisionActorMP1* actor =
        static_cast< CCollisionActorMP1* >(GameLogicMP1(mgr).ObjectById(uid));
    if (actor != nullptr) {
      actor->AddMaterial(kMT_ScanPassthrough, mgr);
      actor->AddMaterial(kMT_CameraPassthrough, mgr);
      actor->AddMaterial(kMT_AIJoint, mgr);
      actor->AddMaterial(kMT_Immovable, mgr);
      const CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
      CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
      CMaterialListMP1 actorInclude = actor->GetMaterialFilter().GetIncludeList();
      const CMaterialListMP1 actorExclude = actor->GetMaterialFilter().GetExcludeList();
      exclude.Add(kMT_Platform);
      actor->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                        include.Union(actorInclude), exclude.Union(actorExclude)));
      actor->RemoveMaterial(kMT_ProjectilePassthrough, mgr);
    }
  }
}

void COmegaPirateMP1::AddOBBCollisionList(
    const CPatternedCollisionUtilsMP1::SOBBoxJointInfo* joints, int count,
    rstl::vector< SJointCollisionDescriptionMP1 >& list) const {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId from = animData.GetLocatorSegId(rstl::string_l(joints[i].from));
    const CSegId to = animData.GetLocatorSegId(rstl::string_l(joints[i].to));
    if (from.IsValid() == false || to.IsValid() == false) {
      continue;
    }
    const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::OBBAutoSizeCollision(
        from, to, CVector3f(joints[i].x, joints[i].z, joints[i].y),
        SJointCollisionDescriptionMP1::kOT_One,
        rstl::string_l("Omega_Pirate_OBB_") + CStringExtras::CreateFromInteger(i), 0.001f);
    list.push_back(desc);
  }
}

void COmegaPirateMP1::SetOmegaPirateOBBCollisionMaterialProperties(
    rstl::single_ptr< CCollisionActorManagerMP1, rstl::single_ptr_details::default_traits >& actors,
    CStateManager& mgr) const {
  for (uint i = 0; i < actors->GetNumCollisionActors(); ++i) {
    const TUniqueId uid = actors->GetCollisionDescFromIndex(i).mActorId;
    CCollisionActorMP1* actor =
        static_cast< CCollisionActorMP1* >(GameLogicMP1(mgr).ObjectById(uid));
    if (actor != nullptr) {
      actor->AddMaterial(kMT_ScanPassthrough, mgr);
      actor->AddMaterial(kMT_CameraPassthrough, mgr);
      actor->AddMaterial(kMT_AIJoint, mgr);
      actor->AddMaterial(kMT_Immovable, mgr);
      const CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
      CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
      CMaterialListMP1 actorInclude = actor->GetMaterialFilter().GetIncludeList();
      const CMaterialListMP1 actorExclude = actor->GetMaterialFilter().GetExcludeList();
      actorInclude.Add(kMT_Player);
      exclude.Remove(kMT_Player);
      exclude.Add(kMT_Platform);
      actor->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                        include.Union(actorInclude), exclude.Union(actorExclude)));
      actor->RemoveMaterial(kMT_ProjectilePassthrough, mgr);
      actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneRicochetVulnerability);
    }
  }
}

uint COmegaPirateMP1::GetNumActiveTrooperPirates() const {
  uint count = 0;
  for (uint i = 0; i < 4; ++i) {
    count += xfe0_[i];
  }
  return count;
}

uint COmegaPirateMP1::GetNumTypesOfActiveAndQueuedTrooperPirates() const {
  const uint numQueued = xef8_.size();
  rstl::vector< uchar > queued(4, static_cast< uchar >(0));
  for (uint i = 0; i < numQueued;) {
    ++queued[xef8_[i++]];
  }
  int count = 0;
  for (uint i = 0; i < 4; ++i) {
    if (xfe0_[i] != 0 || queued[i] != 0) {
      ++count;
    }
  }
  return count;
}

void COmegaPirateMP1::QueueTrooperPiratesOfActiveType(uint count, CStateManager& mgr) {
  rstl::vector< uchar > activeTypes;
  activeTypes.reserve(4);
  uint numEntries = xef8_.size();
  rstl::vector< uchar > queued(4, static_cast< uchar >(0));
  for (uint i = 0; i < numEntries;) {
    ++queued[xef8_[i++]];
  }
  for (uint i = 0; i < 4; ++i) {
    if (xfe0_[i] != 0 || queued[i] != 0) {
      activeTypes.push_back(i);
    }
  }
  numEntries = activeTypes.size();
  if (static_cast< int >(numEntries) > 0) {
    const uint type = activeTypes[Area()->Random().Next() % numEntries];
    const uint available = 3 - (xef8_.size() + GetNumActiveTrooperPirates());
    const int numToQueue = rstl::min_val(count, available);
    for (int i = 0; i < numToQueue; ++i) {
      xef8_.push_back(type);
    }
  } else {
    QueueTrooperPiratesOfOneRandomColor(count, mgr);
  }
}

void COmegaPirateMP1::Run(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mCachedSpeed = mSpeed;
    mSpeed = 1.4f * mCachedSpeed;
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_KnockBack) {
      mSpeed = mCachedSpeed;
    } else if (mCachedSpeed == mSpeed) {
      mSpeed = 1.4f * mCachedSpeed;
    }
    break;
  case kStateMsg_Deactivate:
    mSpeed = mCachedSpeed;
    break;
  }
  CElitePirateMP1::Run(mgr, msg, dt);
}

void COmegaPirateMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mCachedSpeed = mSpeed;
    mSpeed = 1.4f * mCachedSpeed;
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_KnockBack) {
      mSpeed = mCachedSpeed;
    } else if (mCachedSpeed == mSpeed) {
      mSpeed = 1.4f * mCachedSpeed;
    }
    break;
  case kStateMsg_Deactivate:
    mSpeed = mCachedSpeed;
    break;
  }
  CElitePirateMP1::PathFind(mgr, msg, dt);
}

void COmegaPirateMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mCachedSpeed = mSpeed;
    mSpeed = 1.4f * mCachedSpeed;
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_KnockBack) {
      mSpeed = mCachedSpeed;
    } else if (mCachedSpeed == mSpeed) {
      mSpeed = 1.4f * mCachedSpeed;
    }
    break;
  case kStateMsg_Deactivate:
    mSpeed = mCachedSpeed;
    break;
  }
  CElitePirateMP1::TargetPatrol(mgr, msg, dt);
}

void COmegaPirateMP1::Cover(CStateManager& mgr, EStateMsg msg, float dt) {
  CElitePirateMP1::Cover(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate:
    mCachedSpeed = mSpeed;
    mCover = true;
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    mCover = false;
    break;
  }
}

void COmegaPirateMP1::Enraged(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Taunt) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_Zero));
      }
      break;
    case kState_One:
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Taunt) {
        mState = kState_Over;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mLauncher1FollowPlayer = true;
    mLauncher2FollowPlayer = true;
    break;
  }
}

CShockWaveInfoMP1 COmegaPirateMP1::GetShockWaveInfo() const {
  return CShockWaveInfoMP1(mData.GetShockwaveParticleDescId(), mData.GetShockwaveDamageInfo(),
                           24.78255f, mData.GetShockwaveElectricDescId(),
                           mData.GetShockwaveElectric2DescId());
}

void COmegaPirateMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mMakingBigStrike = true;
    mDamageDur = 1.f;
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    mMakingBigStrike = false;
    mDamageDur = 0.f;
    break;
  }
  CElitePirateMP1::Attack(mgr, msg, dt);
}

bool COmegaPirateMP1::ShouldMove(CStateManager& mgr, float p2) {
  return GetStateMachineTime() > mStateTime;
}

bool COmegaPirateMP1::Landed(CStateManager& mgr, float p2) { return mArmorPiecesHealed >= 4; }

CVector3f COmegaPirateMP1::GetTeleportFxPosition() const {
  const CTransform4f locator = GetLocatorTransform(rstl::string_l("lockon_target_LCTR"));
  return GetTransform() * CVector3f::ByElementMultiply(locator.GetTranslation(),
                                                       GetOwnerGOC()->EntityGOC()->GetAreaScale());
}

bool COmegaPirateMP1::IsElitePirate() const { return false; }

void COmegaPirateMP1::SetShieldActive(CStateManager& mgr, bool active) {
  CElitePirateMP1::SetShieldActive(mgr, active);
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(x102c_))) {
    actor->SetActive(!active);
  }
}

bool COmegaPirateMP1::IsUsingBaseCollisionActors() const { return false; }
