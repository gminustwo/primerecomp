#include "MetroidPrime/Enemies/CSeedlingMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionManagerMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

const char* const CSeedlingMP1::skSpikeLocators[12] = {
    "A_spike1_LCTR_SDK", "A_spike2_LCTR_SDK", "A_spike3_LCTR_SDK", "A_spike4_LCTR_SDK",
    "A_spike5_LCTR_SDK", "A_spike6_LCTR_SDK", "B_spike1_LCTR_SDK", "B_spike2_LCTR_SDK",
    "B_spike3_LCTR_SDK", "B_spike4_LCTR_SDK", "B_spike5_LCTR_SDK", "B_spike6_LCTR_SDK",
};

static const CIncludeExcludeCollisionFilterMP1
    skPassEverything(CMaterialFilterMP1::skPassEverything);

CSeedlingMP1::CSeedlingMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                           const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                           const CActorParametersMP1& actParms, const CObjectId& needleModel,
                           const CObjectId& weaponId, const CDamageInfoMP1& projectileDamage,
                           const CDamageInfoMP1& deathDamage, float advanceWpRadius,
                           float alignAngVel, float collisionCloseMargin,
                           float playerObstructionMinDist)
: CWallCrawlerMP1(kPA_Seedling, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_Zero,
                  CBodyStateInfoMP1::kBT_WallWalker, actParms, CKnockBackMgrMP1::kCS_Small,
                  collisionCloseMargin, alignAngVel, advanceWpRadius, playerObstructionMinDist,
                  kWT_Seedling, false, 1.f, 0.f)
, mSearchPath(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mBodySet(CPatternedCollisionManagerMP1::kNoSet)
, mSpikeModel(needleModel)
, mProjectileInfo(weaponId, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), projectileDamage)
, mDeathDamage(deathDamage)
, mModelBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))
, mAttackCoolOff(0.f)
, mPrevObj(kInvalidUniqueId)
, mRenderOnlyClusterA(true)
, mCurNeedleCluster(false) {
  mProjectileInfo.Token().Lock();
  SetDrawShadow(false);
  EnableDualRenderMode();
}

CSeedlingMP1::~CSeedlingMP1() {}

void* CSeedlingMP1::TypesMatch(int type) const {
  if (type == kTI_CSeedlingMP1) {
    return const_cast< CSeedlingMP1* >(this);
  }
  return CWallCrawlerMP1::TypesMatch(type);
}

void CSeedlingMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);

  switch (msg) {
  case kSM_Activate: {
    mDisableMove = false;
    const TUniqueId id = GetConnectedObject(mgr, kSS_Patrol, kSM_Follow);
    if (id != kInvalidUniqueId) {
      mDestObj = id;
    }
    break;
  }
  case kSM_Registered:
    BodyCtrl()->Activate(mgr);
    mModelBounds = GetModelData()->GetBounds();
    CreateSpikeRenderProxies(12);
    break;
  case kSM_Deleted:
    mSpikes.clear();
    break;
  case kSM_InitializedInArea: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area.get() != nullptr) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mSearchPath.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    SetupCollisionManager(mgr);
    break;
  }
  case kSM_SuspendedMove:
    CollisionManager().ProcessAIUpdateDisabled(mgr);
    break;
  }
}

void CSeedlingMP1::Render(const CStateManager& mgr) const {
  if (IsAlive() && mSpikeModel != CObjectId::Invalid()) {
    const CTransform4f scale = CTransform4f::Scale(GetModelData()->GetScale());
    const int start = mRenderOnlyClusterA ? 0 : mCurNeedleCluster ? 6 : 0;
    const int max = mRenderOnlyClusterA ? 12 : 6;

    for (int i = 0; i < max; ++i) {
      const CTransform4f lctrXf = GetLctrTransform(rstl::string_l(skSpikeLocators[i + start]));
      mSpikes[i]->SetTransform(lctrXf * scale);
      mSpikes[i]->QueueRenderDefault_Unsorted(*GameLogicMP1(mgr).RenderCommandState(),
                                              CModelFlagsMPT::Normal());
    }
  }
  CWallCrawlerMP1::Render(mgr);
}

void CSeedlingMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  ++mThinkCounter;
  mPlayerObstructed = false;

  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = gameLogic.AreaGameLogic(GetAreaId());
  if (area->GetOcclusionState() != NGameAreaMP1::kOS_Visible) {
    mPlayerObstructed = true;
  }

  if (!mPlayerObstructed) {
    const CVector3f playerPos = gameLogic.GetPlayer()->GetTranslation();
    const float distance = (playerPos - GetTranslation()).Magnitude();
    if (distance > mPlayerObstructionMinDist) {
      const CRayCastResultMP1 result = gameLogic.RayStaticIntersection(
          playerPos, (GetTranslation() - playerPos).AsNormalized(), distance, skPassEverything);
      if (result.IsValid()) {
        mPlayerObstructed = true;
      }
    }
  }

  if (mPlayerObstructed) {
    CollisionManager().ProcessAIUpdateDisabled(mgr);
    SetPhysicsActive(mgr, false);
  } else {
    SetPhysicsActive(mgr, !mAlignToFloor);
    CWallCrawlerMP1::Think(dt, mgr);
    if (!mDisableMove && close_enough(GetBodyCtrl()->GetPercentageFrozen(), 0.f) && mAlignToFloor) {
      const float radius = GetColSphere().GetSphere().GetRadius();
      const CVector3f position = GetTranslation();
      AlignToFloor(mgr, radius, position + 2.f * (GetVelocityWR(mgr) * dt), dt);
    }

    if (mAttackCoolOff > 0.f) {
      mAttackCoolOff -= dt;
    }
  }
}

void CSeedlingMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mAlignToFloor = true;
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    mHasAlignSurface = false;
    SetPhysicsActive(mgr, false);
    const TUniqueId id =
        (mPrevObj != kInvalidUniqueId ? mPrevObj : GetConnectedObject(mgr, kSS_Patrol, kSM_Follow));
    if (id != kInvalidUniqueId) {
      mDestObj = id;
    }
  } break;
  case kStateMsg_Update: {
    UpdateWPDestination(mgr);
    const CVector3f upVec = GetTransform().GetColumn(1);
    CVector3f direction = mDestPos - GetTranslation();
    direction.Normalize();
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(ProjectVectorToPlane(direction, upVec), CVector3f::skZeroVector, 0.f));
    const CVector3f direction2 =
        ProjectVectorToPlane(mSteeringBehaviors.Seek(*this, mDestPos), upVec);
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(ProjectVectorToPlane(direction2, upVec), CVector3f::skZeroVector, 1.f));
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(GetTransform().GetColumn(2), CVector3f::skZeroVector, 0.f));
  } break;
  case kStateMsg_Deactivate:
    mPrevObj = mDestObj;
    break;
  }
}

void CSeedlingMP1::Active(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    break;
  }

  CPatternedMP1::Patrol(mgr, msg, arg);
}

void CSeedlingMP1::Enraged(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal8);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CSeedlingMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mAttackCoolOff = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    break;
  }
}

void CSeedlingMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Generate, &CPatternedMP1::TryGenerateActivate, 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

CProjectileInfoMP1* CSeedlingMP1::ProjectileInfo() { return &mProjectileInfo; }

void CSeedlingMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                   EUserEventType type, float dt) {
  bool skip = false;
  switch (type) {
  case kUE_BeginAction:
    skip = true;
    mRenderOnlyClusterA = true;
    break;
  case kUE_Projectile:
    FireSpikes(mgr);
    skip = true;
    break;
  default:
    break;
  }

  if (!skip) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

void CSeedlingMP1::FireSpikes(CStateManager& mgr) {
  int start = mCurNeedleCluster ? 0 : 6;
  for (int i = 0; i < 6; i++) {
    const CTransform4f locatorXf = GetLctrTransform(rstl::string_l(skSpikeLocators[i + start]));
    LaunchProjectile(locatorXf.AsOrthonormalized(), mgr, 6, CWeaponMP1::kPA_None, true,
                     rstl::optional_object< TLockedToken< CGenDescription > >(),
                     CObjectId::Invalid(), false, GetModelData()->GetScale(), false);
  }

  mCurNeedleCluster = !mCurNeedleCluster;
  mRenderOnlyClusterA = false;
}

bool CSeedlingMP1::ShouldAttack(CStateManager& mgr, float arg) {
  return mAttackCoolOff <= 0.f && GameLogicMP1(mgr).CanCreateProjectile(GetUniqueId(), kWT_AI, 6);
}

rstl::optional_object< CAABox > CSeedlingMP1::GetTouchBounds() const {
  return mModelBounds.GetTransformedAABox(GetTransform());
}

void CSeedlingMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  if (IsAlive() && TCastToPtr< CPlayerMP1 >(actor)) {
    MassiveDeath(mgr, kPS_Yes);
  }

  CPatternedMP1::Touch(actor, mgr);
}

void CSeedlingMP1::MassiveDeath(CStateManager& mgr, CPatternedMP1::EPlaySound playSound) {
  if (IsAlive()) {
    GameLogicMP1(mgr).ApplyDamageToWorld(mgr, GetUniqueId(), *this, GetTranslation(), mDeathDamage,
                                         NStateManagerLogicDefaults::default_damage_filter());
    FireSpikes(mgr);
  }
  CPatternedMP1::MassiveDeath(mgr, playSound);
}

void CSeedlingMP1::CreateSpikeRenderProxies(int count) {
  mSpikes.reserve(count);
  const CEntityGOC& entity = *GetOwnerGOC()->EntityGOC();
  const CGameArea& area = *entity.GetArea();
  const CObjectId& areaAssetId = entity.GetAreaAssetId();
  const CTransform4f& entityXf = entity.Placement().mTransform;
  const CVector3f& scale = entity.Placement().mScale;
  const float x = scale.GetX();
  const float y = scale.GetY();
  const float z = scale.GetZ();
  const CTransform4f xf(entityXf.Get(0, 0) * x, entityXf.Get(0, 1) * y, entityXf.Get(0, 2) * z,
                        entityXf.Get(0, 3), entityXf.Get(1, 0) * x, entityXf.Get(1, 1) * y,
                        entityXf.Get(1, 2) * z, entityXf.Get(1, 3), entityXf.Get(2, 0) * x,
                        entityXf.Get(2, 1) * y, entityXf.Get(2, 2) * z, entityXf.Get(2, 3));
  for (int i = 0; i < count; ++i) {
    const CModelSceneNodeCreateData data(
        CRenderSceneNodeCreateData("Seedling Spike"), gpResourceStore, mSpikeModel, areaAssetId,
        CModelLightingData::Default(), NBakedLighting::SAtlasLookup(),
        SRenderMaterialOverrideData(), SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(),
        0.f, uint(-1));
    mSpikes.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(
        CModelSceneNodeProxyMP1::Build(area.GetSceneProxy(), data, xf, true)));
  }
}

void CSeedlingMP1::SetupCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(1);
  const CSegId id = GetAnimationData()->GetLocatorSegId(rstl::string_l("head"));
  joints.push_back(
      SJointCollisionDescriptionMP1::SphereCollision(id, 0.5f, rstl::string_l("body"), 100000.f));
  const rstl::auto_ptr< CCollisionActorManagerMP1 > manager(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, GetActive()));
  mBodySet =
      CollisionManager().AddCollisionSet(manager, CCollisionActorManagerMP1::kUO_ObjectSpace);
  CollisionManager().SetCollisionSetHealth(mgr, mBodySet, *HealthInfo(mgr));
  CollisionManager().SetCollisionSetMaterialFilterExclude(
      mgr, mBodySet, CMaterialListMP1(kMT_Player), CPatternedCollisionManagerMP1::kMA_Add);
  CollisionManager().SetCollisionSetVulnerability(mgr, mBodySet, *GetDamageVulnerability());
  CMaterialFilterMP1 filter = GetMaterialFilter();
  filter.ExcludeList().Add(kMT_CollisionActor);
  SetMaterialFilter(mgr, filter);
  MaterialList().Add(kMT_ProjectilePassthrough);
}

void CSeedlingMP1::UpdateTouchBounds() {}

void CSeedlingMP1::CollisionActorDamaged(CStateManager& mgr, uchar set, CCollisionActorMP1& actor,
                                         EScriptObjectMessage msg, TUniqueId sender,
                                         float magnitude, const CDamageInfoMP1& info, bool p8) {
  SetWasHit(true);
  if (!p8) {
    if (TCastToConstPtr< CPlayerMP1 >(GameLogicMP1(mgr).GetObjectById(actor.Get_x480())) !=
        nullptr) {
      AcceptCollisionActorDamage(mgr, actor, magnitude, info);
    }
  }
  const float health = HealthInfo(mgr)->GetInitialHealth();
  actor.HealthInfo(mgr)->SetHP(health);
}

CPathFindSearchAdapterMP1* CSeedlingMP1::GetSearchPath() { return &mSearchPath; }
