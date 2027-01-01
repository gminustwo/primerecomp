#include "MetroidPrime/Enemies/CMetroidMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerEnergyDrainMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/Components/CMetroidMP1GOC.hpp"
#include "MetroidPrime/Components/Entities/CMetroidBetaMP1.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/Enemies/CSpacePirateMP1.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDockMP1.hpp"
#include "MetroidPrime/Weapons/CBombMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"

const CDamageVulnerabilityMP1
    CMetroidMP1::skGammaRedDamageVulnerability(kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Immune,
                                               kVN_Deflect, kVN_Normal, kVN_Deflect, kVN_Deflect,
                                               kVN_Normal, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                               kVN_Deflect, kVN_Deflect, kVN_Deflect, kDT_None);

const CDamageVulnerabilityMP1
    CMetroidMP1::skGammaWhiteDamageVulnerability(kVN_Deflect, kVN_Immune, kVN_Deflect, kVN_Deflect,
                                                 kVN_Deflect, kVN_Normal, kVN_Deflect, kVN_Deflect,
                                                 kVN_Normal, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                                 kVN_Deflect, kVN_Deflect, kVN_Deflect, kDT_None);
const CDamageVulnerabilityMP1
    CMetroidMP1::skGammaPurpleDamageVulnerability(kVN_Deflect, kVN_Deflect, kVN_Immune, kVN_Deflect,
                                                  kVN_Deflect, kVN_Normal, kVN_Deflect, kVN_Deflect,
                                                  kVN_Normal, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                                  kVN_Deflect, kVN_Deflect, kVN_Deflect, kDT_None);

const CDamageVulnerabilityMP1
    CMetroidMP1::skGammaYellowDamageVulnerability(kVN_Immune, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                                  kVN_Deflect, kVN_Normal, kVN_Deflect, kVN_Deflect,
                                                  kVN_Normal, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                                  kVN_Deflect, kVN_Deflect, kVN_Deflect, kDT_None);
const CDamageVulnerabilityMP1
    CMetroidMP1::skStandingFaceHugVulnerability(kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                                kVN_Deflect, kVN_Normal, kVN_Deflect, kVN_Deflect,
                                                kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                                kVN_Deflect, kVN_Deflect, kVN_Deflect, kDT_None);

const CColor4f CMetroidMP1::skGammaRedColorMod(static_cast< uchar >(254), 0, 40);
const CColor4f CMetroidMP1::skGammaWhiteColorMod(static_cast< uchar >(216), 216, 216);
const CColor4f CMetroidMP1::skGammaPurpleColorMod(static_cast< uchar >(198), 14, 255);
const CColor4f CMetroidMP1::skGammaYellowColorMod(static_cast< uchar >(253), 239, 86);

const CColor4f CMetroidMP1::skRS14_EnergyAbsorptionColor(0.05f, 0.f, 0.f, 1.f);

const char* const CMetroidMP1::skJointNameList[17] = {
    "Head_1",      "L_ankle",    "L_elbow",     "L_hip",         "L_knee",  "L_shoulder",
    "L_varia_SDK", "L_wrist",    "pelvis_bind", "R_ankle",       "R_elbow", "R_hip",
    "R_knee",      "R_shoulder", "R_varia_SDK", "spine_01_bind", "spine_02_bind",
};
const char* const CMetroidMP1::skMetroidCenterJoint = "lockon_target_LCTR";
const char* const CMetroidMP1::skPirateSuckJoint = "Head_1";
const char* CMetroidMP1::skPirateSuckRot = "Skeleton_Root";

const float CMetroidMP1::skpGammaMetroidHP[5] = {90.f, 190.f, 150.f, 90.f, 100.f};

const float CMetroidMP1::skRS14_EnergyAbsorptionPingPongRate = 0.66f;
const float CMetroidMP1::skRS14_EnergyAbsorptionFastFallOffRate = 1.25f;

static const CDataEnumValue skSuckRumble(0xb59d97f4);

static const CMaterialFilterMP1 skSolidNearFilter =
    CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid, kMT_AIBlock));
static const CMaterialFilterMP1 skExitNearFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid, kMT_AIBlock), CMaterialListMP1(kMT_Player, kMT_Character));
static const CIncludeExcludeCollisionFilterMP1 skSolidFilter(skSolidNearFilter);
static const CIncludeExcludeCollisionFilterMP1 skExitFilter(skExitNearFilter);

// While it holds somebody: characters and the player pass through it, and it through walls.
static inline void PassCharacters(CActorMP1& actor, CStateManager& mgr) {
  CMaterialFilterMP1 filter = actor.GetMaterialFilter();
  filter.ExcludeList().Add(CMaterialListMP1(kMT_Character, kMT_Player));
  actor.SetMaterialFilter(mgr, filter);
  actor.RemoveMaterial(kMT_Solid, kMT_AIBlock, mgr);
}

static inline void SetEntityScale(CActorMP1& actor, float scale) {
  if (actor.HasModelData()) {
    actor.ModelData()->SetEntityScale(CScale3f(scale, scale, scale), *actor.GetOwnerGOC()->EntityGOC());
  }
}

static inline CVector3f ScaledByModel(const CVector3f& pos, float scale) {
  return CVector3f(pos.GetX() * scale, pos.GetY() * scale, pos.GetZ() * scale);
}

CMetroidMP1::CMetroidMP1(const CEntityInfoMP1& info, CPatternedMP1::EFlavorType flavor,
                         const CTransform4f& xf, const CModelDataMP1& mData,
                         const CPatternedInfoMP1& pInfo, const CActorParametersMP1& aParms,
                         const CMetroidDataMP1& metroidData, TUniqueId uid)
: CPatternedMP1(kPA_Metroid, flavor, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Flyer, aParms, CKnockBackMgrMP1::kCS_Medium)
, mState(kAiState_Invalid)
, mMetroidData(metroidData)
, mTeamAiManagerId(kInvalidUniqueId)
, mCollisionPrimitive(rstl::make_ncrc_ptr< CCollidableSphere >(
      info.GetOwner()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      CSphere(CVector3f::skZeroVector, pInfo.GetHalfExtent() * GetModelData()->GetScale().GetX()),
      CCollidableSphere::kTB_Unknown0))
, mPathFindSearch(nullptr, 1 | 2, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mAttackPosition(CVector3f::skZeroVector)
, mAttackTarget(kInvalidUniqueId)
, mAttackChance(0.f)
, mTelegraphAttackTime(0.f)
, mEnergyDrained(0.f)
, mEnergyDrainTime(0.f)
, mCollisionRestoreTime(0.f)
, mAttackState(kAttackState_None)
, mGammaType(flavor != kFT_Two ? CMetroidDataMP1::kGF_Invalid : CMetroidDataMP1::kGF_Normal)
, mScale1(GetModelData()->GetScale().GetX())
, mScale2(GetModelData()->GetScale().GetX())
, mScale3(GetModelData()->GetScale().GetX())
, mGrowthDuration(0.f)
, mGrowthEnergy(0.f)
, mLastGrowthEnergy(0.f)
, mSeekTime(0.f)
, mMaxSeekTime(0.f)
, mLoopAttackDistance(0.f)
, mDetachPos(CVector3f::skZeroVector)
, mDodgeDirection(pas::kSD_Invalid)
, mPatternedInfo(pInfo)
, mActorParameters(aParms)
, mParent(uid)
, mSpawnCount(0)
, mAlert(false)
, mGrowing(false)
, mShotAt(false)
, mSkipsSelectTarget(false)
, mAttackPositionBlocked(false)
, mIsAttacking(false)
, mRestoreCharacterCollision(false)
, mRestoreSolidCollision(false)
, mIsEnergyDrainVulnerable(false)
, mAbsorptionRising(true)
, mAbsorption(0.f)
, mRetreatCheckTime(0.f)
, mRetreatTime(0.f) {
  x491_1_ = false;
  const CPASAnimParmData pasAnimParms(pas::kAS_LoopAttack, CPASAnimParm::FromEnum(2),
                                      CPASAnimParm::FromEnum(3));
  mLoopAttackDistance = GetAnimationDistance(pasAnimParms);

  UpdateTouchBounds();
  SetCoefficientOfRestitutionModifier(0.9f);
  KnockBackCtrl().Set_x82_0(false);
  KnockBackCtrl().SetEnableBurn(false);
  KnockBackCtrl().SetEnableBurnDeath(false);
  KnockBackCtrl().SetEnableShock(false);
  if (GetFlavorType() == kFT_Two) {
    KnockBackCtrl().SetEnableFreeze(false);
  }
  mPatternedInfo.SetActive(true);
  SetParticlesDrawnApart(true);
}

CMetroidMP1::~CMetroidMP1() {}

void* CMetroidMP1::TypesMatch(int type) const {
  if (type == kTI_CMetroidMP1) {
    return const_cast< CMetroidMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CMetroidMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  if (CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamAiManagerId, GetUniqueId()) == nullptr) {
    SwarmAdd(mgr);
  }
  UpdateAILogicTimers(dt, mgr);
  SuckEnergyFromTarget(dt, mgr);
  PreventWorldCollisions(dt, mgr);
  UpdateTouchBounds();
  RestoreSolidCollision(mgr);
  CommitSuicideIfOutsideArea(mgr);
  if (mMetroidData.RetreatsFromPlayer()) {
    if (RetreatFromPlayer(mgr, dt)) {
      mAttackTarget = kInvalidUniqueId;
    }
    if (mRetreatTime > 0.f) {
      mRetreatTime -= dt;
    }
  }
  CPatternedMP1::Think(dt, mgr);
}

void CMetroidMP1::CommitSuicideIfOutsideArea(CStateManager& mgr) {
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(GetAreaId());
  const CVector3f pos = GetTranslation();
  const CSphere sphere = mCollisionPrimitive->GetTransformedSphere(GetTransform());
  if (!GetMaterialList().HasMaterial(kMT_Solid) || area->IsInStaticCollisionBounds(sphere.GetCenter())) {
    for (TMP1ObjectIterator< TDockMP1List > it(
             GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_Dock));
         IMP1EntityBaseGOC* object = it.Next();) {
      const CScriptDockMP1* dock = TCastToConstPtr< CScriptDockMP1 >(*object->GetEntityMP1());
      if (dock == nullptr || dock->GetArea() != area->GetId()) {
        continue;
      }
      const CVector3f center = (dock->GetDockPlanePoints()[0] + dock->GetDockPlanePoints()[1] +
                                dock->GetDockPlanePoints()[2] + dock->GetDockPlanePoints()[3]) *
                               0.25f;
      if (!((center - pos).MagSquared() <= 100.f) || !(dock->GetDockPlane().GetHeight(pos) >= 0.f)) {
        continue;
      }
      DetachAndCommitSuicide(mgr);
      return;
    }
    return;
  }
  DetachAndCommitSuicide(mgr);
}

void CMetroidMP1::DetachAndCommitSuicide(CStateManager& mgr) {
  DetachFromTarget(mgr);
  mPendingDeath = true;
}

// Only the three nearest of a crowd of more than three go on with the player; the others keep off for
// a few seconds.
bool CMetroidMP1::RetreatFromPlayer(const CStateManager& mgr, float dt) {
  if (!(mRetreatCheckTime <= 0.f)) {
    mRetreatCheckTime -= dt;
    return false;
  }
  mRetreatCheckTime = Area()->Random().RangeF(0.25f, 0.5f);
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f playerPos = logic.GetPlayer()->GetAimPosition(mgr, 0.f);
  const CVector3f extent(20.f, 20.f, 20.f);
  const CAABox box(playerPos - extent, playerPos + extent);
  TEntityList nearList;
  logic.BuildNearList(nearList, box, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character)),
                      nullptr);
  typedef rstl::pair< float, TUniqueId > TDistance;
  rstl::vector< TDistance > metroids;
  metroids.reserve(nearList.size());
  bool isNear = false;
  for (auto it = nearList.begin(); it != nearList.end(); ++it) {
    if (const CMetroidMP1* metroid = TCastToConstPtr< CMetroidMP1 >(logic.GetObjectById(*it))) {
      const float distance = (metroid->GetTranslation() - playerPos).MagSquared();
      if (!(distance <= 400.f)) {
        continue;
      }
      isNear |= *it == GetUniqueId();
      metroids.push_back(TDistance(distance, *it));
    }
  }
  if (metroids.size() <= 3 || !isNear) {
    return false;
  }
  rstl::sort(metroids.begin(), metroids.end(), rstl::pair_sorter_finder< TDistance, rstl::less< float > >());
  for (int i = 0; i < metroids.size() && i < 3; ++i) {
    if (metroids[i].second == GetUniqueId()) {
      return false;
    }
  }
  mRetreatTime = Area()->Random().RangeF(3.f, 5.f);
  return true;
}

// Its color goes up and down while it sucks, and back to normal afterwards.
void CMetroidMP1::UpdateEnergyAbsorptionState(float dt) {
  if (IsSuckingEnergy()) {
    if (mAbsorptionRising) {
      if (close_enough(mAbsorption, 1.f)) {
        mAbsorptionRising = false;
      }
    } else if (close_enough(mAbsorption, 0.f)) {
      mAbsorptionRising = true;
    }
    if (mAbsorptionRising) {
      mAbsorption = CMath::FastMin(mAbsorption + skRS14_EnergyAbsorptionPingPongRate * dt, 1.f);
    } else {
      mAbsorption = CMath::FastMax(mAbsorption + -skRS14_EnergyAbsorptionPingPongRate * dt, 0.f);
    }
  } else if (!close_enough(mAbsorption, 0.f)) {
    mAbsorptionRising = false;
    mAbsorption = CMath::FastMax(mAbsorption + -skRS14_EnergyAbsorptionFastFallOffRate * dt, 0.f);
  }
}

void CMetroidMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  CPatternedMP1::PreRender(mgr, planes);
  if (!close_enough(mAbsorption, 0.f)) {
    const CColor4f color = CColor4f::Lerp(CColor4f(0.f, 0.f, 0.f, 1.f), skRS14_EnergyAbsorptionColor, mAbsorption);
    if (x491_1_) {
      SetModelFlags(CModelFlagsMPT::ColorAdd(CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), 1.f))
                        .WithOtherFlags(CModelFlagsMPT::TFlags(1 << 14)));
    } else {
      SetModelFlags(CModelFlagsMPT::ColorAdd(CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), 1.f)));
    }
  }
}

void CMetroidMP1::CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                               CStateManager& mgr) {
  if (mIsAttacking || GetBodyCtrl()->GetLocomotionType() == pas::kLT_Combat) {
    return;
  }
  CPatternedMP1::CollidedWith(id, list, mgr);
}

void CMetroidMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    BodyCtrl()->Activate(mgr);
    UpdateSoundVolume();
    break;
  case kSM_Deleted:
  case kSM_Deactivate:
    SwarmRemove(mgr);
    break;
  case kSM_Damage:
  case kSM_InvulnDamage: {
    const CGameProjectileMP1* projectile =
        TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(uid));
    if (projectile != nullptr &&
        GetDamageVulnerability()->WeaponHits(projectile->GetCurrentDamageInfo().GetWeaponMode(),
                                             CDamageVulnerabilityMP1::kRD_No)) {
      ApplyGrowth(projectile->GetCurrentDamageInfo().GetDamage(), mgr);
    } else if (const CBombMP1* bomb = TCastToConstPtr< CBombMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
      ApplyGrowth(bomb->GetCurrentDamageInfo().GetDamage(), mgr);
    }
    mAlert = true;
    break;
  }
  case kSM_Alert:
    mAlert = true;
    break;
  case kSM_InitializedInArea:
    if (mTeamAiManagerId == kInvalidUniqueId) {
      mTeamAiManagerId = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
    }
    {
      const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
      if (area) {
        const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
        mPathFindSearch.SetArea(logic->GetPathArea());
      }
      TrySetupModernPathFindSearch(mgr);
    }
    break;
  default:
    break;
  }
}

void CMetroidMP1::Render(const CStateManager& mgr) const { CPatternedMP1::Render(mgr); }

void CMetroidMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  if (!IsAlive()) {
    return;
  }
  if (CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(actor)) {
    if (projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
      const CDamageVulnerabilityMP1* vulnerability = GetDamageVulnerability();
      if (GetFlavorType() != kFT_Two && projectile->HasAttrib(CWeaponMP1::kPA_Ice) &&
          vulnerability->WeaponHits(CWeaponModeMP1(kWT_Ice), CDamageVulnerabilityMP1::kRD_No)) {
        float multiplier = 1.f;
        if (projectile->HasAttrib(CWeaponMP1::kPA_Charged)) {
          multiplier = 2.f;
        }
        const CVector3f relativePos = projectile->GetTranslation() - GetTranslation();
        const CVector3f velocity = projectile->GetVelocity();
        const CUnitVector3f dir(GetTransform().TransposeRotate(velocity));
        Freeze(mgr, relativePos, dir, multiplier * GetFreezeDuration());
      }
    }
    mShotAt = true;
  }
  CPatternedMP1::Touch(actor, mgr);
}

rstl::optional_object< CAABox > CMetroidMP1::GetTouchBounds() const {
  return mCollisionPrimitive->GetTransformedAABox(GetTransform());
}

void CMetroidMP1::UpdateTouchBounds() {
  const CTransform4f locXf = GetLocatorTransform(rstl::string_l(skMetroidCenterJoint));
  mCollisionPrimitive->SetSphere(CSphere(ScaledByModel(locXf.GetTranslation(), GetModelData()->GetScale().GetX()),
                                         mCollisionPrimitive->GetSphere().GetRadius()));
}

void CMetroidMP1::UpdateSoundVolume() {
  const float growth = CMath::Clamp(0.f, GetGrowthStage() - 1.f, 1.f);
  const float volume = 0.25f * growth + 0.75f;
  SetVolume(CMath::Clamp< uchar >(0, static_cast< uchar >(static_cast< uint >(127.f * volume)), 127));
}

rstl::ncrc_ptr< CCollidableObject > CMetroidMP1::GetCollisionPrimitive() const {
  return mCollisionPrimitive;
}

const CDamageVulnerabilityMP1* CMetroidMP1::GetDamageVulnerability() const {
  if (IsSuckingEnergy()) {
    if (mIsEnergyDrainVulnerable) {
      return &mMetroidData.GetEnergyDrainVulnerability();
    }
    return &skStandingFaceHugVulnerability;
  }
  if (mGrowing && !GetBodyCtrl()->IsFrozen()) {
    return &mMetroidData.GetEnergyDrainVulnerability();
  }
  if (GetBodyCtrl()->GetPercentageFrozen() > 0.f) {
    return &mMetroidData.GetFrozenVulnerability();
  }
  if (GetFlavorType() == kFT_Two) {
    switch (mGammaType) {
    case CMetroidDataMP1::kGF_Red:
      return &skGammaRedDamageVulnerability;
    case CMetroidDataMP1::kGF_White:
      return &skGammaWhiteDamageVulnerability;
    case CMetroidDataMP1::kGF_Purple:
      return &skGammaPurpleDamageVulnerability;
    case CMetroidDataMP1::kGF_Yellow:
      return &skGammaYellowDamageVulnerability;
    }
  }
  return CAiMP1::GetDamageVulnerability();
}

const CDamageVulnerabilityMP1* CMetroidMP1::GetDamageVulnerability(TUniqueId p1,
                                                                   const CVector3f& p2,
                                                                   const CVector3f& p3,
                                                                   const CDamageInfoMP1& p4) const {
  return GetDamageVulnerability();
}

EWeaponCollisionResponseTypes
CMetroidMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2, const CVector3f& p3,
                                      const CWeaponModeMP1& mode, int p5) const {
  EWeaponCollisionResponseTypes response = static_cast< EWeaponCollisionResponseTypes >(34);
  const bool frozen = GetBodyCtrl()->GetPercentageFrozen() > 0.f;
  if (!GetDamageVulnerability()->WeaponHurts(mode, CDamageVulnerabilityMP1::kRD_No) && !frozen) {
    response = static_cast< EWeaponCollisionResponseTypes >(66);
  }
  return response;
}

void CMetroidMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                  EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_GenerateEnd:
    AddMaterial(kMT_Solid, mgr);
    handled = true;
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

void CMetroidMP1::KnockBack(const CVector3f& dir, CStateManager& mgr, const CDamageInfoMP1& info,
                            float magnitude, bool direct, bool inDeferred) {
  if (!IsAlive()) {
    return;
  }
  const CDamageVulnerabilityMP1* vulnerability = GetDamageVulnerability();
  const bool frozen = GetBodyCtrl()->GetPercentageFrozen() > 0.f;
  const CWeaponModeMP1& mode = info.GetWeaponMode();
  if (mAttackState == kAttackState_Draining) {
    if (vulnerability->WeaponHits(mode, CDamageVulnerabilityMP1::kRD_No)) {
      mEnergyDrained = mMetroidData.GetMaxEnergyDrainAllowed() * GetDamageMultiplier();
    }
  } else if (vulnerability->WeaponHurts(mode, CDamageVulnerabilityMP1::kRD_No)) {
    mAttackChance = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    if (frozen) {
      BodyCtrl()->UnFreeze(mgr);
    }
    CPatternedMP1::KnockBack(dir, mgr, info, magnitude, direct, inDeferred);
  } else if (!frozen && vulnerability->WeaponHits(mode, CDamageVulnerabilityMP1::kRD_No) &&
             (mode.IsCharged() || mode.IsComboed() || mode.GetType() == kWT_Missile) &&
             !ShouldSpawnGammaMetroid()) {
    CPatternedMP1::KnockBack(dir, mgr, info, magnitude, direct, false);
    mSeekTime = mMaxSeekTime;
  }
}

void CMetroidMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  CPatternedMP1::Death(mgr, direction, state);
  SetVerticalMovement(false);
  SetMuted(true);
  SwarmRemove(mgr);
}

bool CMetroidMP1::AnimOver(CStateManager& mgr, float arg) { return mState == kAiState_Over; }

bool CMetroidMP1::AttackOver(CStateManager& mgr, float arg) {
  if (mState == kAiState_Two && !GetBodyCtrl()->IsFrozen()) {
    const float heightDifference = GetAttackTargetPos(mgr).GetY() - GetTranslation().GetY();
    const float absHeightDifference = __builtin_fabsf(heightDifference);
    const float scale = 0.8f * GetModelData()->GetScale().GetX();
    if (absHeightDifference < scale) {
      if (const CPhysicsActorMP1* actor =
              TCastToConstPtr< CPhysicsActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
        const CAABox actorBounds = actor->GetBoundingBox();
        const CAABox collisionBounds = mCollisionPrimitive->GetTransformedAABox(GetTransform());
        const CVector3f min = collisionBounds.GetMinPoint() - CVector3f(scale, scale, scale);
        const CVector3f max = collisionBounds.GetMaxPoint() + CVector3f(scale, scale, scale);
        const CAABox scaledBounds(min, max);
        return scaledBounds.DoBoundsOverlap(actorBounds);
      }
    }
  }
  return false;
}

bool CMetroidMP1::LostInterest(CStateManager& mgr, float arg) {
  if (mAttackTarget != kInvalidUniqueId) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
      if (const CSpacePirateMP1* pirate =
              TCastToPtr< CSpacePirateMP1 >(const_cast< CActorMP1* >(actor))) {
        if (pirate->GetAttachedActor() != kInvalidUniqueId || GetBodyCtrl()->HasBeenFrozen()) {
          return true;
        }
      } else if (mAttackTarget == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() &&
                 (IsPlayerInFluid(mgr) ||
                  GameLogicMP1(mgr).GetPlayer()->GetAreaId() != GetAreaId())) {
        return true;
      }
      return false;
    }
  }
  return true;
}

bool CMetroidMP1::PatternShagged(CStateManager& mgr, float arg) {
  if (mAttackTarget != kInvalidUniqueId) {
    if (const CSpacePirateMP1* pirate = TCastToPtr< CSpacePirateMP1 >(
            const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(mAttackTarget)))) {
      if (!pirate->IsAlive()) {
        return true;
      }
    }
    if (!CanStartAttack(mgr)) {
      return true;
    }
    if (mState == kAiState_Two) {
      return mSeekTime >= mMaxSeekTime;
    }
    return false;
  }
  return true;
}

bool CMetroidMP1::Attacked(CStateManager& mgr, float arg) {
  if (mGrowthEnergy - mLastGrowthEnergy > 0.f) {
    if (mLastGrowthEnergy < mMetroidData.GetStage2GrowthEnergy()) {
      return mGrowthEnergy >= mMetroidData.GetStage2GrowthEnergy();
    }
    if (mGrowthEnergy >= mMetroidData.GetExplosionGrowthEnergy()) {
      return true;
    }
  }
  return false;
}

bool CMetroidMP1::ShotAt(CStateManager& mgr, float arg) { return mShotAt; }

bool CMetroidMP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (CanStartAttack(mgr)) {
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiManagerId))) {
      return team->StartMeleeAttack(GetUniqueId());
    }
    return true;
  }
  return false;
}

bool CMetroidMP1::InAttackPosition(CStateManager& mgr, float arg) {
  if (mAttackTarget != kInvalidUniqueId) {
    const CActorMP1* actor =
        static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(mAttackTarget));
    if (actor != nullptr && actor->GetAreaId() == GetAreaId()) {
      const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
      const CVector3f direction = GetTranslation() - actor->GetTranslation();
      const CVector3f actorForward = actor->GetTransform().GetColumn(2);
      float maxAngle = CMath::skPi;
      if (player.GetUniqueId() == mAttackTarget) {
        if (IsPlayerInFluid(mgr)) {
          return false;
        }
        if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed && !mAttackPositionBlocked) {
          maxAngle = CRelAngle::FromDegrees(45.f).AsRadians();
        }
      }
      if (CVector2f::GetAngleDiff(CVector2f(direction.GetX(), direction.GetZ()), CVector2f(actorForward.GetX(), actorForward.GetZ())) < maxAngle &&
          CVector3f::Dot(direction, GetTransform().GetColumn(2)) < 0.f) {
        bool inPosition =
            (mAttackPosition - GetTranslation()).MagSquared() < mMaxAttackRange * mMaxAttackRange;
        if (inPosition) {
          const float myZ = GetTranslation().GetY();
          const float targetZ = actor->GetTranslation().GetY();
          inPosition = myZ > targetZ && myZ < 0.5f + mAttackPosition.GetY();
          if (inPosition) {
            const CVector3f start = GetTranslation();
            const CVector3f target = GetAttackTargetPos(mgr);
            const CVector3f attackDelta = target - start;
            if (attackDelta.IsNormalizable()) {
              if (mMetroidData.ChecksLineOfSight()) {
                return GameLogicMP1(mgr).LineOfSightTest(start, target, skExitNearFilter, nullptr);
              }
              const float length = attackDelta.Magnitude();
              const CVector3f rayDirection = (1.f / length) * attackDelta;
              const CRayCastResultMP1 result =
                  GameLogicMP1(mgr).RayStaticIntersection(start, rayDirection, length, skSolidFilter);
              inPosition = !result.IsValid();
            }
          }
        }
        return inPosition;
      }
    }
  }
  return false;
}

bool CMetroidMP1::InPosition(CStateManager& mgr, float arg) {
  if (GetSearchPath() != nullptr) {
    const CPathFindSearchMP1* search = GetSearchPath();
    return search->GetCurrentWaypoint() >= search->GetWaypoints().size() - 1;
  }
  const CVector3f delta = mAttackPosition - GetTranslation();
  return delta.MagSquared() < 4.f;
}

bool CMetroidMP1::InRange(CStateManager& mgr, float arg) {
  if (mAttackTarget != kInvalidUniqueId) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
      if (const CSpacePirateMP1* pirate =
              TCastToPtr< CSpacePirateMP1 >(const_cast< CActorMP1* >(actor))) {
        if (!IsPirateValidTarget(*pirate, mgr)) {
          return false;
        }
      }
      return (actor->GetTranslation() - GetTranslation()).MagSquared() <
             mMaxAttackRange * mMaxAttackRange;
    }
  }
  return false;
}

bool CMetroidMP1::InDetectionRange(CStateManager& mgr, float arg) {
  if (mAttackTarget == kInvalidUniqueId) {
    if (mRetreatTime <= 0.f && (mAlert || CPatternedMP1::InDetectionRange(mgr, arg)) && !IsPlayerInFluid(mgr) &&
        GameLogicMP1(mgr).GetPlayer()->GetAreaId() == GetAreaId()) {
      return true;
    }
    const float range = mDetectionRange;
    const CVector3f position = GetTranslation();
    const CVector3f extent(range, range, range);
    const CAABox bounds(position - extent, position + extent);
    const CMaterialFilterMP1 filter =
        CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
    TEntityList nearList;
    GameLogicMP1(mgr).BuildNearList(nearList, bounds, filter, nullptr);
    if (!nearList.empty()) {
      for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
        if (CSpacePirateMP1* pirate =
                TCastToPtr< CSpacePirateMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
          if (IsPirateValidTarget(*pirate, mgr)) {
            pirate->SetAttackTarget(GetUniqueId());
            return true;
          }
        }
      }
    }
  } else {
    if (mAttackTarget == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() &&
        (IsPlayerInFluid(mgr) || GameLogicMP1(mgr).GetPlayer()->GetAreaId() != GetAreaId() ||
         mRetreatTime > 0.f)) {
      return false;
    }
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
      const CVector3f delta = actor->GetTranslation() - GetTranslation();
      const float heightRange = mDetectionHeightRange;
      if (delta.MagSquared() < mDetectionRange * mDetectionRange && heightRange > 0.f) {
        return delta.GetY() * delta.GetY() < heightRange * heightRange;
      }
    }
  }
  return false;
}

bool CMetroidMP1::SpotPlayer(CStateManager& mgr, float arg) {
  if (!IsPlayerInFluid(mgr) && GameLogicMP1(mgr).GetPlayer()->GetAreaId() == GetAreaId()) {
    if (mAttackTarget == kInvalidUniqueId) {
      const float rangeSquared = mDetectionRange * mDetectionRange;
      const TUniqueId playerId = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
      if (CScriptTeamAiMgrMP1* const team =
              TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiManagerId))) {
        rstl::vector< CTeamAiRoleMP1 >& roles = team->GetTeamAiRoles();
        for (auto it = (roles.begin()); it != roles.end(); ++it) {
          if (it->GetOwnerId() != GetUniqueId()) {
            if (const CMetroidMP1* other = TCastToPtr< CMetroidMP1 >(
                    const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(it->GetOwnerId())))) {
              if (other->GetAttackTargetId() == playerId) {
                const CVector3f delta = other->GetTranslation() - GetTranslation();
                if (delta.MagSquared() < rangeSquared) {
                  return true;
                }
              }
            }
          }
        }
      }
      return false;
    }
    return GameLogicMP1(mgr).GetPlayer()->GetUniqueId() == mAttackTarget;
  }
  return false;
}

bool CMetroidMP1::AggressionCheck(CStateManager& mgr, float arg) {
  if (mAttackTarget != kInvalidUniqueId) {
    const CActorMP1* actor =
        TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget));
    if (const CSpacePirateMP1* pirate =
            TCastToPtr< CSpacePirateMP1 >(const_cast< CActorMP1* >(actor))) {
      if (!IsPirateValidTarget(*pirate, mgr)) {
        mAttackTarget = kInvalidUniqueId;
        return false;
      }
    }
    if (actor != nullptr) {
      const CVector3f delta = actor->GetTranslation() - GetTranslation();
      if (delta.MagSquared() < mDetectionRange * mDetectionRange) {
        if (mDetectionHeightRange > 0.f) {
          return delta.GetY() * delta.GetY() < mDetectionHeightRange * mDetectionHeightRange;
        }
        return true;
      }
    } else {
      mAttackTarget = kInvalidUniqueId;
    }
  }
  return false;
}

bool CMetroidMP1::ShouldTurn(CStateManager& mgr, float arg) {
  if (mAttackTarget != kInvalidUniqueId) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
      const CVector3f delta = actor->GetTranslation() - GetTranslation();
      const CVector2f direction(delta.GetX(), delta.GetZ());
      const CVector3f forwardColumn = GetTransform().GetColumn(2);
      const CVector2f forward(forwardColumn.GetX(), forwardColumn.GetZ());
      const float angle = CVector2f::GetAngleDiff(forward, direction);
      return angle > CRelAngle::FromDegrees(15.f).AsRadians();
    }
  }
  return false;
}

bool CMetroidMP1::Leash(CStateManager& mgr, float arg) {
  if (mAttackTarget == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() && IsPlayerInFluid(mgr)) {
    return true;
  }
  const CVector3f leashDelta = mLatestLeashPosition - GetTranslation();
  if (leashDelta.MagSquared() > mLeashRadius * mLeashRadius) {
    if (mAttackTarget != kInvalidUniqueId) {
      if (const CActorMP1* actor =
              TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
        const CVector3f targetDelta = actor->GetTranslation() - GetTranslation();
        return targetDelta.MagSquared() > mPlayerLeashRadius * mPlayerLeashRadius &&
               mCurPlayerLeashTime > mPlayerLeashTime;
      }
    }
    return true;
  }
  return false;
}

bool CMetroidMP1::ShouldWallHang(CStateManager& mgr, float arg) {
  return mMetroidData.GetStartsInWall();
}

bool CMetroidMP1::Inside(CStateManager& mgr, float arg) {
  if (mParent != kInvalidUniqueId) {
    if (const CMetroidMP1* other = TCastToPtr< CMetroidMP1 >(
            const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(mParent)))) {
      const float radius = arg > 0.f ? arg * mCollisionPrimitive->GetSphere().GetRadius()
                                     : mCollisionPrimitive->GetSphere().GetRadius();
      const CVector3f delta = other->GetTranslation() - GetTranslation();
      if (delta.MagSquared() < radius * radius) {
        return true;
      }
    }
  }
  return false;
}

bool CMetroidMP1::ShouldDodge(CStateManager& mgr, float arg) {
  if (mFlavor != kFT_Two && mAttackTarget == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() &&
      GetAreaId() == GameLogicMP1(mgr).GetPlayer()->GetAreaId()) {
    const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamAiManagerId, GetUniqueId());
    if (role != nullptr && role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Melee) {
      const CVector3f position = GetTranslation();
      const CVector3f extent(9.f, 9.f, 9.f);
      const CAABox bounds(position - extent, position + extent);
      TEntityList nearList;
      const CMaterialFilterMP1 filter =
          CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Projectile));
      GameLogicMP1(mgr).BuildNearList(nearList, bounds, filter, nullptr);
      if (nearList.size() > 0) {
        const CVector3f forward = GetTransform().GetColumn(2);
        for (auto it = nearList.begin(); it != nearList.end(); ++it) {
          if (const CGameProjectileMP1* projectile =
                  TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(*it))) {
            if (projectile->HasAttrib(CWeaponMP1::kPA_Ice)) {
              const CVector3f direction = projectile->GetTranslation() - GetTranslation();
              if (CVector3f::GetAngleDiff(forward, direction) <
                  CRelAngle::FromDegrees(10.f).AsRadians()) {
                mDodgeDirection = CVector3f::Dot(-GetTransform().GetColumn(0), direction) > 0.f
                                      ? pas::kSD_Right
                                      : pas::kSD_Left;
                return true;
              }
            }
          }
        }
      }
    }
  }
  return false;
}

void CMetroidMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mAttackTarget = kInvalidUniqueId;
    mShotAt = false;
    break;
  }
  CPatternedMP1::Patrol(mgr, msg, dt);
}

void CMetroidMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mAttackTarget = kInvalidUniqueId;
    mShotAt = false;
    if (HasPatrolPath(mgr, 0.f)) {
      CPatternedMP1::Patrol(mgr, msg, dt);
      CPatternedMP1::UpdateDest(mgr);
    } else {
      SetDestPos(mLatestLeashPosition);
    }
    mAttackPosition = mDestPos;
    if (GetSearchPath() != nullptr) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;
  case kStateMsg_Update:
    if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      CPatternedMP1::Patrol(mgr, msg, dt);
    }
    ApplySeparationBehavior(mgr, 9.f);
    break;
  }
}

void CMetroidMP1::Generate(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (ShouldSpawnGammaMetroid()) {
      SpawnGammaMetroid(mgr);
    } else if (mGrowthEnergy >= mMetroidData.GetExplosionGrowthEnergy()) {
      MassiveDeath(mgr, kPS_Yes);
    }
    mState = kAiState_One;
    mScale2 = GetModelData()->GetScale().GetX();
    mGrowing = true;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kAiState_One:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mGrowthDuration = GetBodyCtrl()->GetAnimTimeRemaining();
        mState = mGrowthDuration > 0.f ? kAiState_Two : kAiState_Over;
      } else if (Attacked(mgr, 0.f)) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Two, CVector3f::skZeroVector));
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Seven, CVector3f::skZeroVector));
      }
      break;
    case kAiState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mState = kAiState_Over;
      } else {
        if (!GetBodyCtrl()->IsFrozen()) {
          const bool inside = Inside(mgr, 3.f);
          const bool attacked = Attacked(mgr, 0.f);
          if (attacked || inside) {
            const float timeRemaining = GetBodyCtrl()->GetAnimTimeRemaining();
            const float t = CMath::Clamp(0.f, 1.f - timeRemaining / mGrowthDuration, 1.f);
            float scale;
            if (t < 0.25f) {
              scale = CMath::Clamp(0.f, 1.f - 0.5f * (t / 0.25f), 1.f) * mScale2;
            } else {
              const float duration = 0.75f * mGrowthDuration;
              const float halfScale = 0.5f * mScale2;
              scale = halfScale + (duration - timeRemaining) * ((mScale1 - halfScale) / duration);
            }
            if (inside) {
              ApplySplitGammas(mgr, dt);
            }
            SetEntityScale(*this, scale);
            UpdateSoundVolume();
          }
        }
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mGrowthDuration = 0.f;
    mGrowing = false;
    if (Attacked(mgr, 0.f)) {
      mLastGrowthEnergy = mGrowthEnergy;
      SetEntityScale(*this, mScale1);
    }
    UpdateSoundVolume();
    break;
  }
}

void CMetroidMP1::SelectTarget(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = mSkipsSelectTarget ? kAiState_Over : kAiState_One;
    if (mAttackTarget == kInvalidUniqueId) {
      const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
      const CVector3f playerDelta = player.GetTranslation() - GetTranslation();
      float closestDistance = playerDelta.MagSquared();
      mAttackTarget = player.GetUniqueId();
      if (!GetBodyCtrl()->HasBeenFrozen()) {
        float range = CMath::FastMax(GetDetectionRange(), CMath::SqrtF(closestDistance));
        const CVector3f pos = GetTranslation();
        const CVector3f extent(range, range, range);
    const CAABox bounds(pos - extent, pos + extent);
        const CMaterialFilterMP1 filter =
            CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
        TEntityList nearList;
        GameLogicMP1(mgr).BuildNearList(nearList, bounds, filter, nullptr);
        if (!nearList.empty()) {
          CSpacePirateMP1* closestPirate = nullptr;
          for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
            if (CSpacePirateMP1* pirate =
                    TCastToPtr< CSpacePirateMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
              if (IsPirateValidTarget(*pirate, mgr)) {
                const CVector3f delta = pirate->GetTranslation() - GetTranslation();
                const float distance = delta.MagSquared();
                if (distance < closestDistance) {
                  closestPirate = pirate;
                  closestDistance = distance;
                }
              }
            }
          }
          if (closestPirate != nullptr) {
            mAttackTarget = closestPirate->GetUniqueId();
            closestPirate->SetAttackTarget(GetUniqueId());
          }
        }
      }
    }
    if (CSpacePirateMP1* pirate =
            TCastToPtr< CSpacePirateMP1 >(GameLogicMP1(mgr).ObjectById(mAttackTarget))) {
      GameLogicMP1(mgr).DeliverScriptMsg(pirate, GetUniqueId(), kSM_Alert);
    }
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kAiState_One:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mState = kAiState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Three, CVector3f::skZeroVector));
      }
      break;
    case kAiState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mState = kAiState_Over;
      } else {
        if (mAttackTarget != kInvalidUniqueId) {
          if (const CActorMP1* actor =
                  TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
            BodyCtrl()->CommandMgr().DeliverTargetVector(actor->GetTranslation() -
                                                         GetTranslation());
          }
        }
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CMetroidMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
    BodyCtrl()->CommandMgr().SetSteeringSpeedRange(1.f, 1.f);
    SetUpPathFindBehavior(mgr);
    break;
  case kStateMsg_Update:
    if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f) && !PathOver(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      if (const CTeamAiRoleMP1* role =
              CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamAiManagerId, GetUniqueId())) {
        mAttackPosition = role->GetTeamPosition();
      } else {
        const CVector3f targetPos = GetAttackTargetPos(mgr);
        mAttackPosition = UpdateTeamPosition(mgr, CTeamAiRoleMP1(GetUniqueId()), targetPos);
      }
      ApplyForwardSteering(mgr, mAttackPosition);
    }
    ApplySeparationBehavior(mgr, 9.f);
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    break;
  }
}

void CMetroidMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Update:
    if (mAttackTarget != kInvalidUniqueId) {
      if (const CActorMP1* actor =
              TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
        const CVector3f direction = actor->GetTranslation() - GetTranslation();
        if (ShouldTurn(mgr, 0.f) && direction.IsNormalizable()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
        }
      }
    }
    break;
  }
}

void CMetroidMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (AttachToTarget(mgr)) {
      mState = kAiState_One;
      mEnergyDrained = 0.f;
      mAttackState = kAttackState_Attached;
      mIsAttacking = true;
      RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
      GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                     CPlayerMP1::kOB_ActivateOrbitSource, mgr);
      DisableSolidCollision(mgr, *this);
      AddMaterial(kMT_Trigger, mgr);
    } else {
      mState = kAiState_Over;
    }
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kAiState_One:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_LoopAttack) {
        mState = kAiState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopAttackCmdMP1(pas::kLAT_Three));
      }
      break;
    case kAiState_Two: {
      if (GetModelData()->GetAnimationData()->GetIsLoop()) {
        mAttackState = kAttackState_Draining;
      }
      const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
      if (mAttackTarget == player.GetUniqueId() && player.GetAttachedActor() == GetUniqueId() &&
          player.GetAreaId() != GetAreaId()) {
        DetachFromTarget(mgr);
        mPendingDeath = true;
      } else if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_LoopAttack) {
        mState = kAiState_Over;
      } else {
        if (ShouldReleaseFromTarget(mgr)) {
          BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
          DetachFromTarget(mgr);
          mAttackState = kAttackState_Over;
        }
      }
      break;
    }
    }
    break;
  case kStateMsg_Deactivate: {
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mTeamAiManagerId, GetUniqueId(), false);
    mAttackChance = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    mAttackState = kAttackState_None;
    DetachFromTarget(mgr);
    mIsAttacking = false;
    const CQuaternion rotation = CQuaternion::YawRotation(CRelAngle::FromRadians(GetYaw()));
    SetTransform(rotation.BuildTransform4f(GetTranslation()));
    AddMaterial(kMT_Orbit, kMT_Target, mgr);
    RemoveMaterial(kMT_Trigger, mgr);
    break;
  }
  }
}

void CMetroidMP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kAiState_Zero;
    mTelegraphAttackTime = mMetroidData.GetTelegraphAttackTime();
    mSeekTime = 0.f;
    BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kAiState_Zero:
      mTelegraphAttackTime -= dt;
      if (mTelegraphAttackTime < 0.f) {
        mState = kAiState_Two;
        const CVector3f delta = GetAttackTargetPos(mgr) - GetTranslation();
        const float magnitude = delta.Magnitude();
        const float speed = mSpeed;
        float extraTime = 0.f;
        const float distance = 1.25f * magnitude;
        if (speed > 0.f)
          extraTime = 1.15f / speed;
        mMaxSeekTime = extraTime + distance / GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
        BodyCtrl()->SetTurnSpeed(speed > 0.f ? 20.f / speed : 20.f);
      } else if (mAttackTarget != kInvalidUniqueId) {
        if (const CActorMP1* actor =
                TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
          const CVector3f direction = actor->GetTranslation() - GetTranslation();
          if (direction.IsNormalizable()) {
            BodyCtrl()->CommandMgr().DeliverCmd(
                CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
          }
        }
      }
      break;
    case kAiState_One:
      break;
    case kAiState_Two: {
      mSeekTime += dt;
      const CVector3f targetPos = GetAttackTargetPos(mgr);
      const CVector3f move = mSteeringBehaviors.Seek(*this, targetPos);
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
      break;
    }
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->SetTurnSpeed(mTurnSpeed);
    if (Attacked(mgr, 0.f) || PatternShagged(mgr, 0.f)) {
      CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mTeamAiManagerId, GetUniqueId(), false);
    }
    break;
  }
}

void CMetroidMP1::WallHang(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    mState = kAiState_Zero;
    RemoveMaterial(kMT_Solid, mgr);
    mRestoreSolidCollision = false;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kAiState_Zero:
      if (mAlert) {
        mState = kAiState_One;
        mRestoreSolidCollision = true;
        mDetachPos = CVector3f::skZeroVector;
      }
      break;
    case kAiState_One:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mState = kAiState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Zero, CVector3f::skZeroVector));
      }
      break;
    case kAiState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mState = kAiState_Over;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mSkipsSelectTarget = true;
    break;
  }
}

void CMetroidMP1::Dodge(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (mDodgeDirection != pas::kSD_Invalid) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(mDodgeDirection, pas::kStep_Dodge));
      mState = kAiState_Two;
    }
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
      mState = kAiState_Over;
    } else {
      if (mAttackTarget != kInvalidUniqueId) {
        if (const CActorMP1* actor =
                TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
          const CVector3f toTarget = actor->GetTranslation() - GetTranslation();
          BodyCtrl()->CommandMgr().DeliverTargetVector(toTarget);
        }
      }
    }
    break;
  case kStateMsg_Deactivate:
    mDodgeDirection = pas::kSD_Invalid;
    break;
  }
}

bool CMetroidMP1::IsSuckingEnergy() const {
  return mAttackState == kAttackState_Draining && !GetBodyCtrl()->IsFrozen();
}

bool CMetroidMP1::IsPirateValidTarget(const CSpacePirateMP1& pirate,
                                      const CStateManager& mgr) const {
  if (!mMetroidData.SparesPirates() && pirate.GetAttachedActor() == kInvalidUniqueId && !pirate.IsTrooper()) {
    const CHealthInfoMP1* health = pirate.GetHealthInfo(mgr);
    return health != nullptr && health->GetHP() > 0.f;
  }
  return false;
}

CVector3f CMetroidMP1::GetAttackTargetPos(const CStateManager& mgr) const {
  if (mAttackTarget != kInvalidUniqueId) {
    const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    if (mAttackTarget != player.GetUniqueId()) {
      if (const CActorMP1* actor =
              TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(GetAttackTargetId()))) {
        const CTransform4f locXf = actor->GetLocatorTransform(rstl::string_l(skPirateSuckJoint));
        const CVector3f locPos = locXf.GetTranslation();
        CVector3f result =
            actor->GetTranslation() +
            CVector3f(-0.f, locPos.GetY() * actor->GetModelData()->GetScale().GetX() + 0.4f, 0.f);
        return result;
      }
    } else {
      CVector3f pos = player.GetTranslation();
      if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
        pos += CVector3f(-0.f, -0.6f + player.GetEyeHeight(), 0.f);
      } else {
        pos = player.GetMorphBall()->GetBallToWorld().GetTranslation();
      }
      return pos;
    }
  }
  return GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
}

float CMetroidMP1::GetGrowthStage() const {
  if (mGrowthEnergy < mMetroidData.GetStage2GrowthEnergy()) {
    return 1.f + mGrowthEnergy / mMetroidData.GetStage2GrowthEnergy();
  }
  if (mGrowthEnergy < mMetroidData.GetExplosionGrowthEnergy()) {
    return 2.f +
           (mGrowthEnergy - mMetroidData.GetStage2GrowthEnergy()) /
               (mMetroidData.GetExplosionGrowthEnergy() - mMetroidData.GetStage2GrowthEnergy());
  }
  return 3.f;
}

float CMetroidMP1::GetDamageMultiplier() const {
  float result = 0.5f * (GetGrowthStage() - 1.f) + 1.f;
  return result;
}

bool CMetroidMP1::PreDamageSpacePirate(CStateManager& mgr) {
  if (mAttackTarget != kInvalidUniqueId) {
    if (CSpacePirateMP1* pirate =
            TCastToPtr< CSpacePirateMP1 >(GameLogicMP1(mgr).ObjectById(mAttackTarget))) {
      if (IsPirateValidTarget(*pirate, mgr) && pirate->AttachActorToPirate(GetUniqueId())) {
        const CDamageInfoMP1 info(CWeaponModeMP1(kWT_Power), pirate->GetXDamageThreshold() - 1.f, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                                  CDataEnumValue::Invalid(), true);
        GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), mAttackTarget, GetUniqueId(), info,
                                      NStateManagerLogicDefaults::default_damage_filter(),
                                        NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(),
                                      true);
        return true;
      }
    }
  }
  return false;
}

void CMetroidMP1::ApplyGrowth(float damage, CStateManager& mgr) {
  mGrowthEnergy += damage;
  const float scale = mMetroidData.GetStage2GrowthScale() - mScale3;
  const float energy = CMath::Clamp(0.f, mGrowthEnergy / mMetroidData.GetStage2GrowthEnergy(), 1.f);
  const float newScale = mScale3 + scale * energy;
  mScale1 = newScale;
  if (!IsSuckingEnergy()) {
    TakeDamage(CVector3f::skZeroVector, 0.f);
  }
}

void CMetroidMP1::SetUpPathFindBehavior(CStateManager& mgr) {
  mAttackPositionBlocked = false;
  if (GetSearchPath() != nullptr) {
    if (const CTeamAiRoleMP1* role =
            CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamAiManagerId, GetUniqueId())) {
      mDestPos = role->GetTeamPosition();
    } else {
      mDestPos = UpdateTeamPosition(mgr, CTeamAiRoleMP1(GetUniqueId()),
                           GameLogicMP1(mgr).GetPlayer()->GetTranslation());
    }
    const CVector3f targetPos = GetAttackTargetPos(mgr);
    const CVector3f delta = mDestPos - targetPos;
    if (delta.IsNormalizable()) {
      const float length = delta.Magnitude();
      const CVector3f direction = (1.f / length) * delta;
      TUniqueId hitId = kInvalidUniqueId;
      const CActorMP1* target = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget));
      TEntityList nearList;
      GameLogicMP1(mgr).BuildNearList(nearList, targetPos, direction, length, skSolidNearFilter, target);
      const CRayCastResultMP1 result =
          GameLogicMP1(mgr).RayWorldIntersection(hitId, targetPos, direction, length, skSolidFilter, nearList);
      if (result.IsValid()) {
        mDestPos = targetPos + 0.5f * (result.GetTime() * direction);
        mAttackPositionBlocked = true;
      }
    }
    mAttackPosition = mDestPos;
    CPatternedMP1::PathFind(mgr, kStateMsg_Activate, 0.f);
  }
}

void CMetroidMP1::ApplySeparationBehavior(CStateManager& mgr, float distance) {
  if (CScriptTeamAiMgrMP1* team = TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiManagerId))) {
    for (TMP1ObjectIterator< TListeningAiMP1List > it(
             GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
         IMP1EntityBaseGOC* object = it.Next();) {
      if (const CPatternedMP1* ai = TCastToConstPtr< CPatternedMP1 >(*object->GetEntityMP1())) {
        if (ai != this && ai->GetAreaId() == GetAreaId()) {
          const CVector3f separation =
              mSteeringBehaviors.Separation(*this, ai->GetTranslation(), 2.f * distance);
          if (separation.IsNonZero()) {
            BodyCtrl()->CommandMgr().DeliverCmd(
                CBCLocomotionCmdMP1(separation, CVector3f::skZeroVector, 1.f));
          }
        }
      }
    }
  }
}

void CMetroidMP1::ApplyForwardSteering(CStateManager& mgr, const CVector3f& destination) {
  const CVector3f position = GetTranslation();
  const CVector3f delta = destination - position;
  if (delta.MagSquared() > 4.f) {
    const CVector3f arrivalPos(GetTranslation().GetX(), destination.GetY(),
                               GetTranslation().GetZ());
    const CVector3f arrival = mSteeringBehaviors.Arrival(*this, arrivalPos, 0.5f);
    if (arrival.MagSquared() > 0.01f) {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 3.f));
    }
    if (const CPhysicsActorMP1* actor =
            TCastToConstPtr< CPhysicsActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
      const CVector3f move =
          mSteeringBehaviors.Pursuit(*this, destination, actor->GetVelocityWR(mgr), mgr);
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
    } else {
      const CVector3f move = mSteeringBehaviors.Seek(*this, destination);
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
    }
  } else if (ShouldTurn(mgr, 0.f) && mAttackTarget != kInvalidUniqueId) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackTarget))) {
      const CVector3f direction = actor->GetTranslation() - GetTranslation();
      if (direction.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
      }
    }
  }
}

void CMetroidMP1::ApplySplitGammas(CStateManager& mgr, float dt) {
  if (CMetroidMP1* other = TCastToPtr< CMetroidMP1 >(GameLogicMP1(mgr).ObjectById(mParent))) {
    const CVector3f delta = GetTranslation() - other->GetTranslation();
    const CVector3f right = -GetTransform().GetColumn(0);
    const float radius = mCollisionPrimitive->GetSphere().GetRadius();
    const float distance = delta.Magnitude();
    if (distance < 3.f * radius) {
      float separation = 3.f * radius - distance;
      const float timeRemaining = GetBodyCtrl()->GetAnimTimeRemaining();
      const float amount = timeRemaining > 0.f ? separation * dt / timeRemaining : separation;
      const CVector3f displacement = amount * right;
      const CVector3f impulse =
          GetMoveToORImpulseWR(mgr, GetTransform().TransposeRotate(displacement), dt);
      ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
      const CVector3f otherImpulse = other->GetMoveToORImpulseWR(
          mgr, other->GetTransform().TransposeRotate(-displacement), dt);
      other->ApplyImpulseWR(mgr, otherImpulse, CAxisAngle::ZeroRotation());
    }
  }
}

void CMetroidMP1::SwarmAdd(CStateManager& mgr) {
  if (mTeamAiManagerId != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* aiMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiManagerId))) {
      if (!aiMgr->IsPartOfTeam(GetUniqueId())) {
        aiMgr->JoinTeam(*this, CTeamAiRoleMP1::kTAR_Melee, CTeamAiRoleMP1::kTAR_Invalid,
                                CTeamAiRoleMP1::kTAR_Invalid);
      }
    }
  }
}

void CMetroidMP1::SwarmRemove(CStateManager& mgr) {
  if (mTeamAiManagerId != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* aiMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiManagerId))) {
      if (aiMgr->IsPartOfTeam(GetUniqueId())) {
        aiMgr->QuitTeam(GetUniqueId());
      }
    }
  }
}

bool CMetroidMP1::AttachToTarget(CStateManager& mgr) {
  if (mAttackTarget == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
    if (GameLogicMP1(mgr).GetPlayer()->AttachActorToPlayer(GetUniqueId(), false)) {
      CPlayerEnergyDrainMP1& drain = GameLogicMP1(mgr).GetPlayer()->PlayerEnergyDrain();
      drain.AddEnergyDrainSource(GetUniqueId(), 1.f);
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skSuckRumble, 1.f);
      return true;
    }
  } else {
    return PreDamageSpacePirate(mgr);
  }
  return false;
}

void CMetroidMP1::DetachFromTarget(CStateManager& mgr) {
  CActorMP1* target = nullptr;
  CVector3f direction = CVector3f::skForwardVector;
  CTransform4f xf = CTransform4f::skIdentity;
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (mAttackTarget == player.GetUniqueId()) {
    if (player.GetAttachedActor() == GetUniqueId()) {
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, skSuckRumble, 1.f);
      player.DetachActorFromPlayer();
      target = &player;
      if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
        direction = player.GetTransform().GetColumn(2);
        xf = player.GetTransform();
      } else {
        const CQuaternion rot = CQuaternion::Multiply(CQuaternion::YawRotation(CRelAngle::FromRadians(GetYaw())),
                                                      CQuaternion::YawRotation(CRelAngle::FromRadians(CMath::skPi)));
        const CMatrix3f mat = rot.BuildTransform();
        direction = mat * CVector3f::skForwardVector;
        xf = CTransform4f(mat, player.GetTranslation());
      }
      CPlayerEnergyDrainMP1& drain = GameLogicMP1(mgr).GetPlayer()->PlayerEnergyDrain();
      drain.RemoveEnergyDrainSource(GetUniqueId());
      mDetachPos = player.GetAimPosition(mgr, 0.f);
    }
  } else if (mAttackTarget != kInvalidUniqueId) {
    if (CSpacePirateMP1* pirate =
            TCastToPtr< CSpacePirateMP1 >(GameLogicMP1(mgr).ObjectById(mAttackTarget))) {
      if (pirate->GetAttachedActor() == GetUniqueId()) {
        pirate->DetachActorFromPirate();
        target = pirate;
        direction = pirate->GetTransform().GetColumn(2);
        xf = pirate->GetTransform();
        mDetachPos = GetTranslation();
      }
    }
  }
  SetupExitFaceHugDirection(target, mgr, direction, xf);
  mRestoreSolidCollision = mRestoreCharacterCollision = true;
}

void CMetroidMP1::SetupExitFaceHugDirection(CActorMP1* actor, CStateManager& mgr,
                                            const CVector3f& direction, const CTransform4f& xf) {
  if (actor == nullptr) {
    return;
  }
  if (mAttackState == kAttackState_Over || !HasModelData()) {
    return;
  }
  const float length = mLoopAttackDistance * GetModelData()->GetScale().GetX();
  CVector3f bestDirection = -GetTransform().GetColumn(2);
  float bestDistance = 0.f;
  static const float angles[] = {90.f, 135.f, 45.f, 180.f, 0.f, 225.f, 315.f, 270.f};
  for (uint i = 0; i < 8; ++i) {
    const float angle = (CMath::skPi / 180.f) * angles[i];
    const CVector3f localDirection(-(CMath::FastCosR(angle)), 0.f, CMath::FastSinR(angle));
    const CVector3f rayDirection = xf.Rotate(localDirection).AsNormalized();
    CVector3f start = actor->GetTranslation();
    start.SetY(GetTranslation().GetY());
    TUniqueId hitId = kInvalidUniqueId;
    TEntityList nearList;
    GameLogicMP1(mgr).BuildNearList(nearList, start, rayDirection, length, skExitNearFilter, this);
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayWorldIntersection(
        hitId, start, rayDirection, length, skExitFilter, nearList);
    if (!result.IsValid()) {
      bestDirection = rayDirection;
      bestDistance = length;
      CTransform4f testXf = GetTransform();
      testXf.AddTranslation(length * rayDirection);
      if (!NCollisionMP1::DetectStaticCollisionBoolean(mgr, mCollisionPrimitive, testXf, skExitFilter)) {
        break;
      }
    } else if (result.GetTime() > bestDistance) {
      bestDirection = rayDirection;
      bestDistance = result.GetTime();
    }
  }
  const CRelAngle maxAngle = CRelAngle::FromDegrees(360.f);
  const CQuaternion rot = CQuaternion::LookAt(
      CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()),
      CUnitVector3f(bestDirection.GetX(), bestDirection.GetY(), bestDirection.GetZ()), maxAngle);
  SetTransform(CQuaternion::Multiply(CQuaternion::FromMatrix(GetTransform()), rot).BuildTransform4f(GetTranslation()));
}

void CMetroidMP1::PreventWorldCollisions(float dt, CStateManager& mgr) {
  const float size = 2.f * mCollisionPrimitive->GetSphere().GetRadius();
  if (IsSuckingEnergy()) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const TUniqueId playerId = logic.GetPlayer()->GetUniqueId();
    if (playerId != mAttackTarget) {
      return;
    }
    CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(logic.ObjectById(playerId));
    if (actor == nullptr) {
      return;
    }
    float mass = 300.f;
    if (logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
      const float scale = CMath::FastMin(1.f, mEnergyDrainTime * 1.33f);
      mass = 300.f * (1.f - scale) + 7500.f * scale;
    }
    if (!NCollisionMP1::PushActorAwayFromWalls(mgr, *actor, dt, 0.25f, size, mass, 8, 0.5f)) {
      return;
    }
  } else if (mRestoreSolidCollision || mRestoreCharacterCollision) {
    mCollisionRestoreTime += dt;
    if (mCollisionRestoreTime > 6.f) {
      MassiveDeath(mgr, kPS_Yes);
    } else if (mRestoreSolidCollision && mCollisionRestoreTime > 0.25f) {
      PassCharacters(*this, mgr);
    }
    NCollisionMP1::PushActorAwayFromWalls(mgr, *this, dt, 0.25f, size, 15000.f, 8, 0.5f);
    return;
  }
  mCollisionRestoreTime = 0.f;
}

void CMetroidMP1::RestoreSolidCollision(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mRestoreSolidCollision &&
      !NCollisionMP1::DetectStaticCollisionBoolean(mgr, mCollisionPrimitive, GetTransform(), skSolidFilter)) {
    bool add = true;
    if (mDetachPos.IsNonZero()) {
      const CVector3f dir = GetTranslation() - mDetachPos;
      const float mag = dir.Magnitude();
      if (mag > 0.f) {
        const CRayCastResultMP1 result =
            logic.RayStaticIntersection(mDetachPos, (1.f / mag) * dir, mag, skSolidFilter);
        add = !result.IsValid();
      }
    }
    if (add) {
      AddMaterial(kMT_Solid, kMT_AIBlock, mgr);
      mRestoreSolidCollision = false;
    }
  }
  CMaterialFilterMP1 filter = GetMaterialFilter();
  const CMaterialListMP1 oldExclude = GetMaterialFilter().GetExcludeList();
  if (mRestoreCharacterCollision) {
    TEntityList nearList;
    const CMaterialFilterMP1 nearFilter =
        CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid, kMT_Player, kMT_Character));
    const float radius = mLoopAttackDistance * GetModelData()->GetScale().GetX();
    const CVector3f extent(radius, radius, radius);
    const CAABox box(GetTranslation() - extent, GetTranslation() + extent);
    logic.BuildNearList(nearList, box, nearFilter, this);
    if (!NCollisionMP1::DetectDynamicCollisionBoolean(mCollisionPrimitive, GetTransform(), nearList, mgr)) {
      mRestoreCharacterCollision = false;
      filter.ExcludeList().Remove(CMaterialListMP1(kMT_Character, kMT_Player));
    }
  }
  if (mMetroidData.PassesPlayerOnPlatform()) {
    if (logic.GetPlayer()->GetRidingMovingPlatform(mgr) || mRestoreCharacterCollision) {
      filter.ExcludeList().Add(kMT_Player);
    } else if (oldExclude.HasMaterial(kMT_Player)) {
      mRestoreCharacterCollision = true;
    }
  }
  if (oldExclude.HasMaterial(kMT_Player) != filter.GetExcludeList().HasMaterial(kMT_Player) ||
      oldExclude.HasMaterial(kMT_Character) != filter.GetExcludeList().HasMaterial(kMT_Character)) {
    SetMaterialFilter(mgr, filter);
  }
}

void CMetroidMP1::DisableSolidCollision(CStateManager& mgr, CMetroidMP1& target) { PassCharacters(target, mgr); }

bool CMetroidMP1::ShouldReleaseFromTarget(CStateManager& mgr) {
  if (GetBodyCtrl()->IsFrozen()) {
    return true;
  }
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (mAttackTarget == player.GetUniqueId()) {
    if (mEnergyDrained >= mMetroidData.GetMaxEnergyDrainAllowed() * GetDamageMultiplier() ||
        IsPlayerInFluid(mgr)) {
      return true;
    }
    if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
      return IsBetaMetroidAttackingPlayer(mgr);
    }
  } else if (mAttackTarget != kInvalidUniqueId) {
    const CSpacePirateMP1* pirate = TCastToPtr< CSpacePirateMP1 >(
        const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(mAttackTarget)));
    if (pirate != nullptr) {
      return pirate->AllEnergyDrained() || pirate->GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->IsDead();
    }
    return true;
  }
  return false;
}

void CMetroidMP1::SuckEnergyFromTarget(float dt, CStateManager& mgr) {
  mIsEnergyDrainVulnerable = false;
  if (mAttackTarget == kInvalidUniqueId) {
    UpdateEnergyAbsorptionState(dt);
    return;
  }
  switch (mAttackState) {
  case kAttackState_None:
    break;
  case kAttackState_Attached: {
    InterpolateToPosRot(mgr, 0.4f);
    CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    if (player.GetUniqueId() == mAttackTarget) {
      mMakingBigStrike = true;
      mDamageDur = 0.2f;
      GameLogicMP1(mgr).DeliverScriptMsg(&player, GetUniqueId(), kSM_Damage);
    }
    mEnergyDrainTime = 0.f;
    break;
  }
  case kAttackState_Draining: {
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mAttackTarget))) {
      if (CHealthInfoMP1* health = actor->HealthInfo(mgr)) {
        const float damage = dt * mMetroidData.GetEnergyDrainPerSec() * GetDamageMultiplier();
        mEnergyDrained += damage;
        CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
        if (mAttackTarget == player.GetUniqueId()) {
          const CDamageInfoMP1 info(CWeaponModeMP1(kWT_PoisonWater), damage, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                                  CDataEnumValue::Invalid(), true);
          player.SetNoDamageLoopSfx(true);
          GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), mAttackTarget, GetUniqueId(), info,
                                        NStateManagerLogicDefaults::default_damage_filter(),
                                        NStateManagerLogicDefaults::default_knockback_dir(),
                                        rstl::optional_object< CVector3f >(), false);
          player.SetNoDamageLoopSfx(false);
          mIsEnergyDrainVulnerable =
              player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed;
        } else {
          mIsEnergyDrainVulnerable = true;
          const CDamageInfoMP1 info(CWeaponModeMP1(kWT_Power), damage, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                                  CDataEnumValue::Invalid(), true);
          GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), mAttackTarget, GetUniqueId(), info,
                                        NStateManagerLogicDefaults::default_damage_filter(),
                                        NStateManagerLogicDefaults::default_knockback_dir(),
                                        rstl::optional_object< CVector3f >(), true);
        }
        if (GetGrowthStage() < 2.f) {
          ApplyGrowth(damage, mgr);
        }
      }
    }
    float blend = 0.95f;
    if (GameLogicMP1(mgr).GetPlayer()->GetUniqueId() == mAttackTarget) {
      const CPlayerMP1::EPlayerMorphBallStateMP1 morphState =
          GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState();
      if (morphState != CPlayerMP1::kMS_Unmorphed && morphState != CPlayerMP1::kMS_Morphed) {
        blend = 0.4f;
      }
      if (morphState == CPlayerMP1::kMS_Unmorphed) {
        const float magnitude = CMath::Clamp(
            0.f, __builtin_fabsf(CMath::FastSinR((CMath::skPi / 2.f) * mEnergyDrainTime)), 1.f);
        GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), magnitude,
                                                                        0.2f);
        if (GameLogicMP1(mgr).GetPlayer()->GetStaticTimer() < 0.2f) {
          GameLogicMP1(mgr).GetPlayer()->SetHudDisable(0.2f, 0.5f, 2.5f,
                                                       CPlayerMP1::EHudDisableType(0));
        }
      }
      mMakingBigStrike = true;
      mDamageDur = 0.2f;
    }
    InterpolateToPosRot(mgr, blend);
    mEnergyDrainTime += dt;
    break;
  }
  case kAttackState_Over: {
    const CQuaternion zRot = CQuaternion::YawRotation(CRelAngle::FromRadians(GetYaw()));
    const CQuaternion rot = CQuaternion::SlerpLocal(CQuaternion::FromMatrix(GetTransform()), zRot, 0.95f);
    SetTransform(rot.BuildNormalized().BuildTransform4f(GetTranslation()));
    break;
  }
  }
  UpdateEnergyAbsorptionState(dt);
}

void CMetroidMP1::InterpolateToPosRot(CStateManager& mgr, float dt) {
  CVector3f targetPos = CVector3f::skZeroVector;
  CQuaternion targetRot = CQuaternion::sNoRotation;
  ComputeSuckTargetPosRot(mgr, targetPos, targetRot);
  const CVector3f pos = CVector3f::Lerp(GetTranslation(), targetPos, dt);
  const CQuaternion rot = CQuaternion::SlerpLocal(CQuaternion::FromMatrix(GetTransform()), targetRot, dt);
  SetTranslation(pos);
  SetTransform(rot.BuildNormalized().BuildTransform4f(GetTranslation()));
}

bool CMetroidMP1::ShouldSpawnGammaMetroid() const {
  if (GetFlavorType() == kFT_Two && mParent == kInvalidUniqueId && mSpawnCount == 0) {
    if (mGrowthEnergy - mLastGrowthEnergy > 0.f &&
        mLastGrowthEnergy < mMetroidData.GetStage2GrowthEnergy() &&
        mGrowthEnergy >= mMetroidData.GetStage2GrowthEnergy()) {
      return mMetroidData.GetNumValidGammaModels() != 0;
    }
  }
  return false;
}

void CMetroidMP1::SpawnGammaMetroid(CStateManager& mgr) {
  const CMetroidDataMP1::EGammaFlavor firstFlavor =
      PickRandomGammaFlavor(mgr, CMetroidDataMP1::kGF_Invalid);
  const CMetroidDataMP1::EGammaFlavor secondFlavor = PickRandomGammaFlavor(mgr, firstFlavor);
  if (firstFlavor != CMetroidDataMP1::kGF_Invalid && secondFlavor != CMetroidDataMP1::kGF_Invalid) {
    const CAnimationParametersMP1 firstAnimation = *mMetroidData.GetSpawnedGammaAnimParms(firstFlavor);
    const CModelDataMP1 firstModel(mgr, *GetOwnerGOC(), AnimResOf(firstAnimation, CVector3f(mScale3, mScale3, mScale3)),
                                   CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(mActorParameters));
    mGammaType = firstFlavor;
    CMetroidDataMP1 firstData = mMetroidData;
    firstData.SetStartsInWall(false);
    firstData.SetStage2GrowthEnergy(skpGammaMetroidHP[mGammaType]);
    firstData.SetExplosionGrowthEnergy(2.f * firstData.GetStage2GrowthEnergy());
    SetModelData(firstModel, mgr);
    mGrowthEnergy = mLastGrowthEnergy = firstData.GetStage2GrowthEnergy();
    mScale1 = mScale2 = mScale3;
    PassCharacters(*this, mgr);
    mRestoreSolidCollision = mRestoreCharacterCollision = true;
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Locomotion) {
      BodyCtrl()->BodyStateInfo().SetState(pas::kAS_Locomotion);
    }
    const CAnimationParametersMP1 secondAnimation = *mMetroidData.GetSpawnedGammaAnimParms(secondFlavor);
    CMetroidDataMP1 secondData = firstData;
    secondData.SetStage2GrowthEnergy(skpGammaMetroidHP[secondFlavor]);
    secondData.SetExplosionGrowthEnergy(2.f * secondData.GetStage2GrowthEnergy());
    SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
    const TUniqueId id = CMetroidMP1GOC::CreateMetroidGameObject(
        mgr, true, GetOwnerGOC()->EntityGOC()->GetAreaId(), GetTransform(), mScale3, GetFlavorType(), secondAnimation,
        mPatternedInfo, mActorParameters, secondData, *GetOwnerGOC());
    if (CMetroidMP1* spawned = TCastToPtr< CMetroidMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      PassCharacters(*spawned, mgr);
      spawned->ApplyGrowth(secondData.GetStage2GrowthEnergy(), mgr);
      spawned->mGammaType = secondFlavor;
      spawned->mRestoreSolidCollision = spawned->mRestoreCharacterCollision = true;
      spawned->mScale1 = spawned->mScale2 = mScale3;
      spawned->mSkipsSelectTarget = true;
      ++mSpawnCount;
    }
  }
}

CMetroidDataMP1::EGammaFlavor
CMetroidMP1::PickRandomGammaFlavor(CStateManager& mgr, CMetroidDataMP1::EGammaFlavor previous) {
  rstl::reserved_vector< CMetroidDataMP1::EGammaFlavor, 4 > flavors;
  int result = CMetroidDataMP1::kGF_Invalid;
  for (int i = CMetroidDataMP1::kGF_Red; i <= CMetroidDataMP1::kGF_Yellow; ++i) {
    const CMetroidDataMP1::EGammaFlavor flavor = static_cast< CMetroidDataMP1::EGammaFlavor >(i);
    if (mMetroidData.GetSpawnedGammaAnimParms(flavor).valid()) {
      flavors.push_back(flavor);
    }
  }
  if (!flavors.empty()) {
    const int index = Area()->Random().RangeI(0, flavors.size() - 1);
    const CMetroidDataMP1::EGammaFlavor chosen = flavors[index];
    if (previous != chosen) {
      result = chosen;
    } else {
      if (index + 1 < flavors.size()) {
        result = flavors[index + 1];
      } else if (index - 1 >= 0) {
        result = flavors[index - 1];
      } else {
        result = chosen;
      }
    }
  }
  return static_cast< CMetroidDataMP1::EGammaFlavor >(result);
}

void CMetroidMP1::ComputeSuckTargetPosRot(CStateManager& mgr, CVector3f& pos,
                                          CQuaternion& rot) const {
  pos = GetTranslation();
  rot = CQuaternion::FromMatrix(GetTransform());
  if (mAttackTarget == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
    ComputeSuckPlayerPosRot(mgr, pos, rot);
  } else {
    ComputeSuckPiratePosRot(mgr, pos, rot);
  }
}

// Lying on its belly, turned around by yaw.
static inline CQuaternion SuckRotation(float yaw) {
  return CQuaternion::Multiply(CQuaternion::Multiply(CQuaternion::RollRotation(CRelAngle::FromRadians(0.f)),
                                                     CQuaternion::YawRotation(CRelAngle::FromRadians(yaw))),
                               CQuaternion::PitchRotation(CRelAngle::FromDegrees(89.9f)));
}

void CMetroidMP1::ComputeSuckPlayerPosRot(CStateManager& mgr, CVector3f& pos,
                                          CQuaternion& rot) const {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  pos = player.GetTransform().GetTranslation();
  const float scaleY = GetModelData()->GetScale().GetX();
  switch (player.GetMorphballTransitionState()) {
  case CPlayerMP1::kMS_Unmorphed: {
    const CQuaternion camRotation = CQuaternion::FromMatrix(
        GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetTransform());
    rot = CQuaternion::Multiply(camRotation, CQuaternion::YawRotation(CRelAngle::FromRadians(CMath::skPi)));
    const CMatrix3f camMatrix = camRotation.BuildTransform();
    const CVector3f forward = 1.f * (camMatrix * CVector3f::skForwardVector);
    const CVector3f up = (-0.6f * scaleY) * (camMatrix * CVector3f::skUpVector);
    pos += CVector3f(-0.f, player.GetEyeHeight(), 0.f) + up + forward;
    break;
  }
  case CPlayerMP1::kMS_Morphing: {
    const float height = ComputeMorphingPlayerSuckUpPos(player);
    pos += CVector3f(-0.f, 0.4f + height, 0.f);
    pos += 0.5f * player.GetTransform().GetColumn(2) -
           GetTransform().GetColumn(1) * player.GetMorphBall()->GetBallRadius();
    rot = CQuaternion::Multiply(CQuaternion::FromMatrix(player.GetTransform()), SuckRotation(CMath::skPi));
    break;
  }
  case CPlayerMP1::kMS_Unmorphing: {
    const float height = ComputeMorphingPlayerSuckUpPos(player);
    pos += CVector3f(-0.f, 0.4f + height, 0.f);
    pos += 0.5f * player.GetTransform().GetColumn(2) -
           GetTransform().GetColumn(1) * player.GetMorphBall()->GetBallRadius();
    rot = CQuaternion::Multiply(CQuaternion::FromMatrix(player.GetTransform()), SuckRotation(CMath::skPi));
    const float morphT = player.GetMorphFactor();
    if (morphT > 0.75f) {
      const CQuaternion camRotation = CQuaternion::FromMatrix(
          GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetTransform());
      const CQuaternion targetRotation =
          CQuaternion::Multiply(camRotation, CQuaternion::YawRotation(CRelAngle::FromRadians(CMath::skPi)));
      const CMatrix3f camMatrix = camRotation.BuildTransform();
      const CVector3f forward = 1.f * (camMatrix * CVector3f::skForwardVector);
      const CVector3f up = (-0.6f * scaleY) * (camMatrix * CVector3f::skUpVector);
      const CVector3f targetPos = player.GetTransform().GetTranslation() +
                                  CVector3f(-0.f, player.GetEyeHeight(), 0.f) + up + forward;
      const float t = (morphT - 0.75f) / 0.25f;
      rot = CQuaternion::SlerpLocal(rot, targetRotation, t);
      pos = CVector3f::Lerp(pos, targetPos, t);
    }
    break;
  }
  case CPlayerMP1::kMS_Morphed: {
    pos += (2.f * player.GetMorphBall()->GetBallRadius() + 0.f) * CVector3f::skUpVector;
    pos -= (scaleY * GetTransform().GetColumn(1)) * player.GetMorphBall()->GetBallRadius();
    rot = SuckRotation(GetYaw());
    break;
  }
  }
}

void CMetroidMP1::ComputeSuckPiratePosRot(CStateManager& mgr, CVector3f& pos,
                                          CQuaternion& rot) const {
  if (const CActorMP1* actor =
          TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(GetAttackTargetId()))) {
    const CTransform4f headXf = actor->GetLocatorTransform(rstl::string_l(skPirateSuckJoint));
    const CTransform4f rootXf = actor->GetLocatorTransform(rstl::string_l(skPirateSuckRot));
    const CVector3f localPos = headXf.GetTranslation() - rootXf.GetColumn(1) * 0.5f;
    const CVector3f scaledPos = ScaledByModel(localPos, actor->GetModelData()->GetScale().GetX());
    pos = actor->GetTranslation() + actor->GetTransform().Rotate(scaledPos);
    pos += 0.3f * actor->GetTransform().Rotate(rootXf.GetColumn(2));
    const CQuaternion rotation = CQuaternion::FromMatrix(actor->GetTransform() * rootXf);
    rot = CQuaternion::Multiply(rotation, CQuaternion::YawRotation(CRelAngle::FromRadians(CMath::skPi)));
  }
}

float CMetroidMP1::ComputeMorphingPlayerSuckUpPos(const CPlayerMP1& player) const {
  float height = 0.f;
  if (player.HasModelData()) {
    for (uint i = 0; i < 17; ++i) {
      const CTransform4f xf = player.GetLocatorTransform(rstl::string_l(skJointNameList[i]));
      const float jointZ = xf.GetTranslation().GetY();
      const float jointHeight = jointZ * player.GetModelData()->GetScale().GetX();
      if (jointHeight > height) {
        height = jointHeight;
      }
    }
  }
  return height;
}

bool CMetroidMP1::IsTargetGettingSucked(const CStateManager& mgr) const {
  if (const CActorMP1* actor =
          TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(GetAttackTargetId()))) {
    if (GameLogicMP1(mgr).GetPlayer()->GetUniqueId() == mAttackTarget) {
      const TUniqueId attachedActor = GameLogicMP1(mgr).GetPlayer()->GetAttachedActor();
      if (attachedActor != kInvalidUniqueId && attachedActor != GetUniqueId()) {
        return true;
      }
    } else if (const CSpacePirateMP1* pirate =
                   TCastToPtr< CSpacePirateMP1 >(const_cast< CActorMP1* >(actor))) {
      if (pirate->GetAttachedActor() != kInvalidUniqueId &&
          pirate->GetAttachedActor() != GetUniqueId()) {
        return true;
      }
    }
  }
  return false;
}

bool CMetroidMP1::IsBetaMetroidAttackingPlayer(const CStateManager& mgr) const {
  if (const CScriptTeamAiMgrMP1* const aiMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mTeamAiManagerId))) {
    const rstl::vector< TUniqueId >& attackers = aiMgr->GetProjectileAttackers();
    if (attackers.size() != 0u) {
      for (auto it = (attackers.begin()); it != attackers.end(); ++it) {
        if (TCastToPtr< CMetroidBetaMP1 >(
                const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(*it))) != nullptr) {
          return true;
        }
      }
    }
  }
  return false;
}

CVector3f CMetroidMP1::UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                 const CVector3f& aimPos) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CTransform4f& xf = GetTransform();
  const float range = 0.5f * (mMinAttackRange + mMaxAttackRange);
  if (player.GetUniqueId() == GetAttackTargetId()) {
    if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
      const CVector3f offset = GetTranslation() - player.GetTranslation();
      const CVector3f direction(offset.GetX(), 0.f, offset.GetZ());
      const CVector3f& face = direction.IsNormalizable() ? direction.AsNormalized()
                                                         : player.GetTransform().GetColumn(2);
      const float height = 0.5f + player.GetTranslation().GetY();
      CVector3f result = player.GetTranslation() + range * face;
      result.SetY(height);
      return result;
    }
    const CVector3f forward = player.GetTransform().GetColumn(2);
    const float height = 0.5f + aimPos.GetY();
    CVector3f result = aimPos + range * forward;
    result.SetY(height);
    return result;
  }
  CVector3f result = xf.GetTranslation();
  if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(
                 GameLogicMP1(mgr).GetObjectById(GetAttackTargetId()))) {
    const CVector3f offset = GetTranslation() - actor->GetTranslation();
    const CVector3f direction(offset.GetX(), 0.f, offset.GetZ());
    const CVector3f& face =
        direction.IsNormalizable() ? direction.AsNormalized() : actor->GetTransform().GetColumn(2);
    const float height = 0.5f + actor->GetTranslation().GetY();
    result = actor->GetTranslation() + range * face;
    result.SetY(height);
  }
  return result;
}

bool CMetroidMP1::IsPlayerInFluid(const CStateManager& mgr) const {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (player.IsInFluid()) {
    if (player.InFluidId() != kInvalidUniqueId) {
      const float aimZ = player.GetAimPosition(mgr, 0.f).GetY();
      if (const CScriptWaterMP1* water = TCastToConstPtr< CScriptWaterMP1 >(
              GameLogicMP1(mgr).GetObjectById(player.InFluidId()))) {
        return aimZ < water->GetTriggerBoundsWR().GetMaxPoint().GetY();
      }
    }
    return true;
  }
  return false;
}

void CMetroidMP1::UpdateAILogicTimers(float dt, CStateManager& mgr) {
  if (IsTargetGettingSucked(mgr)) {
    mAttackChance = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
  } else if (mAttackChance > 0.f) {
    const float delta =
        GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed
            ? 2.f * dt
            : dt;
    mAttackChance -= delta;
  }
}

bool CMetroidMP1::CanStartAttack(CStateManager& mgr) const {
  if (mAttackChance <= 0.f) {
    const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    if (mAttackTarget == player.GetUniqueId()) {
      if (IsPlayerInFluid(mgr) ||
          (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed &&
           player.GetMorphBall()->GetSpiderBallState() == CMorphBallMP1::kSBS_Active)) {
        return false;
      }
      if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
        const float size = 2.f * mCollisionPrimitive->GetSphere().GetRadius();
        if (!NCollisionMP1::CanPushActorAwayFromWalls(mgr, player, 1.35f, size, 0.7f)) {
          return false;
        }
      } else if (IsBetaMetroidAttackingPlayer(mgr)) {
        return false;
      }
    }
    const CEntityMP1* target = GameLogicMP1(mgr).GetObjectById(mAttackTarget);
    if (target != nullptr && target->GetAreaId() == GetAreaId()) {
      return !IsTargetGettingSucked(mgr);
    }
  }
  return false;
}

CPathFindSearchAdapterMP1* CMetroidMP1::GetSearchPath() { return &mPathFindSearch; }

bool CMetroidMP1::IsListening() const { return true; }
