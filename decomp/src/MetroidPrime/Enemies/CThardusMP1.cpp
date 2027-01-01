#include "MetroidPrime/Enemies/CThardusMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPTProxy.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CDestroyableRockMP1RuntimeGOC.hpp"
#include "MetroidPrime/Components/CIceAttackProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/CThardusMP1GOC.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CDestroyableRockMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionUtilsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CThardusRockProjectileMP1.hpp"
#include "MetroidPrime/HUD/CHUDMemoParmsMP1.hpp"
#include "MetroidPrime/HUD/CSamusHudMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/Components/Entities/CRepulsorMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NScriptObjectHelper.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDistanceFogMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTimerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CBombMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

const float CThardusMP1::skTurnThreshold = 0.5235988f;
const float CThardusMP1::skMeleeAttackRange = 10.f;
const int CThardusMP1::skMaxConsecutiveMeleeAttacks = 1;
const int CThardusMP1::skMaxConsecutiveRangedAttacks = 20000;
const int CThardusMP1::skMinConsecutiveRangedAttacks = 20000;
const float CThardusMP1::skStagingPointProximityThreshold = 10.f;
const float CThardusMP1::skPlayerDirectionVelocityDotThreshold = 0.9f;
const float CThardusMP1::skRockProjectileDownwardOffset = 7.f;
const float CThardusMP1::skRockProjectileAttackDelayTime = 0.4f;
const float CThardusMP1::skRockProjectileGetupDelayTime = 0.5f;
const int CThardusMP1::skDeadRocksNeededToTriggerStorm = 3;
const float CThardusMP1::skMaxGroundShakeRadius = 125.f;
const float CThardusMP1::skGroundShakeDuration = 1.f;
const float CThardusMP1::skGroundShakeAmount = 1.25f;
const float CThardusMP1::skDistanceFromWallBeforeTurning = 20.f;
const int CThardusMP1::skNumWaypointsToFollow = 3;
const float CThardusMP1::skMinimumDistanceToWaypoint = 5.f;
const CVector3f CThardusMP1::skThardusRayCastOffset(-0.f, 10.f, 0.f);
const float CThardusMP1::skIceWaveProbability = 0.4f;
const float CThardusMP1::skIceWaveProbabilityForBall = 0.75f;
const float CThardusMP1::skRockProjectileProbability = 0.4f;
const float CThardusMP1::skChanceToRepeatRangedAttack = 0.3f;
const float CThardusMP1::skEnragedAnimSpeedScalar = 1.f;
const float CThardusMP1::skRollingShakeTime = 0.3f;
const float CThardusMP1::skRollingShakeDuration = 0.25f;
const float CThardusMP1::skRollingShakeAmount = 0.75f;
const float CThardusMP1::skAttackDelayTime = 0.75f;
const float CThardusMP1::skMinDistanceToWaypoint = 5.f;
const float CThardusMP1::skEffectScaleModifier = 2.f;
const float CThardusMP1::skMaxRockProjectileLeftOffset = 2.5f;
const float CThardusMP1::skMinNumRockProjectilesNormal = 2.f;
const int CThardusMP1::skMaxNumRockProjectilesNormal = 3;
const float CThardusMP1::skMinNumRockProjectilesEnraged = 5.f;
const float CThardusMP1::skSplineLookAhead = 10.f;
const int CThardusMP1::skMaxRumbleScriptEffects = 16;
const float CThardusMP1::skThermalFlashRampUpTime = 0.25f;
const float CThardusMP1::skThermalFlashRampDownTime = 2.f;
const float CThardusMP1::skThermalFlashFullTimeRockShot = 0.5f;
const float CThardusMP1::skThermalFlashFullTimeRockExplodes = 10.f;
const float CThardusMP1::skShockwaveRadius = 10.f;
const float CThardusMP1::skShockwaveKnockbackPower = 10.f;
const float CThardusMP1::skChanceForShockwave = 0.5f;
const float CThardusMP1::skThermalHeatThardus = 0.05f;
const float CThardusMP1::skThermalHeatCurrentRock = 0.8f;
const float CThardusMP1::skThermalHeatOtherRocks = 0.05f;
const float CThardusMP1::skThermalHeatExposedRock = 1.5f;
const float CThardusMP1::skSlowDownDist = 0.f;
const float CThardusMP1::skPlayerGunDisableTime = 1.f;
const int CThardusMP1::skMaxPickupWaypoints = 16;
const int CThardusMP1::skMinPickupsPerRumble = 2;
const int CThardusMP1::skMaxPickupsPerRumble = 3;
const float CThardusMP1::skMinPickupDistanceToPlayer = 10.f;
const float CThardusMP1::skStompRadius = 10.f;
const float CThardusMP1::skStompGroundBaseForce = 25.f;
const float CThardusMP1::skStompGroundUpForce = 40.f;
const float CThardusMP1::skStompGroundRadialForce = 12.5f;
const float CThardusMP1::skMaxRepeatRangedAttacks = 2.f;
const float CThardusMP1::skChanceToRollWhileEnraged = 0.3f;
const uchar CThardusMP1::skMaxBoostballHints = 1;

const char* const CThardusMP1::skDamageableRockJointNameList[7] = {
    "R_knee",           "R_forearm", "L_elbow", "L_hip", "R_collar_BigRock_SDK",
    "collar_rock4_SDK", "Neck_1"};
// Used instead of the ones above for the rocks whose joint here is in the model.
const char* const CThardusMP1::skOverrideDamageableRockJointNameList[7] = {
    "R_hip_rock2_attach", "", "", "", "", "", ""};
const char* const CThardusMP1::skDamageableRockCollisionJointNameList[7] = {
    "R_knee",
    "R_Elbow_Collision_LCTR",
    "L_Elbow_Collision_LCTR",
    "L_Knee_Collision_LCTR",
    "R_Back_Rock_Collision_LCTR",
    "L_Back_Rock_Collision_LCTR",
    "Head_Collision_LCTR"};
const char* const CThardusMP1::skOverrideDamageableRockCollisionJointNameList[7] = {
    "R_hip_rock2_attach", "", "", "", "", "", ""};
const CThardusMP1::SRockProjectileOffset CThardusMP1::skRockProjectileOffsets[6] = {
    {"", 0.f, 11.f, 0.f}, {"", 0.f, 9.f, 0.f}, {"", 0.f, 7.f, 0.f},
    {"", -3.f, 9.f, 0.f}, {"", 4.f, 7.f, 0.f}, {"", -4.f, 8.f, 0.f}};
const CPatternedCollisionUtilsMP1::SSphereJointInfo
    CThardusMP1::skDamageableSphereJointInfoList[7] = {{"R_knee", 1.f},
                                                       {"R_Elbow_Collision_LCTR", 1.5f},
                                                       {"L_Elbow_Collision_LCTR", 1.5f},
                                                       {"L_Knee_Collision_LCTR", 1.f},
                                                       {"R_Back_Rock_Collision_LCTR", 2.5f},
                                                       {"L_Back_Rock_Collision_LCTR", 1.75f},
                                                       {"Head_Collision_LCTR", 1.5f}};
const CPatternedCollisionUtilsMP1::SSphereJointInfo
    CThardusMP1::skOverrideDamageableSphereJointInfoList[7] = {{"R_hip_rock2_attach", 1.f},
                                                               {"", 0.f},
                                                               {"", 0.f},
                                                               {"", 0.f},
                                                               {"", 0.f},
                                                               {"", 0.f},
                                                               {"", 0.f}};
const CPatternedCollisionUtilsMP1::SSphereJointInfo
    CThardusMP1::skNonDamageableSphereJointInfoList[5] = {{"R_Shoulder_Collision_LCTR", 0.75f},
                                                          {"L_Shoulder_Collision_LCTR", 0.75f},
                                                          {"Spine_Collision_LCTR", 0.75f},
                                                          {"R_Hand_Collision_LCTR", 2.25f},
                                                          {"L_Hand_Collision_LCTR", 2.f}};
const CPatternedCollisionUtilsMP1::SAABoxJointInfo CThardusMP1::skAABoxJointInfoList[2] = {
    {"R_Foot_Collision_LCTR", 3.f, 3.f, 1.f}, {"L_Foot_Collision_LCTR", 3.f, 2.f, 3.f}};
const CStringHashedCase CThardusMP1::skHeadRockNameStr(rstl::string_l("Neck_1"));
const CHealthInfoMP1 CThardusMP1::skNonDestroyableRockHealthInfo(1000000.f, 10.f);

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

static const CIncludeExcludeCollisionFilterMP1 skRockFilter(CMaterialFilterMP1::skPassEverything);
static const CIncludeExcludeCollisionFilterMP1
    skIceFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));
static const CIncludeExcludeCollisionFilterMP1 skRollFilter(
    CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Wall, kMT_Floor, kMT_Ceiling)));

// In the game the rocks are in this file too, and this function is inlined below. The others of the class are in
// CDestroyableRockMP1.cpp.
void CDestroyableRockMP1::UsePhazonModel(CStateManager& mgr) {
  SetModelData(*mPhazonModel, mgr);
  mUsePhazonModel = true;
}

static inline CVector2f Flat(const CVector3f& v) { return CVector2f(v.GetX(), v.GetZ()); }
static inline CVector2f operator-(const CVector2f& a, const CVector2f& b) {
  return CVector2f(a.GetX() - b.GetX(), a.GetY() - b.GetY());
}

// The effects of a hit aren't shown while the thermal visor is blinded.
static inline bool IsFlashHidden(CStateManager& mgr, int flashState) {
  return GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Thermal ||
         (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal &&
          flashState != 3);
}

void CThardusMP1::RenderThermalSpot(const CStateManager& mgr, float t) const {
  CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
  const float scale = 45.f * t;
  const CVector3f pos = mCurrentRockPos;
  const CTransform4f& camera =
      GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr).GetTransform();
  const CVector3f right = scale * camera.GetColumn(0);
  const CVector3f up = scale * camera.GetColumn(1);
  const float exposure = mgr.SceneManager()->GetPostFXManager()->GetInverseExposure(kEU_Auto);
  const CColor4f color = CColor4f::ScaleRGB(CColor4f(1.f, 1.f, 1.f, t), exposure);
  mGeometry->BeginDrawRequest(kPrim_TriangleStrip, 4, kCM_None, kBM_Alpha, kDM_Always,
                              CTransform4f::skIdentity, mFlareTexture);
  mGeometry->SetTextureModColor(color);
  mGeometry->AddVertex(pos - right + up, CVector2f(0.f, 1.f), skWhite);
  mGeometry->AddVertex(pos - right - up, CVector2f(0.f, 0.f), skWhite);
  mGeometry->AddVertex(pos + right + up, CVector2f(1.f, 1.f), skWhite);
  mGeometry->AddVertex(pos + right - up, CVector2f(1.f, 0.f), skWhite);
  mGeometry->EndDrawRequest(state, 0, CStreamedGeometrySceneNodeMPTProxy::kUFBTO_No,
                            CStreamedGeometrySceneNodeMPTProxy::kUDTM_No);
}

CThardusMP1::CThardusMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                         const CModelDataMP1& mData, const CActorParametersMP1& actParms,
                         const CPatternedInfoMP1& pInfo, bool p7,
                         const rstl::vector< CModelDataMP1 >& models1,
                         const rstl::vector< CModelDataMP1 >& models2, CObjectId p10, CObjectId p11,
                         CObjectId p12, CObjectId p13, float f1, float f2, float f3, float f4,
                         float f5, float f6, CObjectId p20, CObjectId p21, CObjectId p22,
                         CObjectId p23, CObjectId p24, CObjectId p25,
                         const SPlayerFrozenStateDataShip1& p26, CObjectId p27, CObjectId p28,
                         CObjectId p29, CObjectId p30, CObjectId p31, CObjectId p32, CObjectId p33)
: CPatternedMP1(kPA_Thardus, kFT_Zero, info, xf, mData, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Large)
, x7f0_(0)
, x7f4_(kInvalidUniqueId)
, x7f8_(0)
, x7fc_(0)
, x88c_(1)
, mHeardPlayer(false)
, x898_(models1)
, x8a8_(models2)
, mStateProg(-1)
, mProjectileId(kInvalidUniqueId)
, x8dc_(p10)
, x8ec_(p11)
, x8fc_(p12)
, mProjectileEditorId(kInvalidEditorId)
, x940_(p13)
, x960_(kTS_Invalid)
, mCurrentRock(0)
, x968_(0.f, 1.f)
, x970_(-1)
, x974_(-1)
, x978_(0)
, x9c0_(false)
, x9c1_(false)
, x9c4_(0)
, x9c8_(1.f)
, x9cc_(f1)
, x9d0_(f2)
, x9d8_(f3)
, x9dc_(f4)
, x9e0_(f5)
, x9e4_(f6)
, mParticleData(mgr)
, xa30_(NParticleUtilsMP1::build_gen_description(p20, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xa50_(NParticleUtilsMP1::build_gen_description(p21, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xa70_(NParticleUtilsMP1::build_gen_description(p22, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xa90_(p23)
, xaa0_(p24)
, xab0_(p25)
, xac0_(p26)
, xb00_(0)
, xb04_(skRollingShakeTime)
, xb58_(CVector3f::skForwardVector)
, xb64_(p27)
, xb74_(p28)
, xb84_(p29)
, xb94_(p30)
, mStartTransform(CTransform4f::skIdentity)
, xbd4_(0)
, xbf8_(0.f)
, xbfc_(skThermalFlashFullTimeRockExplodes)
, mThermalFlashState(0)
, xc08_(false)
, xc0c_(CVector3f::skZeroVector)
, xc18_(CVector3f::skZeroVector)
, xc24_(CVector3f::skZeroVector)
, mPathFindSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, xd38_(false)
, xd3c_(CVector3f::skZeroVector)
, xd48_(CVector3f::skZeroVector)
, xd54_(false)
, xd68_(false)
, xd69_(false)
, mCurrentRockId(kInvalidUniqueId)
, mCurrentRockPos(CVector3f::skZeroVector)
, xdb0_(false)
, xdb1_(false)
, xdb2_(false)
, xdb3_(false)
, xdb4_(false)
, xdb5_(true)
, xdb8_(0)
, xdbc_(skChanceToRepeatRangedAttack)
, mInitialized(false)
, xdc5_(false)
, xdc8_(CVector3f::skZeroVector)
, mDoCodeTrigger(false)
, xdd5_(0)
, xdd6_(false)
, xdd8_(0)
, mBallRollNode(-1)
, xde0_(false)
, xde4_(CVector3f::skForwardVector)
, xdf0_(p32)
, xe00_(p33)
, xe10_(false) {
  SetDoTargetDistanceTest(false);
  SetAngularDisabled(true);
  xbd8_.reserve(6);
  mTimers.reserve(16);
  SetPatternedHot(true);
  SetThermalHeat(skThermalHeatThardus);
  SetBaseDamageMag(skThermalHeatThardus);
  mWaypoints.reserve(16);
  const CGameArea* area = info.GetOwner()->EntityGOC()->GetArea();
  if (gpResourceStore != nullptr) {
    mFlareTexture = gpResourceStore->GetObj(
        NTextureFormat::build_texture_tag(p31, CObjectId(area->GetAssetId())));
    mFlareTexture->Lock();
  }
  mGeometry.reset(CStreamedGeometrySceneNodeMPTProxy::Build(
      area->GetSceneProxy(), "CThardusMP1_StreamedGeoProxy",
      CTransform4f::skIdentity, true, CStreamedGeometrySceneNodeMPTProxy::kST_Flare));
  // a member of the proxy that nobody has named yet
  reinterpret_cast< short* >(mGeometry.get())[0x92 / 2] = 10;
  mStateControlledMassiveDeath = false;
  KnockBackCtrl().EnableKnockBackPhysics(false);
  Set_x1a8_29(false);
  SetDrawShadow(p7);
  if (Shadow() != nullptr) {
    NSimpleShadow::setup_for_anchor_sampled_mode(*Shadow(), 6.f, -4.f, 2.f);
    Shadow()->SetDepthBiasPushMeters(-0.02f);
  }
  if (const CChar* character = GetCharacter()) {
    mBallRollNode = character->GetNodeIdByName(string_hashed_case_l("Ball_roll.X"), NAnim::kAS_Any);
  }
}

CThardusMP1::~CThardusMP1() {}

void* CThardusMP1::TypesMatch(int type) const {
  if (type == kTI_CThardusMP1) {
    return const_cast< CThardusMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CThardusMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Action:
    if (!mHeardPlayer) {
      mHeardPlayer = true;
    }
    break;
  case kSM_Registered: {
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    const uint count = x898_.size();
    mDestroyableRocks.reserve(count);
    mDestroyedRocks.reserve(count);
    mRockHealths.reserve(count);
    for (uint i = 0; i < count; ++i) {
      const float health = i == count - 1 ? 2.f * x9e0_ : x9e0_;
      const rstl::string joint = rstl::string_l(GetDamageableRockJointName(i));
      const CDamageVulnerabilityMP1 vulnerability(
          kVN_Normal, kVN_Deflect, kVN_Normal, kVN_Normal, kVN_Normal, kVN_Normal, kVN_Normal,
          kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect,
          kVN_Deflect, kDT_Ricochet);
      const CActorParametersMP1 params(
          CLightParametersMP1(), CScannableParametersMP1(CObjectId::Invalid()),
          CActorParametersMP1::TModelIds(CObjectId::Invalid(), CObjectId::Invalid()),
          CActorParametersMP1::TModelIds(CObjectId::Invalid(), CObjectId::Invalid()),
          CObjectId::Invalid(), CVisorParametersMP1::None(), true, 0.f, 0.f, false, true, false,
          false, false, false, false, 1.f, 1.f, 0.f, NGameWater::EWaterSortType(0));
      const TUniqueId rockId = CDestroyableRockMP1RuntimeGOC::CreateDestroyableRockGameObject(
          true, mgr, joint, GetOwnerGOC()->EntityGOC()->GetAreaId(), CTransform4f::skIdentity,
          x898_[i], 0.f, CHealthInfoMP1(health, 0.f), vulnerability, GetMaterialList(), x940_,
          params, x8a8_[i], CDestroyableRockMP1::kOT_Yes);
      mDestroyableRocks.push_back(rockId);
      mDestroyedRocks.push_back(false);
      mRockHealths.push_back(health);
    }
    AddMaterial(kMT_ScanPassthrough, mgr);
    AddMaterial(kMT_CameraPassthrough, mgr);
    RemoveMaterial(kMT_Orbit, mgr);
    RemoveMaterial(kMT_Target, mgr);
    InitializeCollisionManagers(mgr);
    BodyCtrl()->SetFallState(pas::kFS_Two);
    BodyCtrl()->Activate(mgr);
    BodyCtrl()->BodyStateInfo().SetLocoAnimChangeAtEndOfAnimOnly(true);
    SetThardusState(kTS_Zero, mgr);
    ComputeNumberOfRangedAttacks(mgr);
    AddMaterial(kMT_RadarObject, mgr);
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(CMaterialListMP1(kMT_Player, kMT_Character, kMT_CollisionActor));
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));
    break;
  }
  case kSM_Deleted: {
    mRockColliders->Destroy(mgr);
    x8c8_->Destroy(mgr);
    x8d0_->Destroy(mgr);
    const uint rockCount = mDestroyableRocks.size();
    for (uint i = 0; i < rockCount; ++i) {
      GameLogicMP1(mgr).DeleteObjectRequest(mDestroyableRocks[i]);
    }
    mGeometry.reset();
    x898_.clear();
    x8a8_.clear();
    break;
  }
  case kSM_InitializedInArea:
    if (!mInitialized) {
      mInitialized = true;
      SetMass(mgr, 100000.f);
      mStartTransform = GetTransform();
      const SConnectionList& connections = GetConnectionList();
      const uint count = connections.size();
      for (uint i = 0; i < count; ++i) {
        const SConnection& connection = connections[i];
        const TUniqueId id = GameLogicMP1(mgr).GetIdForScript(connection.mTarget);
        if (id != kInvalidUniqueId) {
          if (connection.mEvent == TranslateScriptStateToEvent(kSS_Patrol, true)) {
            if (CScriptWaypointMP1* waypoint =
                    TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
              rstl::reserved_vector< TUniqueId, 16 > waypoints;
              GetWaypoints(*waypoint, mgr, waypoints);
              mPatrolWaypoints.push_back(waypoints);
            } else if (CThardusRockProjectileMP1* projectile =
                           TCastToPtr< CThardusRockProjectileMP1 >(
                               GameLogicMP1(mgr).ObjectById(id))) {
              mProjectileId = id;
              mProjectileEditorId =
                  projectile->GetOwnerGOC()->EntityGOC()->GetInstanceData().mEditorId;
              projectile->SetActive(false);
            } else if (TCastToConstPtr< CRepulsorMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
              mRepulsors.push_back(id);
            }
          } else if (connection.mEvent == TranslateScriptStateToEvent(kSS_Zero, true)) {
            if (id != kInvalidUniqueId) {
              if (CScriptWaypointMP1* waypoint =
                      TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
                mWaypoints.push_back(id);
                waypoint->SetActive(false);
              }
            }
          } else if (connection.mEvent == TranslateScriptStateToEvent(kSS_Dead, true)) {
            if (TCastToConstPtr< CScriptTimerMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
              mTimers.push_back(id);
            }
          }
        }
      }
      mPathFindSearch.SetArea(GameLogicMP1(mgr).AreaGameLogic(GetAreaId())->GetPathArea());
    }
    break;
  case kSM_Touched: {
    if (CCollisionActorMP1* collider =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      const TUniqueId touchedId = collider->GetLastTouchedObject();
      if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(GameLogicMP1(mgr).ObjectById(touchedId))) {
        if (mCurDamageRemTime <= 0.f) {
          float multiplier = 1.f;
          CVector3f direction = CVector3f::skForwardVector;
          if (x960_ == kTS_Retreat) {
            multiplier = 2.f;
            if (Area()->Random().Next() % 2 != 0) {
              direction = CVector3f::skLeftVector;
            } else {
              direction = CVector3f::skRightVector;
            }
            if (xe00_ != CObjectId::Invalid()) {
              const CVector3f center =
                  GetLctrTransform(rstl::string_l("center_LCTR")).GetTranslation();
              const CVector3f position = player->GetBoundingBox().ClampToBox(center);
              ProcessSoundEvent(xe00_, 0, 1.f, 0, 0.1f, 1000.f, 20, 127, CVector3f::skZeroVector,
                                position, GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr,
                                kTU_No);
            }
          }
          if (GameLogicMP1(mgr).GetPlayer()->GetFrozenState()) {
            GameLogicMP1(mgr).GetPlayer()->BreakFrozenState(mgr);
          }
          direction = GetTransform().BuildMatrix3f() * direction;
          const CDamageInfoMP1 damage = GetContactDamage();
          GameLogicMP1(mgr).ApplyDamage(
              mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
              CDamageInfoMP1(damage.GetWeaponMode(), multiplier * damage.GetDamage(),
                             damage.GetRadius(), damage.GetKnockBackPower(), CObjectId::Invalid(),
                             1.f, CDataEnumValue::Invalid(), false),
              CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid),
                                                     CMaterialListMP1()),
              x960_ == kTS_Retreat ? static_cast< const CVector3f& >(direction)
                                   : CVector3f::skZeroVector,
              rstl::optional_object< CVector3f >(), true);
          mCurDamageRemTime = mDamageWaitTime;
        }
      } else if (TCastToConstPtr< CBombMP1 >(GameLogicMP1(mgr).GetObjectById(touchedId))) {
        if (x960_ == kTS_Retreat && xdb4_) {
          ExposeDestroyableRock(mgr, mCurrentRock);
        }
      }
    }
    break;
  }
  case kSM_Damage:
    if (CCollisionActorMP1* collider =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      const TUniqueId touchedId = collider->GetLastTouchedObject();
      const uint count = mRockColliders->GetNumCollisionActors();
      TUniqueId rockId = kInvalidUniqueId;
      for (uint i = 0; i < count; ++i) {
        if (mRockColliders->GetCollisionDescFromIndex(i).mActorId == uid) {
          rockId = mDestroyableRocks[i];
          break;
        }
      }
      if (rockId != kInvalidUniqueId) {
        if (CDestroyableRockMP1* rock =
                static_cast< CDestroyableRockMP1* >(GameLogicMP1(mgr).ObjectById(rockId))) {
          if (const CGameProjectileMP1* const projectile = TCastToConstPtr< CGameProjectileMP1 >(
                  GameLogicMP1(mgr).GetObjectById(touchedId))) {
            if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentAdditiveStateId() !=
                    pas::kAS_AdditiveReaction &&
                rock->GetDamageTime() <= 0.f) {
              BodyCtrl()->CommandMgr().DeliverCmd(
                  CBCAdditiveReactionCmdMP1(pas::kART_Five, 1.f, false));
            }
            rock->TakeDamage(CVector3f::skZeroVector, 0.f);
            const CVector3f position = projectile->GetTranslation();
            const CVector3f soundPosition = projectile->GetAudioEmitterTransform().GetTranslation();
            if (IsFlashHidden(mgr, mThermalFlashState)) {
              AddParticleEffect(mgr, position, xa30_, xa48_);
            }
            ProcessSoundEvent(
                rock->IsUsingPhazonModel() ? NMP1AudioSounds::SFXtha_r_phazhit_00_oneshot : xb74_,
                0, 1.f, 0, 0.1f, 1000.f, 20, 127, CVector3f::skZeroVector, soundPosition,
                GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr, kTU_No);
          }
        }
      }
    }
    break;
  case kSM_Stop:
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    break;
  case kSM_SetToMax: {
    const uint count = mDestroyableRocks.size() - 1;
    for (uint i = mCurrentRock; i < count; ++i) {
      if (CEntityMP1* rock = GameLogicMP1(mgr).ObjectById(mDestroyableRocks[i])) {
        rock->SetActive(false);
      }
      ++mCurrentRock;
    }
    break;
  }
  case kSM_Reset:
    mDoCodeTrigger = true;
    BodyCtrl()->SetFallState(pas::kFS_Zero);
    BodyCtrl()->BodyStateInfo().SetState(pas::kAS_Locomotion);
    xdb5_ = false;
    break;
  case kSM_SuspendedMove:
    if (mRockColliders.get() != nullptr) {
      mRockColliders->ProcessAIUpdateDisabled(mgr);
    }
    if (x8c8_.get() != nullptr) {
      x8c8_->ProcessAIUpdateDisabled(mgr);
    }
    if (x8d0_.get() != nullptr) {
      x8d0_->ProcessAIUpdateDisabled(mgr);
    }
    break;
  default:
    break;
  }
}

// The rocks' joints of a model that has its own ones for them.
bool CThardusMP1::IsDamageableRockIndexOverridden(uint p1) const {
  return GetAnimationData()->GetChar()->GetNodeIdByName(
             string_hashed_case_l(skOverrideDamageableRockJointNameList[p1]), NAnim::kAS_Any) != -1;
}

const char* CThardusMP1::GetDamageableRockJointName(uint p1) const {
  return IsDamageableRockIndexOverridden(p1) ? skOverrideDamageableRockJointNameList[p1]
                                             : skDamageableRockJointNameList[p1];
}

const char* CThardusMP1::GetDamageableRockCollisionJointName(uint p1) const {
  return IsDamageableRockIndexOverridden(p1) ? skOverrideDamageableRockCollisionJointNameList[p1]
                                             : skDamageableRockCollisionJointNameList[p1];
}

CPatternedCollisionUtilsMP1::SSphereJointInfo
CThardusMP1::GetDamageableSphereJointInfo(uint p1) const {
  return IsDamageableRockIndexOverridden(p1) ? skOverrideDamageableSphereJointInfoList[p1]
                                             : skDamageableSphereJointInfoList[p1];
}

void CThardusMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                  EUserEventType type, float dt) {
  switch (type) {
  case kUE_FadeIn: {
    const int random = Area()->Random().Next() % 2;
    const uint count = (IsEnraged() ? 6 : 3) - random;
    xdb8_ = count;
    xbd8_.clear();
    for (uint i = 0; i < count; ++i) {
      const TUniqueId id = NScriptObjectHelper::LoadScriptObject< IMP1EntityBaseGOC >(
          mgr, *GetOwnerGOC(), mProjectileEditorId, GetOwnerGOC()->GetUniqueId(), xdd8_++,
          CVector3f(0.f, 0.f, 0.f), 1.f, 1.f, true);
      if (id == kInvalidUniqueId) {
        continue;
      }
      if (CThardusRockProjectileMP1* rock =
              TCastToPtr< CThardusRockProjectileMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
        rock->SetActive(true);
        rock->SetChildrenActive(mgr, true);
        const float scale = GetModelData()->GetScale().GetX();
        const CMatrix3f rotation = GetTransform().BuildMatrix3f();
        const int sign = Area()->Random().Next() % 2;
        const float randomX = Area()->Random().Float();
        const float xOffset = sign == 1 ? randomX : -randomX;
        const float yOffset = Area()->Random().Float();
        const CVector3f offset =
            rotation * CVector3f(scale * -(skMaxRockProjectileLeftOffset * xOffset +
                                           skRockProjectileOffsets[i].x),
                                 5.f, scale * skRockProjectileOffsets[i].y);
        const CVector3f position = offset + GetTranslation();
        GameLogicMP1(mgr).RayStaticIntersection(position, CVector3f(-0.f, 0.f, 1.f), 100.f,
                                                skRockFilter);
        const CVector3f adjustedPosition =
            position + CVector3f(-0.f, scale * (yOffset + -skRockProjectileDownwardOffset), 0.f);
        rock->SetTransform(CTransform4f(rotation, adjustedPosition));
        rock->SetState(CThardusRockProjectileMP1::kPS_One);
        rock->SetGetUpDelayTime(0.5f * i + 0.5f + 0.5f);
        rock->SetAttackDelayTime(0.4f * i + 0.4f + 0.5f);
        rock->SetThardusId(GetUniqueId());
        rock->x864_ = xa90_;
        rock->x874_ = xaa0_;
        rock->x884_ = xab0_;
        rock->x898_ = xb94_;
        rock->x8a8_ = xb64_;
        rock->mEnraged = mCurrentRock >= mDestroyableRocks.size() - 2;
        xbd8_.push_back(rock->GetUniqueId());
      }
    }
    break;
  }
  case kUE_TakeOff: {
    const uint triggerCount = (Area()->Random().Next() & 1) + 2;
    rstl::vector< uint > inRange;
    const uint count = mWaypoints.size();
    inRange.reserve(count);
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    for (uint i = 0; i < count; ++i) {
      if (CScriptWaypointMP1* waypoint =
              TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(mWaypoints[i]))) {
        const CVector3f delta = waypoint->GetTranslation() - playerPos;
        if (delta.MagSquared() > skMinPickupDistanceToPlayer) {
          inRange.push_back(i);
        }
      }
    }
    const uint inRangeCount = inRange.size();
    for (uint i = 0; i < triggerCount; ++i) {
      const TUniqueId id = mWaypoints[Area()->Random().Next() % inRangeCount];
      if (CScriptWaypointMP1* waypoint =
              TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
        waypoint->SetActive(true);
        SendScriptMsgs(kSS_Zero, mgr, kSM_None);
        waypoint->SetActive(false);
      }
    }
    break;
  }
  case kUE_Projectile: {
    const CVector3f wrist = GetLctrTransform(rstl::string_l("L_wrist")).GetTranslation();
    const CRayCastResultMP1 result =
        GameLogicMP1(mgr).RayStaticIntersection(wrist, CVector3f::skDownVector, 100.f, skIceFilter);
    CTransform4f transform = CTransform4f::LookAt(result.GetPoint() + CVector3f(-0.f, 2.f, 0.f),
                                                  GameLogicMP1(mgr).GetPlayer()->GetTranslation(),
                                                  CVector3f::skUpVector, 1.9073486e-06f);
    transform.RotateLocalY(CRelAngle::FromDegrees(Area()->Random().RangeF(-5.f, 5.f)));
    const CObjectId& assets = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
    CIceAttackProjectileMP1GOC::CreateIceAttackProjectileGameObject(
        mgr, GetOwnerGOC()->EntityGOC()->GetAreaId(), rstl::string_l("Thardus_IceAttackProjectile"),
        NParticleUtilsMP1::build_gen_description(x8dc_, assets),
        NParticleUtilsMP1::build_gen_description(x8ec_, assets),
        NParticleUtilsMP1::build_gen_description(x8fc_, assets),
        GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), transform,
        CDamageInfoMP1(CWeaponModeMP1(kWT_Ice), 6.f, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                       CDataEnumValue::Invalid(), false),
        CAABox(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f)), x9e4_, CMath::Deg2Rad(42.f),
        xac0_, xdf0_, NMP1AudioSounds::SFXtha_a_icebreak_lp_00_looped);
    break;
  }
  case kUE_ScreenShake:
    ShakeScreen(mgr, GetTranslation(), skGroundShakeAmount, skMaxGroundShakeRadius,
                skGroundShakeDuration);
    break;
  case kUE_DamageOn: {
    xc08_ = true;
    const CTransform4f transform = GetTransform();
    const CTransform4f locator = GetAnimationData()->GetLocatorTransform(rstl::string_l("R_ankle"));
    const CTransform4f worldLocator =
        transform * (CTransform4f::Scale(GetModelData()->GetScale()) * locator);
    xc0c_ = worldLocator.GetTranslation();
    break;
  }
  case kUE_DamageOff:
    xc08_ = false;
    xc0c_ = CVector3f::skZeroVector;
    break;
  case kUE_FadeOut:
    if (x960_ == kTS_Retreat) {
      xdb4_ = true;
      x9c0_ = true;
    }
    break;
  case kUE_Landing:
    xdb4_ = false;
    break;
  case kUE_AlignTargetPos:
    SetThardusState(kTS_Patrol, mgr);
    break;
  case kUE_Delete:
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
    // the game goes on with the next one here, for want of a break
  case kUE_EventStart:
    // It turns around while the animation plays.
    if (node.GetValue() == 1) {
      xde0_ = true;
      const CTransform4f& transform = GetTransform();
      const CVector3f forward(transform.GetColumn(2).GetX(), 0.f, transform.GetColumn(2).GetZ());
      xde4_ = -forward.AsNormalizedOrZero();
    } else {
      xde0_ = false;
    }
    break;
  case kUE_LoopedSoundStop:
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  default:
    break;
  }
}

void CThardusMP1::UpdateParticleEffect(
    rstl::single_ptr< CElementGen, rstl::single_ptr_details::default_traits >& p1, float p2) {
  if (p1.get() != nullptr) {
    if (p1->IsSystemDeletable()) {
      p1.reset();
    } else {
      p1->Update(p2, NParticle::TUpdateFlags(1));
    }
  }
}

void CThardusMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive() || !GetBodyCtrl()->GetIsActive()) {
    return;
  }
  const bool wasRolling = xdb4_;
  if (xc08_) {
    const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    const CVector3f delta = player.GetTranslation() - xc0c_;
    const float radius = skShockwaveRadius * GetModelData()->GetScale().GetX();
    if (delta.MagSquared() < radius * radius) {
      GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player.GetUniqueId(), GetUniqueId(),
                                    CDamageInfoMP1(CWeaponModeMP1(kWT_AI), 0.f, radius,
                                                   skShockwaveKnockbackPower, CObjectId::Invalid(),
                                                   1.f, CDataEnumValue::Invalid(), false),
                                    CMaterialFilterMP1::skPassEverything, delta.AsNormalized(),
                                    rstl::optional_object< CVector3f >(), true);
      x9c0_ = true;
      xc08_ = false;
      xc0c_ = CVector3f::skZeroVector;
    }
  }
  UpdateThermalFlash(mgr, dt);
  const uint rockCount = mDestroyableRocks.size();
  x9c8_ = 1.f;
  if (IsEnraged()) {
    SendScriptMsgs(kSS_DeactivateState, mgr, kSM_None);
  }
  if (!wasRolling) {
    mSpeed = x9c8_;
    mMakingBigStrike = false;
    mDamageDur = 0.f;
  } else {
    mSpeed = x9c8_ * x9cc_;
    mMakingBigStrike = true;
    mDamageDur = 1.f;
  }
  CPatternedMP1::Think(dt, mgr);
  if (mCurrentRock >= skDeadRocksNeededToTriggerStorm && !x9c1_) {
    SummonIceStorm(mgr);
  }
  mRockColliders->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  x8c8_->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  x8d0_->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  UpdateDestroyableRockPositions(mgr);
  UpdateDestroyableRockCollisionActors(mgr);
  if (xdb4_ != wasRolling) {
    if (CThardusMP1GOC* owner = CThardusMP1GOC::CastToPtr(*GetOwnerGOC())) {
      owner->RollingChanged(mgr, xdb4_);
    }
  }
  if (mCurrentRock >= mDestroyableRocks.size()) {
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
  }
  if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal) {
    mDrawParticles = false;
    UpdateNonDestroyableCollisionActorMaterials(kUMM_Add, kMT_ProjectilePassthrough, mgr);
    for (uint i = 0; i < rockCount; ++i) {
      if (CActorMP1* rock =
              static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(mDestroyableRocks[i]))) {
        if (i == mCurrentRock && !x9c0_ && !xdb4_ && !xd69_ && !xdb5_) {
          rock->AddMaterial(kMT_Orbit, mgr);
          rock->AddMaterial(kMT_Target, mgr);
        } else {
          rock->RemoveMaterial(kMT_Orbit, mgr);
          rock->RemoveMaterial(kMT_Target, mgr);
        }
      }
    }
    if (x9c0_) {
      x9c0_ = false;
    }
  } else {
    mDrawParticles = true;
    UpdateNonDestroyableCollisionActorMaterials(kUMM_Remove, kMT_ProjectilePassthrough, mgr);
    const uint count = mDestroyableRocks.size();
    for (uint i = 0; i < count; ++i) {
      if (CActorMP1* rock =
              static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(mDestroyableRocks[i]))) {
        if (x9c0_ || xdb4_ || xd69_ || xdb5_) {
          x9c0_ = false;
          rock->RemoveMaterial(kMT_Orbit, mgr);
          rock->RemoveMaterial(kMT_Target, mgr);
        } else if (mDestroyedRocks[i]) {
          rock->AddMaterial(kMT_Orbit, mgr);
          rock->AddMaterial(kMT_Target, mgr);
        } else {
          rock->RemoveMaterial(kMT_Orbit, mgr);
          rock->RemoveMaterial(kMT_Target, mgr);
        }
      }
    }
  }
  if (x960_ == kTS_Retreat) {
    UpdateExcludeList(*mRockColliders, kUMM_Add, kMT_Player, mgr);
    UpdateExcludeList(*x8c8_, kUMM_Add, kMT_Player, mgr);
    UpdateExcludeList(*x8d0_, kUMM_Add, kMT_Player, mgr);
    if (xdb4_) {
      if (xb04_ >= skRollingShakeTime) {
        if (GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraId() ==
                GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetUniqueId() &&
            GameLogicMP1(mgr).GetPlayer()->GetPlayerScanState() == CPlayerMP1::kSS_NotScanning) {
          GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(
              mgr,
              CCameraShakeDataMP1::HardVertShakeDistance(
                  skRollingShakeDuration, skRollingShakeAmount, 125.f, GetTranslation()),
              false, true);
        }
        xb04_ = 0.f;
      } else {
        xb04_ += dt;
      }
      if (GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraId() !=
              GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetUniqueId() &&
          xdd5_ < skMaxBoostballHints) {
        CSamusHudMP1::DisplayHudMemo(CStringTableMPT::GetString("[0552A456]_ThardusBoost"),
                                     "[0552A456]_ThardusBoost", CHUDMemoParmsMP1(5.f, true));
        ++xdd5_;
      }
    }
    UpdateRollOffset(mgr, dt);
  } else {
    UpdateExcludeList(*mRockColliders, kUMM_Remove, kMT_Player, mgr);
    UpdateExcludeList(*x8c8_, kUMM_Remove, kMT_Player, mgr);
    UpdateExcludeList(*x8d0_, kUMM_Remove, kMT_Player, mgr);
  }
  UpdateTotalHealth(mgr);
  if (xde0_) {
    const CTransform4f& transform = GetTransform();
    const CVector3f forward =
        CVector3f(transform.GetColumn(2).GetX(), 0.f, transform.GetColumn(2).GetZ())
            .AsNormalizedOrZero();
    const CVector3f target = xde4_;
    const CQuaternion rotation =
        CQuaternion::LookAt(static_cast< const CUnitVector3f& >(forward),
                            static_cast< const CUnitVector3f& >(target),
                            CRelAngle::FromDegrees(225.f * dt));
    RotateInOneFrameOR(
        mgr,
        CQuaternion(rotation.GetScalar(), GetTransform().TransposeRotate(rotation.GetVector())),
        dt);
  }
  UpdateParticleEffect(xa48_, dt);
  UpdateParticleEffect(xa68_, dt);
  UpdateParticleEffect(xa88_, dt);
}

void CThardusMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x970_ = -1;
    xdc8_ = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    break;
  case kStateMsg_Update:
    if (ShouldTurn(mgr, 0.f)) {
      const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
      const CVector3f direction = CVector3f(playerPos - GetTranslation()).AsNormalized();
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction, 1.f));
      xdc8_ = playerPos;
    }
    break;
  case kStateMsg_Deactivate:
    ComputeNextRangedAttack(mgr);
    xdc5_ = false;
    break;
  }
}

void CThardusMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    if (!xdd6_) {
      GameLogicMP1(mgr).SetEnergyBarActorInfo(GetUniqueId(), HealthInfo(mgr)->GetHP(),
                                              CStateManagerGameLogicMP1::EBossType(2), true);
      xdd6_ = true;
      Set_x1a8_29(true);
      if (CThardusMP1GOC* owner = CThardusMP1GOC::CastToPtr(*GetOwnerGOC())) {
        owner->StartedCombat(mgr);
      }
    }
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Taunt) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_One));
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Taunt) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    break;
  }
  }
}

void CThardusMP1::Taunt(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Taunt) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_One));
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Taunt) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    break;
  }
  }
}

void CThardusMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCProjectileAttackCmdMP1(pas::kS_Zero, CVector3f::skZeroVector, false));
        mStateProg = 0;
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    break;
  }
  }
}

void CThardusMP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCProjectileAttackCmdMP1(pas::kS_One, CVector3f::skZeroVector, false));
        mStateProg = 0;
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    break;
  }
  }
}

void CThardusMP1::LoopedAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x970_ = 0;
    x978_ = 0;
    x7f8_ = 0;
    x7fc_ = 0;
    ComputeNumberOfRangedAttacks(mgr);
    xdb3_ = false;
    x88c_ = -1;
    break;
  case kStateMsg_Update: {
    const float ahead = x970_ == 0 ? 2.5f * GetModelData()->GetScale().GetX() : 0.f;
    const CVector3f position = GetTranslation() + ahead * GetTransform().GetColumn(2);
    switch (x970_) {
    case 0: {
      const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - position;
      const CVector3f direction = delta.AsNormalized();
      const CVector2f steering = GetRepulsorSteering(mgr);
      if (!(steering == CVector2f::skZeroVector)) {
        x968_ = steering;
      } else {
        x968_ = Flat(direction).AsNormalized();
      }
      if (delta.Magnitude() < x9d0_) {
        x970_ = 1;
      }
      break;
    }
    case 1: {
      const CVector3f origin = position + skThardusRayCastOffset;
      const CVector3f direction =
          CQuaternion::FromMatrix(GetTransform()).BuildTransform() * CVector3f(-0.f, 0.f, 1.f);
      const CRayCastResultMP1 result =
          GameLogicMP1(mgr).RayStaticIntersection(origin, direction, 100.f, skRollFilter);
      if (result.IsValid()) {
        xd3c_ = result.GetPoint();
        xd48_ = origin;
        if (CVector3f(result.GetPoint() - origin).Magnitude() < skDistanceFromWallBeforeTurning) {
          x970_ = 2;
          xd38_ = true;
        }
      }
      if (x970_ != 2) {
        const CVector2f steering = GetRepulsorSteering(mgr);
        if (!(steering == CVector2f::skZeroVector)) {
          x970_ = 2;
          xd38_ = true;
        }
      }
      break;
    }
    }
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_MaintainVelocity));
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
        CVector3f(x968_.GetX(), 0.f, x968_.GetY()), CVector3f::skZeroVector, 1.f));
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CThardusMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    ++x7f8_;
    mStateProg = 0;
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mStateProg = 2;
      } else {
        const pas::ESeverity severity =
            Area()->Random().Float() > skChanceForShockwave ? pas::kS_Zero : pas::kS_One;
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(severity));
        ++x7f8_;
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mStateProg = 3;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CThardusMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetTransform(mStartTransform);
    EndBigThermalFlash(mgr);
    if (!gpGameState->GameOptions().IsGalleryItemSelectable(
            NGalleryItemsMP1::EGalleryItemsMP1(56))) {
      gpGameState->GameOptions().SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(56),
                                                          NGalleryItemsMP1::EGalleryItemState(1));
    }
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
  CPatternedMP1::Dead(mgr, msg, arg);
}

bool CThardusMP1::InPosition(CStateManager& mgr, float arg) { return x978_ > 3; }

bool CThardusMP1::ShouldTaunt(CStateManager& mgr, float arg) { return false; }

bool CThardusMP1::InRange(CStateManager& mgr, float arg) {
  const float scale = GetModelData()->GetScale().GetX();
  const CVector2f delta =
      Flat(GameLogicMP1(mgr).GetPlayer()->GetTranslation()) - Flat(GetTranslation());
  return delta.Magnitude() < 10.f * scale;
}

bool CThardusMP1::HasAttackPattern(CStateManager& mgr, float arg) {
  return x88c_ == 1 && !ShouldMove(mgr, 0.f);
}

bool CThardusMP1::CoveringFire(CStateManager& mgr, float arg) {
  return x88c_ == 0 && !ShouldMove(mgr, 0.f);
}

bool CThardusMP1::ShouldMove(CStateManager& mgr, float arg) { return x7fc_ > x9c4_ || xdb3_; }

void CThardusMP1::ComputeNumberOfRangedAttacks(CStateManager& mgr) { x9c4_ = 20000; }

bool CThardusMP1::PatternOver(CStateManager& mgr, float arg) { return x7f8_ >= 1 || xdb3_; }

bool CThardusMP1::HitSomething(CStateManager& mgr, float arg) {
  return GameLogicMP1(mgr).GetPlayer()->GetFrozenState();
}

bool CThardusMP1::ShouldTurn(CStateManager& mgr, float arg) {
  const CVector2f delta = Flat(GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
  const CVector2f forward = Flat(GetTransform().GetColumn(2));
  return __builtin_fabsf(CVector2f::GetAngleDiff(forward, delta)) > CMath::Deg2Rad(30.f);
}

void CThardusMP1::ComputeNextRangedAttack(CStateManager& mgr) {
  if (x7fc_ != 0) {
    if (IsEnraged() && x88c_ == 0 && xdbc_ > 0.f) {
      xdbc_ = 0.f;
    } else {
      ComputeNewRangedAttack(mgr);
    }
  } else {
    ComputeNewRangedAttack(mgr);
  }
}

void CThardusMP1::ComputeNewRangedAttack(CStateManager& mgr) {
  const float random = Area()->Random().Float();
  if (IsEnraged() && random < 0.3f) {
    xdb3_ = true;
  } else {
    const float selection = CMath::NeonMax(random - 0.19999999f, 0.f);
    if (selection < 0.4f) {
      x88c_ = 0;
    } else if (selection <= 0.8f) {
      x88c_ = 1;
    } else {
      x88c_ = 2;
    }
    ++x7fc_;
    xdbc_ = 0.3f;
  }
}

CVector3f CThardusMP1::ComputePatrolDest(CStateManager& mgr) {
  signed char pathIndex = -1;
  signed char waypointIndex = -1;
  const uint pathCount = mPatrolWaypoints.size();
  if (pathCount != 0) {
    const CVector3f& position = GetTranslation();
    rstl::vector< uint > nearest;
    nearest.reserve(pathCount);
    uint i;
    for (i = 0; i < pathCount; ++i) {
      const rstl::reserved_vector< TUniqueId, 16 >& path = mPatrolWaypoints[i];
      uint nearestIndex = 0;
      const uint count = path.size();
      float minimum = 1000000.f;
      for (uint j = 0; j < count; ++j) {
        const CScriptWaypointMP1* const waypoint =
            TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(path[j]));
        const CVector2f point = Flat(waypoint->GetTranslation());
        const CVector2f delta = point - Flat(position);
        const float distance = delta.Magnitude();
        if (distance < minimum) {
          nearestIndex = j;
          minimum = distance;
        }
      }
      nearest.push_back(nearestIndex);
    }
    const CVector2f playerPos = Flat(GameLogicMP1(mgr).GetPlayer()->GetTranslation());
    float maxForwardDistance = 0.f;
    float maxDistance = 0.f;
    signed char farthestPath = 0;
    for (i = 0; i < pathCount; ++i) {
      CScriptWaypointMP1* const waypoint = TCastToPtr< CScriptWaypointMP1 >(
          GameLogicMP1(mgr).ObjectById(mPatrolWaypoints[i][nearest[i]]));
      const CScriptWaypointMP1* const next = TCastToConstPtr< CScriptWaypointMP1 >(
          GameLogicMP1(mgr).GetObjectById(waypoint->NextWaypoint(mgr)));
      const CVector2f point = Flat(waypoint->GetTranslation());
      const CVector2f nextPoint = Flat(next->GetTranslation());
      const CVector2f delta = point - playerPos;
      const CVector2f nextDelta = nextPoint - playerPos;
      const float distance = delta.Magnitude();
      const float nextDistance = nextDelta.Magnitude();
      if (distance > maxForwardDistance && nextDistance >= distance) {
        pathIndex = i;
        maxForwardDistance = distance;
      }
      if (distance > maxDistance) {
        farthestPath = i;
        maxDistance = distance;
      }
    }
    if (pathIndex == -1) {
      pathIndex = farthestPath;
    }
    waypointIndex = nearest[pathIndex];
  }
  if (pathIndex != -1 && waypointIndex != -1) {
    mCurPatrolPath = pathIndex;
    mCurPatrolPathWaypoint = waypointIndex;
    return TCastToConstPtr< CScriptWaypointMP1 >(
               GameLogicMP1(mgr).GetObjectById(mPatrolWaypoints[pathIndex][waypointIndex]))
        ->GetTranslation();
  }
  return CVector3f::skZeroVector;
}

CVector3f CThardusMP1::GetNextPatrolDest(const CStateManager& mgr) {
  if (mCurPatrolPath != -1 && mCurPatrolPathWaypoint != -1) {
    const rstl::reserved_vector< TUniqueId, 16 >& path = mPatrolWaypoints[mCurPatrolPath];
    mCurPatrolPathWaypoint = (mCurPatrolPathWaypoint + 1) % path.size();
    const CScriptWaypointMP1* next = TCastToConstPtr< CScriptWaypointMP1 >(
        GameLogicMP1(mgr).GetObjectById(path[mCurPatrolPathWaypoint]));
    return next->GetTranslation();
  }
  return CVector3f::skZeroVector;
}

void CThardusMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CPatternedMP1::PreRender(mgr, frustum);
  if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
    SetModelFlags(CModelFlagsMPT::Normal().DepthCompareUpdate(true, true));
  } else {
    SetModelFlags(CModelFlagsMPT::Normal());
  }
}

void CThardusMP1::RenderParticleEffect(
    const CStateManager& mgr,
    const rstl::single_ptr< CElementGen, rstl::single_ptr_details::default_traits >& p2) const {
  if (p2.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *p2, 1.f);
  }
}

void CThardusMP1::Render(const CStateManager& mgr) const {
  CPatternedMP1::Render(mgr);
  if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal &&
      mThermalFlashState != 0) {
    RenderThermalSpot(mgr, xc00_);
  }
  RenderParticleEffect(mgr, xa48_);
  RenderParticleEffect(mgr, xa68_);
  RenderParticleEffect(mgr, xa88_);
}

void CThardusMP1::GetWaypoints(CScriptWaypointMP1& waypoint, CStateManager& mgr,
                               rstl::reserved_vector< TUniqueId, 16 >& p3) {
  if (p3.size() < 16u && waypoint.GetActive()) {
    waypoint.SetActive(false);
    p3.push_back(waypoint.GetUniqueId());
    const SConnectionList& connections = waypoint.GetConnectionList();
    const uint count = connections.size();
    for (uint i = 0; i < count; ++i) {
      const TUniqueId id = GameLogicMP1(mgr).GetIdForScript(connections[i].mTarget);
      if (id != kInvalidUniqueId) {
        if (CScriptWaypointMP1* next =
                TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
          GetWaypoints(*next, mgr, p3);
        }
      }
    }
    waypoint.SetActive(true);
  }
}

void CThardusMP1::GetUp(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    RemoveMaterial(kMT_RadarObject, mgr);
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CThardusMP1::Cover(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetThardusState(kTS_Retreat, mgr);
    xdb5_ = false;
    xd69_ = false;
    if (mCurrentRock >= mDestroyableRocks.size() - 2) {
      x9c8_ = 1.1f;
    }
    AddMaterial(kMT_RadarObject, mgr);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    x9c8_ = 1.f;
    break;
  }
}

bool CThardusMP1::AnimOver(CStateManager& mgr, float arg) { return mStateProg == 3; }

bool CThardusMP1::HearPlayer(CStateManager& mgr, float arg) { return mHeardPlayer; }

void CThardusMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Getup) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Getup) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    xdb5_ = false;
    break;
  }
  }
}

void CThardusMP1::InitializeCollisionManagers(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > damageable;
  rstl::vector< SJointCollisionDescriptionMP1 > nonDamageable;
  const CPatternedCollisionUtilsMP1::SSphereJointInfo joints[7] = {
      GetDamageableSphereJointInfo(0), GetDamageableSphereJointInfo(1),
      GetDamageableSphereJointInfo(2), GetDamageableSphereJointInfo(3),
      GetDamageableSphereJointInfo(4), GetDamageableSphereJointInfo(5),
      GetDamageableSphereJointInfo(6)};
  damageable.reserve(7);
  nonDamageable.reserve(5);
  AddSphereCollisionList(joints, 7, damageable);
  AddSphereCollisionList(skNonDamageableSphereJointInfoList, 5, nonDamageable);
  mRockColliders.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), damageable, true));
  SetMaterialProperties(mRockColliders, mgr);
  x8c8_.reset(NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), nonDamageable, true));
  SetMaterialProperties(x8c8_, mgr);
  rstl::vector< SJointCollisionDescriptionMP1 > boxes;
  boxes.reserve(2);
  AddAABoxCollisionList(skAABoxJointInfoList, 2, boxes);
  x8d0_.reset(NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), boxes, true));
  SetMaterialProperties(x8d0_, mgr);
  const uint sphereCount = mRockColliders->GetNumCollisionActors() + x8c8_->GetNumCollisionActors();
  const uint boxCount = x8d0_->GetNumCollisionActors();
  mNonDestroyableActors.reserve(sphereCount + boxCount);
  CacheNonDestroyableCollisionActorIds(*x8c8_);
  CacheNonDestroyableCollisionActorIds(*x8d0_);
  const uint count = mRockColliders->GetNumCollisionActors();
  for (uint i = 0; i < count; ++i) {
    const TUniqueId colliderId = mRockColliders->GetCollisionDescFromIndex(i).mActorId;
    const TUniqueId rockId = mDestroyableRocks[i];
    CCollisionActorMP1* collider =
        TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(colliderId));
    CDestroyableRockMP1* rock =
        static_cast< CDestroyableRockMP1* >(GameLogicMP1(mgr).ObjectById(rockId));
    if (collider != nullptr && rock != nullptr) {
      if (i != 0) {
        collider->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneVulnerability);
        rock->SetRockThermalHeat(skThermalHeatOtherRocks);
      } else {
        collider->SetDamageVulnerability(
            *static_cast< const CDestroyableRockMP1* >(rock)->GetDamageVulnerability());
        rock->SetRockThermalHeat(skThermalHeatCurrentRock);
      }
      *collider->HealthInfo(mgr) = *rock->HealthInfo(mgr);
    }
  }
}

void CThardusMP1::SetMaterialProperties(
    rstl::single_ptr< CCollisionActorManagerMP1, rstl::single_ptr_details::default_traits >& colMgr,
    CStateManager& mgr) {
  for (uint i = 0; i < colMgr->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = colMgr->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    CActorMP1* actor = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(id));
    if (actor != nullptr) {
      actor->AddMaterial(kMT_ScanPassthrough, mgr);
      actor->AddMaterial(kMT_CameraPassthrough, mgr);
      actor->AddMaterial(kMT_Immovable, mgr);
      actor->AddMaterial(kMT_NoPlayerCollision, mgr);
      CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
      CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
      const CMaterialListMP1 actorInclude = actor->GetMaterialFilter().GetIncludeList();
      const CMaterialListMP1 actorExclude = actor->GetMaterialFilter().GetExcludeList();
      actor->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                        include.Union(actorInclude), exclude.Union(actorExclude)));
    }
  }
}

void CThardusMP1::AddSphereCollisionList(
    const CPatternedCollisionUtilsMP1::SSphereJointInfo* joints, int count,
    rstl::vector< SJointCollisionDescriptionMP1 >& list) {
  const CAnimDataMP1* animData = GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId seg = animData->GetLocatorSegId(rstl::string_l(joints[i].name));
    if (seg != CSegId()) {
      const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
          seg, joints[i].radius, rstl::string_l(joints[i].name), 0.001f);
      list.push_back(desc);
    }
  }
}

void CThardusMP1::AddAABoxCollisionList(const CPatternedCollisionUtilsMP1::SAABoxJointInfo* joints,
                                        int count,
                                        rstl::vector< SJointCollisionDescriptionMP1 >& list) {
  const CAnimDataMP1* animData = GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId seg = animData->GetLocatorSegId(rstl::string_l(joints[i].name));
    if (seg != CSegId()) {
      const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::AABoxCollision(
          seg, CVector3f(joints[i].x, joints[i].z, joints[i].y), rstl::string_l(joints[i].name),
          0.001f);
      list.push_back(desc);
    }
  }
}

void CThardusMP1::UpdateDestroyableRockPositions(CStateManager& mgr) {
  const uint count = mDestroyableRocks.size();
  const CTransform4f& transform = GetTransform();
  const CModelDataMP1& model = *GetModelData();
  for (uint i = 0; i < count; ++i) {
    CTransform4f xf = CTransform4f::skIdentity;
    if (IsDamageableRockIndexOverridden(i)) {
      xf = Character()->GetTransform(Character()->GetNodeIdByName(
          string_hashed_case_l(skOverrideDamageableRockJointNameList[i]), NAnim::kAS_Any));
    } else {
      const CTransform4f localXf =
          GetAnimationData()->GetLocatorTransform(rstl::string_l(skDamageableRockJointNameList[i]));
      xf = transform * (CTransform4f::Scale(model.GetScale()) * localXf);
    }
    if (CActorMP1* rock =
            TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mDestroyableRocks[i]))) {
      rock->SetTransform(xf.AsOrthonormalized());
    }
  }
}

void CThardusMP1::CacheNonDestroyableCollisionActorIds(const CCollisionActorManagerMP1& colMgr) {
  const uint count = colMgr.GetNumCollisionActors();
  for (uint i = 0; i < count; ++i) {
    const SJointCollisionDescriptionMP1& desc = colMgr.GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    bool found = false;
    for (uint j = 0; j < 7; ++j) {
      if (desc.mName == rstl::string_l(GetDamageableRockCollisionJointName(j))) {
        found = true;
        break;
      }
    }
    if (!found) {
      mNonDestroyableActors.push_back(id);
    }
  }
}

void CThardusMP1::UpdateExcludeList(const CCollisionActorManagerMP1& colMgr,
                                    CThardusMP1::EUpdateMaterialMode mode,
                                    EMaterialTypesMP1 material, CStateManager& mgr) {
  const uint count = colMgr.GetNumCollisionActors();
  uint i = 0;
  const CMaterialListMP1 materials(1ull << material);
  for (; i < count; ++i) {
    const SJointCollisionDescriptionMP1& desc = colMgr.GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      CMaterialListMP1 exclude = actor->GetMaterialFilter().GetExcludeList();
      switch (mode) {
      case kUMM_Add:
        exclude.Add(materials);
        break;
      case kUMM_Remove:
        exclude.Remove(materials);
        break;
      }
      actor->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                        actor->GetMaterialFilter().GetIncludeList(), exclude));
    }
  }
}

void CThardusMP1::UpdateNonDestroyableCollisionActorMaterials(CThardusMP1::EUpdateMaterialMode mode,
                                                              EMaterialTypesMP1 material,
                                                              CStateManager& mgr) {
  const uint count = mNonDestroyableActors.size();
  for (uint i = 0; i < count; ++i) {
    const TUniqueId id = mNonDestroyableActors[i];
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      switch (mode) {
      case kUMM_Add:
        actor->AddMaterial(material, mgr);
        break;
      case kUMM_Remove:
        actor->RemoveMaterial(material, mgr);
        break;
      }
      *actor->HealthInfo(mgr) = skNonDestroyableRockHealthInfo;
    }
  }
}

void CThardusMP1::UpdateDestroyableRockCollisionActors(CStateManager& mgr) {
  const uint count = mRockColliders->GetNumCollisionActors();
  for (uint i = 0; i < count; ++i) {
    const TUniqueId colliderId = mRockColliders->GetCollisionDescFromIndex(i).mActorId;
    if (CCollisionActorMP1* collider =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(colliderId))) {
      if (!collider->GetActive()) {
        continue;
      }
      if (CDestroyableRockMP1* rock = static_cast< CDestroyableRockMP1* >(
              GameLogicMP1(mgr).ObjectById(mDestroyableRocks[i]))) {
        if (xd69_) {
          *collider->HealthInfo(mgr) = CHealthInfoMP1(mRockHealths[i], 0.f);
        }
        if (i != mCurrentRock || xdb5_) {
          collider->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneVulnerability);
          rock->SetRockThermalHeat(skThermalHeatOtherRocks);
        } else {
          collider->SetDamageVulnerability(
              *static_cast< const CDestroyableRockMP1* >(rock)->GetDamageVulnerability());
          rock->SetRockThermalHeat(skThermalHeatCurrentRock);
        }
        if (CHealthInfoMP1* health = collider->HealthInfo(mgr)) {
          if (health->GetHP() <= 0.f) {
            if (rock->IsUsingPhazonModel()) {
              rock->SetActive(false);
              collider->SetActive(false);
              ++mCurrentRock;
              KnockBackNow(mgr);
              const CVector3f position = rock->GetTranslation();
              const CVector3f soundPosition = rock->GetAudioEmitterTransform().GetTranslation();
              if (IsFlashHidden(mgr, mThermalFlashState)) {
                AddParticleEffect(mgr, position, xa70_, xa88_);
              }
              ProcessSoundEvent(xb64_, 0, 1.f, 0, 0.1f, 1000.f, 20, 127, CVector3f::skZeroVector,
                                soundPosition, GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr,
                                kTU_No);
              if (IsEnraged() && !xd54_) {
                BecomeEnraged(mgr);
              }
              EndBigThermalFlash(mgr);
            } else {
              ExposeDestroyableRock(mgr, i);
              MinorKnockBackNow(mgr);
            }
          } else {
            *rock->HealthInfo(mgr) = *health;
            if (!xd69_) {
              mRockHealths[i] = health->GetHP();
            }
          }
        }
      }
    }
  }
}

void CThardusMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    const uint count = xbd8_.size();
    for (uint i = 0; i < count; ++i) {
      if (CThardusRockProjectileMP1* rock =
              TCastToPtr< CThardusRockProjectileMP1 >(GameLogicMP1(mgr).ObjectById(xbd8_[i]))) {
        rock->AddGravity(mgr);
      }
    }
    xdb3_ = true;
    xdb5_ = true;
    xd69_ = true;
    xdb4_ = false;
    SetThardusState(kTS_Invalid, mgr);
    xdc5_ = true;
    break;
  }
  case kStateMsg_Update: {
    pas::ESeverity severity = pas::kS_Invalid;
    switch (mCurrentRock) {
    case 1:
      severity = pas::kS_Zero;
      break;
    case 2:
      severity = pas::kS_One;
      break;
    case 3:
      severity = pas::kS_Two;
      break;
    case 4:
      severity = pas::kS_Three;
      break;
    case 5:
      severity = pas::kS_Four;
      break;
    case 6:
      severity = pas::kS_Five;
      break;
    }
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_KnockBack) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCKnockBackCmdMP1(CVector3f::skZeroVector, severity));
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_KnockBack) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    break;
  }
  }
}

void CThardusMP1::Growth(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    if (CThardusMP1GOC* owner = CThardusMP1GOC::CastToPtr(*GetOwnerGOC())) {
      owner->SummonIceStormChanged(mgr, true);
    }
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Forward, pas::kStep_BreakDodge));
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    SendScriptMsgs(kSS_Play, mgr, kSM_None);
    if (CThardusMP1GOC* owner = CThardusMP1GOC::CastToPtr(*GetOwnerGOC())) {
      owner->SummonIceStormChanged(mgr, false);
    }
    break;
  }
  }
}

void CThardusMP1::Enraged(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    x9c0_ = true;
    xd68_ = true;
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Taunt) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_Zero));
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Taunt) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    xd68_ = false;
    break;
  }
  }
}

void CThardusMP1::Shuffle(CStateManager& mgr, EStateMsg msg, float arg) {}

bool CThardusMP1::AggressionCheck(CStateManager& mgr, float arg) {
  return mStateMachineState.GetTime() > 0.1f;
}

void CThardusMP1::SummonIceStorm(CStateManager& mgr) {
  mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("Suck"));
}

void CThardusMP1::KnockBackNow(CStateManager& mgr) {
  mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("Flinch"));
}

void CThardusMP1::BecomeEnraged(CStateManager& mgr) {
  mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("DoubleSnap"));
}

void CThardusMP1::MinorKnockBackNow(CStateManager& mgr) {
  if (x960_ != kTS_Retreat) {
    mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("Faint"));
  }
}

void CThardusMP1::DestroyAllDestroyableRocks(CStateManager& mgr) {
  for (uint i = 0; i < mDestroyableRocks.size(); ++i) {
    GameLogicMP1(mgr).DeleteObjectRequest(mDestroyableRocks[i]);
  }
  mCurrentRock = mDestroyableRocks.size();
}

CVector2f CThardusMP1::GetSteeringVector(CStateManager& mgr, float dt) {
  CVector3f move = CVector3f::skZeroVector;
  if (GetSearchPath() != nullptr) {
    if (GetSearchPath()->GetResult() != CPathFindSearchMP1::kR_Success) {
      CVector3f point = CVector3f::skZeroVector;
      if (GetSearchPath()->FindClosestReachablePoint(GetTranslation(), point) ==
          CPathFindSearchMP1::kR_Success) {
        move = mSteeringBehaviors.Arrival(*this, xc18_, 0.f);
      }
    } else {
      CPatternedMP1::PathFind(mgr, kStateMsg_Update, dt);
      move = BodyCtrl()->GetCommandMgr().GetMoveVector();
    }
  }
  CVector2f ret = Flat(move);
  const CVector3f pos = GetTranslation();
  if (!xd38_ || (xd38_ && mPathFindSearch.OnPath(pos) != CPathFindSearchMP1::kR_Success)) {
    const CVector2f repulsor = GetRepulsorSteering(mgr);
    if (!(repulsor == CVector2f::skZeroVector)) {
      return repulsor;
    }
  }
  if (ret == CVector2f::skZeroVector) {
    ret = Flat(mSteeringBehaviors.Arrival(*this, xc18_, 0.f));
  }
  return ret;
}

void CThardusMP1::AddParticleEffect(
    CStateManager& mgr, const CVector3f& pos, const TLockedToken< CGenDescription >& p3,
    rstl::single_ptr< CElementGen, rstl::single_ptr_details::default_traits >& p4) {
  if (p4.get() == nullptr) {
    p4.reset(NParticleUtilsMP1::elementgen_build(
        GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), p3,
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(),
                                        GetOwnerGOC()->EntityGOC(), mParticleData.mData)));
    NParticleUtilsMP1::elementgen_set_global_translation(*p4, pos);
  }
}

bool CThardusMP1::AttackOver(CStateManager& mgr, float arg) {
  if (x88c_ == 1 && !xdc5_) {
    const float attackTime = 0.9f * xdb8_;
    const float duration = IsEnraged() ? attackTime : rstl::max_val(attackTime, skAttackDelayTime);
    if (GetStateMachineTime() > duration) {
      return true;
    }
  } else {
    if (IsEnraged() || xdb3_ || xdc5_ || x88c_ == -1) {
      return true;
    }
    if (GetStateMachineTime() > 0.75f) {
      return true;
    }
  }
  return false;
}

bool CThardusMP1::CoverBlown(CStateManager& mgr, float arg) {
  return x88c_ == 2 && !ShouldMove(mgr, 0.f);
}

bool CThardusMP1::IsEnraged() const { return mDestroyableRocks.size() - 1 == mCurrentRock; }

static inline float Squared(float x) { return x * x; }

// Raises the ball where it rolls at the player from near.
void CThardusMP1::UpdateRollOffset(CStateManager& mgr, float p2) {
  if (mBallRollNode == -1) {
    return;
  }
  CChar* character = Character();
  if (character == nullptr) {
    return;
  }
  float offset = 0.f;
  character->GetReal32Value(mBallRollNode, offset);
  float target = 0.f;
  if (xd38_) {
    static const float maxDistSq = Squared(20.f);
    const CVector2f delta =
        Flat(GameLogicMP1(mgr).GetPlayer()->GetTranslation()) - Flat(GetTranslation());
    if (delta.MagSquared() <= maxDistSq) {
      static const float nearCos = CMath::FastCosR(CRelAngle::FromDegrees(20.f).AsRadians());
      static const float farCos = CMath::FastCosR(CRelAngle::FromDegrees(40.f).AsRadians());
      const CTransform4f& xf = GetTransform();
      const float dot = xf.GetColumn(2).GetX() * x968_.GetX() + xf.GetColumn(2).GetZ() * x968_.GetY();
      if (dot < farCos) {
        target = 2.5f;
      } else if (dot < nearCos) {
        target = 2.5f * (1.f - (dot - farCos) / (nearCos - farCos)) + 0.f;
      }
    }
  }
  if (__builtin_fabsf(offset - target) < 0.00001f) {
    return;
  }
  const float step = 8.f * p2;
  if (offset < target) {
    offset = CMath::FastMin(offset + step, target);
  } else {
    offset = CMath::FastMax(offset - step, 0.f);
  }
  character->SetReal32Value(mBallRollNode, offset);
}

void CThardusMP1::UpdateThermalFlash(CStateManager& mgr, float dt) {
  if (mThermalFlashState == 0) {
    xdb2_ = false;
  } else {
    bool displayMemo = false;
    float intensity = 0.f;
    float viewFactor = 1.f;
    if (mCurrentRockId != kInvalidUniqueId) {
      if (const CActorMP1* rock =
              TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mCurrentRockId))) {
        mCurrentRockPos = rock->GetTranslation();
      } else {
        mCurrentRockId = kInvalidUniqueId;
      }
    }
    if (!xdb1_) {
      const CTransform4f& camera =
          GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr).GetTransform();
      const CVector3f delta = mCurrentRockPos - camera.GetTranslation();
      const CVector3f direction = delta.AsNormalized();
      const float dot = CVector3f::Dot(direction, camera.GetColumn(2));
      viewFactor = dot < 0.f ? 0.f : dot * dot;
    }
    switch (mThermalFlashState) {
    case 1:
      intensity = rstl::min_val(xbf8_, skThermalFlashRampUpTime) / skThermalFlashRampUpTime;
      if (xbf8_ > skThermalFlashRampUpTime) {
        mThermalFlashState = 3;
        xbf8_ = 0.f;
      }
      xbf8_ += dt;
      if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal) {
        x9c0_ = true;
      }
      break;
    case 2:
      intensity =
          1.f - rstl::min_val(xbf8_, skThermalFlashRampDownTime) / skThermalFlashRampDownTime;
      if (xbf8_ > skThermalFlashRampDownTime) {
        mThermalFlashState = 0;
        xbf8_ = 0.f;
        xc00_ = 0.f;
      }
      xbf8_ += dt;
      break;
    case 3:
      intensity = 1.f;
      if (xbf8_ > xbfc_ && !xdb0_) {
        mThermalFlashState = 2;
        xbf8_ = 0.f;
      }
      xbf8_ += dt;
      if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal) {
        x9c0_ = true;
        displayMemo = xdb0_ && viewFactor > 0.75f;
      }
      break;
    }
    intensity *= viewFactor;
    xc00_ = intensity;
    const float magnitude = 0.95f * intensity;
    GameLogicMP1(mgr).AddThermalColdScale2(magnitude);
    mBaseDamageMag = magnitude + skThermalHeatThardus;
    if (displayMemo != xdb2_) {
      if (displayMemo) {
        CSamusHudMP1::DisplayHudMemo(CStringTableMPT::GetString("[0552A456]_ThermalVisorOverload"),
                                     "[0552A456]_ThermalVisorOverload",
                                     CHUDMemoParmsMP1(5.f, true));
      }
      xdb2_ = displayMemo;
    }
  }
  const bool wasFlashing = xe10_;
  xe10_ = xdb0_ &&
          GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal &&
          (mThermalFlashState == 1 || mThermalFlashState == 3);
  if (wasFlashing != xe10_) {
    if (CThardusMP1GOC* owner = CThardusMP1GOC::CastToPtr(*GetOwnerGOC())) {
      owner->BigThermalFlashChanged(mgr, xe10_);
    }
  }
}

bool CThardusMP1::PathFound(CStateManager& mgr, float arg) { return xd38_; }

void CThardusMP1::PathFind(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mDestPos = ComputePatrolDest(mgr);
    xc18_ = mDestPos;
    xc24_ = xc18_;
    CPatternedMP1::PathFind(mgr, kStateMsg_Activate, arg);
    break;
  case kStateMsg_Update: {
    const CVector2f pos = Flat(GetTranslation());
    const CVector2f target = Flat(xc24_);
    const CVector3f& delta = CVector3f(pos.GetX() - target.GetX(), 0.f, pos.GetY() - target.GetY());
    if (delta.Magnitude() < 10.f) {
      mDestPos = GetNextPatrolDest(mgr);
      xc18_ = mDestPos;
      xc24_ = xc18_;
      CPatternedMP1::PathFind(mgr, kStateMsg_Activate, arg);
      ++x978_;
    }
    x968_ = GetSteeringVector(mgr, arg);
    break;
  }
  case kStateMsg_Deactivate:
    xd38_ = false;
    BodyCtrl()->DisableLooping();
    break;
  }
  BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
      CVector3f(x968_.GetX(), 0.f, x968_.GetY()), CVector3f::skZeroVector, 1.f));
}

void CThardusMP1::StartTimedThermalFlash(CStateManager& mgr, float duration,
                                         const CActorMP1& actor) {
  if (!xdb0_) {
    xbfc_ = duration;
    xdb1_ = true;
    BeginFlash(mgr, actor);
  }
}

void CThardusMP1::StartBigThermalFlash(CStateManager& mgr, const CActorMP1& actor) {
  if (!xdb0_) {
    xdb0_ = true;
    xdb1_ = false;
    BeginFlash(mgr, actor);
  }
}

void CThardusMP1::EndBigThermalFlash(CStateManager& mgr) {
  xbf8_ = 1.1920929e-07f + xbfc_;
  xdb0_ = false;
}

void CThardusMP1::BeginFlash(CStateManager& mgr, const CActorMP1& actor) {
  if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal) {
    x9c0_ = true;
  }
  if (mThermalFlashState == 0 || mThermalFlashState == 2) {
    mThermalFlashState = 1;
    xbf8_ = 0.f;
  }
  mCurrentRockId = actor.GetUniqueId();
  mCurrentRockPos = actor.GetTranslation();
}

void CThardusMP1::ShakeScreen(CStateManager& mgr, const CVector3f& pos, float magnitude,
                              float distance, float duration) {
  const CVector3f delta = pos - GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  const float distanceToPlayer = delta.Magnitude();
  if (GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraId() ==
      GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetUniqueId()) {
    GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(
        mgr,
        CCameraShakeDataMP1::HardVertShakeDistance(duration, magnitude, distance, GetTranslation()),
        true, true);
  }
  if (xd68_) {
    ShakePlayer(mgr, CMath::NeonMax(magnitude - magnitude / distance * distanceToPlayer, 0.f));
  }
}

void CThardusMP1::Explode(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    xdb5_ = true;
    xd69_ = true;
    SendScriptMsgs(kSS_Arrived, mgr, kSM_None);
    if (CThardusMP1GOC* owner = CThardusMP1GOC::CastToPtr(*GetOwnerGOC())) {
      owner->UnsummonIceStormChanged(mgr, true);
    }
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Forward, pas::kStep_Dodge));
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    xd54_ = true;
    xd69_ = false;
    xdb5_ = false;
    if (CThardusMP1GOC* owner = CThardusMP1GOC::CastToPtr(*GetOwnerGOC())) {
      owner->UnsummonIceStormChanged(mgr, false);
    }
    break;
  }
  }
}

void CThardusMP1::Suck(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    xd69_ = true;
    xdb5_ = true;
    SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    x9c1_ = true;
    break;
  }
}

bool CThardusMP1::StartAttack(CStateManager& mgr, float arg) { return true; }

void CThardusMP1::ShakePlayer(CStateManager& mgr, float intensity) {
  if (intensity > 0.f) {
    CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    const CVector3f delta = GetTranslation() - player.GetTranslation();
    const float distance = delta.Magnitude();
    if (player.GetSurfaceRestraint() != CPlayerMP1::kSR_Air && !player.IsInsideFluid()) {
      const CVector3f baseImpulse = intensity * (40.f * CVector3f::skUpVector);
      CVector3f additionalImpulse = CVector3f::skZeroVector;
      if (distance > 10.f) {
        const CVector3f flatDelta(delta.GetX(), 0.f, delta.GetZ());
        if (flatDelta.IsNormalizable()) {
          additionalImpulse = intensity * (12.5f * flatDelta.AsNormalized());
        }
      }
      const CVector3f impulse = baseImpulse + additionalImpulse;
      player.ApplyImpulseWR(mgr, player.GetMass(mgr) * impulse, CAxisAngle::ZeroRotation());
      player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    }
  }
}

bool CThardusMP1::CanLockOnToRockProjectiles(const CStateManager& mgr) const {
  if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
    return !xdb2_ || mThermalFlashState == 0;
  }
  return true;
}

void CThardusMP1::SetThardusState(CThardusMP1::EThardusState state, CStateManager& mgr) {
  x960_ = state;
  switch (state) {
  case kTS_Patrol:
    SendScriptMsgs(kSS_Patrol, mgr, kSM_None);
    break;
  case kTS_Retreat:
    if (CChar* character = Character()) {
      character->SetReal32Value(mBallRollNode, 0.f);
    }
    SendScriptMsgs(kSS_Retreat, mgr, kSM_None);
    break;
  default:
    break;
  }
}

bool CThardusMP1::ShouldCallForBackup(CStateManager& mgr, float arg) {
  return mStateMachineState.GetTime() > 0.5f &&
         GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Locomotion;
}

bool CThardusMP1::IsDizzy(CStateManager& mgr, float arg) {
  return mStateMachineState.GetTime() > 4.f;
}

CVector3f CThardusMP1::GetOrbitPosition(const CStateManager& mgr) const {
  return GetAimPosition(mgr, 0.f);
}

CVector3f CThardusMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  return GetLctrTransform(rstl::string_l(xdb4_ ? "center_LCTR" : "Neck_1")).GetTranslation();
}

CTransform4f CThardusMP1::GetAudioEmitterTransform() const {
  const CTransform4f locatorXf =
      GetLctrTransform(rstl::string_l(xdb4_ ? "center_LCTR" : "Neck_1"));
  return GetTransform().WithTranslation(locatorXf.GetTranslation());
}

void CThardusMP1::DoubleSnap(CStateManager& mgr, EStateMsg msg, float arg) {}

void CThardusMP1::Faint(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mStateProg = 0;
    xdb4_ = false;
    SetThardusState(kTS_Invalid, mgr);
    const uint count = xbd8_.size();
    for (uint i = 0; i < count; ++i) {
      if (CThardusRockProjectileMP1* rock =
              TCastToPtr< CThardusRockProjectileMP1 >(GameLogicMP1(mgr).ObjectById(xbd8_[i]))) {
        rock->AddGravity(mgr);
      }
    }
    xdc5_ = true;
    break;
  }
  case kStateMsg_Update: {
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_KnockBack) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCKnockBackCmdMP1(CVector3f::skZeroVector, pas::kS_Six));
      }
      break;
    case 1:
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_KnockBack) {
        mStateProg = 3;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    break;
  }
  }
}

bool CThardusMP1::CodeTrigger(CStateManager& mgr, float arg) { return mDoCodeTrigger; }

void CThardusMP1::UpdateTotalHealth(CStateManager& mgr) {
  const uint count = mDestroyableRocks.size();
  float total = 0.f;
  for (uint i = mCurrentRock; i < count; ++i) {
    if (CDestroyableRockMP1* rock = static_cast< CDestroyableRockMP1* >(
            GameLogicMP1(mgr).ObjectById(mDestroyableRocks[i]))) {
      const float hp = i == count - 1 ? 2.f * x9dc_ : x9dc_;
      if (!rock->IsUsingPhazonModel()) {
        total += hp;
      }
      total += rock->HealthInfo(mgr)->GetHP();
    }
  }
  HealthInfo(mgr)->SetHP(total);
}

CAABox CThardusMP1::GetSortingBounds(const CStateManager& mgr) const {
  const CAABox& bounds = GetRenderBoundsCached();
  const CVector3f extent = 0.15f * (bounds.GetMaxPoint() - bounds.GetMinPoint());
  const CVector3f center = bounds.GetCenterPoint();
  return CAABox(center - extent, center + extent);
}

void CThardusMP1::ExposeDestroyableRock(CStateManager& mgr, uint index) {
  const uint count = mRockColliders->GetNumCollisionActors();
  CDestroyableRockMP1* rock =
      static_cast< CDestroyableRockMP1* >(GameLogicMP1(mgr).ObjectById(mDestroyableRocks[index]));
  const TUniqueId colliderId = mRockColliders->GetCollisionDescFromIndex(index).mActorId;
  CCollisionActorMP1* collider =
      TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(colliderId));
  if (rock && collider && !rock->IsUsingPhazonModel()) {
    rock->UsePhazonModel(mgr);
    const float hp = index == count - 1 ? 2.f * x9dc_ : x9dc_;
    *rock->HealthInfo(mgr) = CHealthInfoMP1(hp, 0.f);
    *collider->HealthInfo(mgr) = CHealthInfoMP1(hp, 0.f);
    mDestroyedRocks[index] = true;
    rock->SetRockThermalHeat(skThermalHeatExposedRock);
    if (IsFlashHidden(mgr, mThermalFlashState)) {
      AddParticleEffect(mgr, rock->GetTranslation(), xa50_, xa68_);
    }
    mRockHealths[index] = hp;
    StartBigThermalFlash(mgr, *rock);
    const CVector3f position = rock->GetAudioEmitterTransform().GetTranslation();
    ProcessSoundEvent(xb84_, 0, 1.f, 0, 0.1f, 1000.f, 20, 127, CVector3f::skZeroVector, position,
                      GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr, kTU_No);
  }
}

CVector2f CThardusMP1::GetRepulsorSteering(CStateManager& mgr) {
  const uint count = mRepulsors.size();
  CVector2f ret = CVector2f::skZeroVector;
  const CVector2f pos = Flat(GetTranslation());
  for (uint i = 0; i < count; ++i) {
    const TUniqueId id = mRepulsors[i];
    // An actor with a radius at 0x1e8: its class isn't written yet.
    const CRepulsorMP1* const repulsor =
        TCastToConstPtr< CRepulsorMP1 >(GameLogicMP1(mgr).GetObjectById(id));
    const CVector2f repPos = Flat(reinterpret_cast< const CActorMP1* >(repulsor)->GetTranslation());
    const float radius =
        *reinterpret_cast< const float* >(reinterpret_cast< const char* >(repulsor) + 0x1e8);
    const CVector2f delta = pos - repPos;
    const float distSq = delta.MagSquared();
    if (distSq < radius * radius) {
      CMath::SqrtF(distSq);
      ret = mSteeringBehaviors.Flee2D(*this, repPos);
      break;
    }
  }
  if (!(ret == CVector2f::skZeroVector)) {
    const CVector2f arrival =
        mSteeringBehaviors.Seek2D(*this, Flat(mStartTransform.GetTranslation()));
    ret = CVector2f(arrival.GetX() + 0.f * ret.GetX(), arrival.GetY() + 0.f * ret.GetY());
  }
  return ret;
}

bool CThardusMP1::CanRenderUnsorted(const CStateManager& mgr) const { return false; }

void CThardusMP1::Touch(CActorMP1& other, CStateManager& mgr) {}

CPathFindSearchAdapterMP1* CThardusMP1::GetSearchPath() { return &mPathFindSearch; }
