#include "MetroidPrime/Enemies/CMetroidPrimeMP1.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CExplosionMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CMotionStateMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CAnimationEventListenerGOC.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Components/CFlameThrowerMP1GOC.hpp"
#include "MetroidPrime/Components/CGenericSplineControlGOC.hpp"
#include "MetroidPrime/Components/CHUDBillboardEffectMP1GOC.hpp"
#include "MetroidPrime/Components/CIceAttackProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/CMetroidPrimeRelayMP1GOC.hpp"
#include "MetroidPrime/Components/CMissileTargetMP1GOC.hpp"
#include "MetroidPrime/Components/CPlasmaProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/CPoisonProjectileMP1GOC.hpp"
#include "MetroidPrime/Weapons/CIceAttackProjectileMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CMetroidPrimeRelayMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionUtilsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CPoisonProjectileMP1.hpp"
#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NScriptObjectHelper.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericSplineControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeVulnerabilityCriteria.hpp"
#include "MetroidPrime/ScriptObjects/CEnergyBallMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Weapons/CAuxWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CPlasmaProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeData_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIceAttackWeights_MP1Typedef.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

const float CMetroidPrimeMP1::skColorChangeTime = 0.3f;
const int CMetroidPrimeMP1::skMaxProjectiles = 8;
const float CMetroidPrimeMP1::skMaxReadyTransitionTime = 0.90000004f;
const float CMetroidPrimeMP1::skMaxTractorBeamTransitionTime = 0.8f;
const float CMetroidPrimeMP1::skMaxDrillerTransitionTime = 1.2666667f;
const float CMetroidPrimeMP1::skMaxParasiteQueenBeamTransitionTime = 1.0999999f;
const float CMetroidPrimeMP1::skMaxClawTransitionTime = 0.73333335f;
const float CMetroidPrimeMP1::skMaxEnergyBallTransitionTime = 1.2666667f;
const float CMetroidPrimeMP1::skMaxLungeTransitionTime = 0.90000004f;
const float CMetroidPrimeMP1::skMaxWalkTransitionTime = 1.9666666f;
const float CMetroidPrimeMP1::skLungeApproachDistance = 10.f;
const float CMetroidPrimeMP1::skTractorBeamAttachTime = 0.3f;
const float CMetroidPrimeMP1::skFreezeDuration = 2.f;
const float CMetroidPrimeMP1::skShockDuration = 1.5f;
const float CMetroidPrimeMP1::skFlameDuration = 1.5f;
const float CMetroidPrimeMP1::skFirstPersonSuckForce = 136.5f;
const float CMetroidPrimeMP1::skLockOnSuckForce = 136.5f;
const float CMetroidPrimeMP1::skThirdPersonSuckForce = 31.499998f;
const float CMetroidPrimeMP1::skPlayerOffGroundDuringTractorBeamDistance = 0.75f;
const float CMetroidPrimeMP1::skAvoidMissilesFast = 7.5f;
const float CMetroidPrimeMP1::skAvoidMissilesSlow = 5.f;
const float CMetroidPrimeMP1::skLungDistance = 11.f;
const float CMetroidPrimeMP1::skFaceRadius[4] = {0.92f, 0.92f, 1.15f, 0.92f};
const float CMetroidPrimeMP1::skLungeJumpDistances[3] = {3.f, 7.f, 15.f};
const float CMetroidPrimeMP1::skClawStrikeDistance = 8.f;
const float CMetroidPrimeMP1::skLungeBackJumpDistance = -8.f;
const float CMetroidPrimeMP1::skLongLungBackJumpDistance = -22.f;
const float CMetroidPrimeMP1::skDefaultRunSpeed = 1.f;
const float CMetroidPrimeMP1::skFastRunSpeed = 1.4f;
const float CMetroidPrimeMP1::skPlasmaBallBuildupTime = 0.7f;
static const float skHealthConstants[] = {2420.f, 1760.f, 880.f, 0.f};
static const char* const skDrillerLocators[] = {"driller_LCTR1", "driller_LCTR2"};
static const char* const skTractorBeamLocators[] = {"L_eye_3", "R_eye_3"};
static const char* const skFireEffectNames[] = {"Flame_Head", "Flame_HeadLockOn", "Flame_Lshoulder",
                                                "Flame_Rshoulder"};
static const char* const skHeadLockOnLocator = "Head_LockON_SDK";
static const char* const skJawLocator = "Jaw_1";
static const char* const skBottomToothLocator = "C_bottomtooth";
static const char* const skHeadUpAnimation = "B_headup_additive_body";
static const char* const skEyeTrackingNames[] = {"L_eye_1", "L_eye_2", "L_eye_3",
                                                 "R_eye_1", "R_eye_2", "R_eye_3"};
static const pas::ELocomotionType skLocomotions[] = {pas::kLT_Internal10, pas::kLT_Internal11,
                                                     pas::kLT_Internal12};
static const pas::ETauntType skTaunts[] = {pas::kTT_One, pas::kTT_Two, pas::kTT_Zero};
static const pas::EAnimationState skAttackAnimationStates[] = {
    pas::kAS_MeleeAttack,      pas::kAS_Locomotion,       pas::kAS_ProjectileAttack,
    pas::kAS_ProjectileAttack, pas::kAS_ProjectileAttack, pas::kAS_ProjectileAttack,
    pas::kAS_ProjectileAttack, pas::kAS_ProjectileAttack, pas::kAS_ProjectileAttack,
    pas::kAS_MeleeAttack,      pas::kAS_Locomotion,       pas::kAS_MeleeAttack,
    pas::kAS_Scripted,         pas::kAS_ProjectileAttack};
static const int skAttackSeverity[14][3] = {
    {3, 3, 3}, {-1, -1, -1}, {2, 2, 2}, {5, 5, 5},    {8, 8, 8},   {11, 11, 11}, {1, 1, 1},
    {4, 4, 4}, {7, 7, 7},    {4, 7, 1}, {-1, -1, -1}, {-1, 2, -1}, {-1, -1, -1}, {0, 0, 0},
};
static const pas::ELocomotionType skLocomotionSeverity[14][3] = {
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Internal10, pas::kLT_Internal11, pas::kLT_Internal12},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Internal8, pas::kLT_Internal8, pas::kLT_Internal8},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
    {pas::kLT_Invalid, pas::kLT_Invalid, pas::kLT_Invalid},
};
static const float skInitialSwooshTime = 0.3f;
static const CColor4f skBillboardColor(1.f, 1.f, 1.f, 1.f);

struct SSphereJointInfo {
  const char* name;
  float radius;
};

struct SPrimeOBBJointInfo {
  const char* from;
  const char* to;
  float bounds[3];
};

static const SSphereJointInfo skSphereJoints[] = {
    {"Sphere_LCTR", 1.5f}, {"Skeleton_Root", 2.3f}, {skHeadLockOnLocator, 0.92f}};
static const SPrimeOBBJointInfo skBodyJoints[] = {
    {"R_shoulder", "R_elbow", {0.6f, 0.6f, 0.6f}},
    {"R_elbow", "R_wrist", {0.3f, 0.3f, 0.3f}},
    {"R_wrist", "R_hand_LCTR", {0.3f, 0.3f, 0.3f}},
    {"R_hand_LCTR", "R_leg_LCTR", {0.4f, 1.2f, 0.4f}},
    {"R_front_1", "R_front_2", {0.2f, 0.2f, 0.2f}},
    {"R_front_2", "R_front_3", {0.2f, 0.2f, 0.2f}},
    {"R_front_3", "F_R_leg_LCTR", {0.2f, 0.2f, 0.7f}},
    {"R_stinger_1", "R_stinger_2", {0.2f, 0.2f, 0.2f}},
    {"R_stinger_2", "R_spike_LCTR", {0.2f, 0.2f, 0.2f}},
    {"L_shoulder", "L_elbow", {0.6f, 0.6f, 0.6f}},
    {"L_elbow", "L_wrist", {0.3f, 0.3f, 0.3f}},
    {"L_wrist", "L_hand_LCTR", {0.3f, 0.3f, 0.3f}},
    {"L_hand_LCTR", "L_leg_LCTR", {0.4f, 1.2f, 0.4f}},
    {"L_front_1", "L_front_2", {0.2f, 0.2f, 0.2f}},
    {"L_front_2", "L_front_3", {0.2f, 0.2f, 0.2f}},
    {"L_front_3", "F_L_leg_LCTR", {0.2f, 0.2f, 0.7f}},
    {"L_stinger_1", "L_stinger_2", {0.4f, 0.4f, 0.4f}},
    {"L_stinger_2", "L_spike_LCTR", {0.2f, 0.2f, 0.2f}},
    {"B_shoulder", "B_elbow", {0.8f, 0.8f, 0.8f}},
    {"B_elbow", "B_wrist", {0.7f, 0.7f, 0.7f}},
    {"B_wrist", "B_leg_LCTR", {0.6f, 0.1f, 0.6f}},
    {"Head_LCTR", "Horn_LCTR", {0.8f, 0.1f, 0.6f}},
    {skJawLocator, skBottomToothLocator, {2.f, 0.2f, 0.5f}},
};

static const char* const skElectricLocators[] = {
    "R_front_2",           "L_front_2",           "R_front_1",    "L_front_1",
    skEyeTrackingNames[2], skEyeTrackingNames[3], "R_elbow",      "L_elbow",
    skEyeTrackingNames[0], skEyeTrackingNames[1], "Head",         "Head_LCTR",
    skEyeTrackingNames[4], skEyeTrackingNames[5], "R_shoulder",   "L_shoulder",
    "R_stinger_2",         "L_stinger_2",         "R_spike_LCTR", "L_spike_LCTR"};

static const CMaterialFilterMP1 skBodyFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid),
    CMaterialListMP1(kMT_CollisionActor, kMT_AIPassthrough, kMT_Player));
static const CMaterialFilterMP1 skFloorFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid),
    CMaterialListMP1(kMT_Character, kMT_Player, kMT_ProjectilePassthrough));
static const CIncludeExcludeCollisionFilterMP1 skFloorCollisionFilter(skFloorFilter);
static const CObjectId skShockSound(CGuid(0x10000000, 0x001a, 0xfd20, 0xf0, 0x00, 0x00, 0x00, 0x00,
                                          0x00, 0x13, 0x05));
static const CObjectId skFireSound(CGuid(0x10000000, 0x001a, 0xfd20, 0xf0, 0x00, 0x00, 0x00, 0x00,
                                         0x00, 0x13, 0x06));
static const CDataEnumValue skPlasmaDamage(0x24732dc1);
static const NScriptMsg::EScriptEvent skBeamStarted = {0xcf1159d1};
static const NScriptMsg::EScriptEvent skBeamStopped = {0x8dc9cca3};

static inline bool IsInFrustum(const CFrustumPlanes& frustum, const CAABoxOptional& bounds) {
  return bounds.valid() && frustum.BoxInFrustumPlanes(*bounds);
}

inline inline CMetroidPrimeIceAttackMP1::CMetroidPrimeIceAttackMP1(const SLdrIceAttack_MP1Typedef& properties)
: mParticle1(properties.x0_)
, mParticle2(properties.x10_)
, mParticle3(properties.x20_)
, mDamage(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mContactDamage))
, x60_(properties.xa8_)
, x64_(properties.xac_)
, mFrozenState(properties.x30_, properties.x40_, properties.x50_, CObjectId::Invalid())
, xa8_(properties.x98_)
, xb8_(properties.x60_) {}

inline CMetroidPrimeParasiteQueenAttackMP1::CMetroidPrimeParasiteQueenAttackMP1(
    const SLdrIcePQAttack_MP1Typedef& properties)
: mBeamInfo(NTypedefToMP1Type::SLdrIntroBossAttack_MP1TypedefToBeamInfoMP1(properties.mIntroBossAttack))
, mWeapon(properties.x8c_)
, mDamage(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x9c_))
, mAssets(NTypedefToMP1Type::SLdrSecondaryEffect_MP1TypedefToWeaponAssetInfo(properties.mSecondaryEffect))
, x150_(properties.x180_)
, x154_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x148_))
, x184_(properties.x170_) {}

CMetroidPrimeDataMP1::CMetroidPrimeDataMP1(const SLdrMetroidPrimeData_MP1Typedef& properties,
                                           const CObjectId& areaId)
: mPatternedInfo(NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned))
, mActorParms(NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation))
, mStage(properties.x1188_ - 1)
, mShakeData1(BuildCameraShakeData(properties.x368_))
, mShakeData2(BuildCameraShakeData(properties.x408_))
, mShakeData3(BuildCameraShakeData(properties.x4a8_))
, mIceAttack(properties.mIceAttack)
, mParticle1(properties.x0_)
, mBeams(LoadParasiteQueenBeams(properties))
, mBeamSound(properties.xc0c_)
, mBeamSoundVolume(properties.x118c_)
, mWeapon1(properties.x10_)
, mDamage1(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.xc1c_))
, mShakeData4(BuildCameraShakeData(properties.xc44_))
, mWeapon2(properties.x20_)
, mDamage2(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.xce4_))
, mShakeData5(BuildCameraShakeData(properties.xd0c_))
, mPoisonInfo(NTypedefToMP1Type::SLdrPoisonMissileCloud_MP1TypedefToPoisonInfo(properties.mPoisonMissileCloud, areaId))
, mDamage3(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.xe48_))
, mShakeData6(BuildCameraShakeData(properties.xe70_))
, mParticle2(properties.x30_)
, mSwoosh(properties.x40_)
, mParticle3(properties.x50_)
, mParticle4(properties.x60_)
, mShadowSize(properties.mProjectedShadowDataMP1.x0_)
, mShadowOpacity(properties.mProjectedShadowDataMP1.x4_)
, mVulnerabilities(LoadVulnerabilities(properties)) {
  const SLdrMaterialVariableInfoMP1& variable = properties.mMaterialVariableInfoMP1;
  if (!variable.x0_.empty() && !variable.x18_.empty()) {
    CFourCC name('----');
    if (CFourCC::TryParse(variable.x18_, name)) {
      mVariable = NMaterialInstance::CVariableBindingKey::Generate(
          NMaterialInstance::generate_material_set_hash(variable.x0_), name);
    }
  }
}

CMetroidPrimeDataMP1::CMetroidPrimeDataMP1(const CMetroidPrimeDataMP1& other) = default;

CMetroidPrimeDataMP1::~CMetroidPrimeDataMP1() = default;

CMetroidPrimeDataMP1& CMetroidPrimeDataMP1::operator=(const CMetroidPrimeDataMP1& other) = default;

CMetroidPrimeMP1::TBeams
CMetroidPrimeDataMP1::LoadParasiteQueenBeams(const SLdrMetroidPrimeData_MP1Typedef& properties) {
  CMetroidPrimeMP1::TBeams beams;
  beams.push_back(CMetroidPrimeParasiteQueenAttackMP1(properties.x5fc_));
  beams.push_back(CMetroidPrimeParasiteQueenAttackMP1(properties.x780_));
  beams.push_back(CMetroidPrimeParasiteQueenAttackMP1(properties.x904_));
  beams.push_back(CMetroidPrimeParasiteQueenAttackMP1(properties.xa88_));
  return beams;
}

CCameraShakeDataMP1
CMetroidPrimeDataMP1::BuildCameraShakeData(const SLdrIdleCameraShakeData_MP1Typedef& data) {
  const CMetroidPrimeCameraShakeDataMP1 shake = {
      data.mUseDistance,
      data.mDuration,
      data.mSfxDist,
      NTypedefToMP1Type::SLdrHorizontalMotion_MP1TypedefToCameraShakeAxisData(data.mShakerX),
      NTypedefToMP1Type::SLdrHorizontalMotion_MP1TypedefToCameraShakeAxisData(data.mShakerY),
      NTypedefToMP1Type::SLdrHorizontalMotion_MP1TypedefToCameraShakeAxisData(data.mShakerZ),
      NCameraShakeDataMP1::ECameraShakerOverrideType(data.mCameraShakerOverrideTypeMP1),
      NCameraShakeDataMP1::ECameraShakerRotationOverrideDirection(data.mCameraShakerRotationOverrideDirection),
      data.mOverrideDuration,
      data.mOverrideDistance,
      data.mOverrideMagnitude,
      data.mOscillationMagnitude,
      data.mOscillationPeriod,
      data.x8c_,
      data.x90_,
      data.x94_,
      data.mUseOverride,
      data.mUseRotation};
  return shake.CreateCameraShakeData();
}

CMetroidPrimeMP1::TVulnerabilities
CMetroidPrimeDataMP1::LoadVulnerabilities(const SLdrMetroidPrimeData_MP1Typedef& properties) {
  CMetroidPrimeMP1::TVulnerabilities vulnerabilities;
  vulnerabilities.push_back(CMetroidPrimeMP1::CVulnerabilityEntry(properties.xf10_));
  vulnerabilities.push_back(CMetroidPrimeMP1::CVulnerabilityEntry(properties.xfa0_));
  vulnerabilities.push_back(CMetroidPrimeMP1::CVulnerabilityEntry(properties.x1030_));
  vulnerabilities.push_back(CMetroidPrimeMP1::CVulnerabilityEntry(properties.x10c0_));
  return vulnerabilities;
}

uint CMetroidPrimeDataMP1::VerifyExportCount(CInputStream& in) { return in.Get< uint >(); }

CCameraShakeDataMP1 CMetroidPrimeCameraShakeDataMP1::CreateCameraShakeData() const {
  return CCameraShakeDataMP1::CreateFromData(
      mShakerX, mShakerY, mShakerZ, mDuration, mUseDistance, mSfxDist, mOverrideDuration,
      mOverrideDistance, mUseOverride, mOverrideType, mOverrideMagnitude, mOscillationMagnitude,
      mOscillationPeriod, mUseRotation, xec_, xf0_, xf4_, mRotationDirection);
}

CMetroidPrimeMP1::CVulnerabilityEntry::CVulnerabilityEntry(
    const SLdrIceVulnerability_MP1Typedef& properties)
: mVulnerability(NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability))
, mColor(NTypedefToMP1Type::SLdrColorToColor4f(properties.mColor)) {
  x78_[0] = properties.x84_;
  x78_[1] = properties.x88_;
}

CMetroidPrimeMP1::CMetroidPrimeAttackWeights::CMetroidPrimeAttackWeights(
    const SLdrIceAttackWeights_MP1Typedef& properties)
: mWeights(LoadAttackWeights(properties)) {}

rstl::reserved_vector< float, 14 >
CMetroidPrimeMP1::CMetroidPrimeAttackWeights::LoadAttackWeights(
    const SLdrIceAttackWeights_MP1Typedef& properties) {
  rstl::reserved_vector< float, 14 > weights;
  weights.push_back(properties.x0_);
  weights.push_back(properties.x4_);
  weights.push_back(properties.x8_);
  weights.push_back(properties.xc_);
  weights.push_back(properties.x10_);
  weights.push_back(properties.x14_);
  weights.push_back(properties.x18_);
  weights.push_back(properties.x1c_);
  weights.push_back(properties.x20_);
  weights.push_back(properties.x24_);
  weights.push_back(properties.x28_);
  weights.push_back(properties.x2c_);
  weights.push_back(properties.x30_);
  weights.push_back(properties.x34_);
  return weights;
}

float CMetroidPrimeMP1::CMetroidPrimeAttackWeights::GetAttackWeight(EAttackType type) const {
  return mWeights[type];
}

CMetroidPrimeMP1::CMetroidPrimeMP1(
    CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
    const CModelDataMP1& model, const CPatternedInfoMP1& pInfo,
    const CActorParametersMP1& actorParms, int stage, const CCameraShakeDataMP1& shakeData1,
    const CCameraShakeDataMP1& shakeData2, const CCameraShakeDataMP1& shakeData3,
    const CMetroidPrimeIceAttackMP1& iceAttack, CObjectId particle1, const TBeams& beams,
    const CObjectId& beamSound, float beamSoundVolume, CObjectId weapon1,
    const CDamageInfoMP1& damage1, const CCameraShakeDataMP1& shakeData4, CObjectId weapon2,
    const CDamageInfoMP1& damage2, const CCameraShakeDataMP1& shakeData5,
    const CPoisonInfoMP1& poisonInfo, const CDamageInfoMP1& damage3,
    const CCameraShakeDataMP1& shakeData6, CObjectId particle2, CObjectId swoosh,
    CObjectId particle3, CObjectId particle4, int shadowSize, float shadowOpacity,
    const TVulnerabilities& vulnerabilities)
: CPatternedMP1(kPA_MetroidPrime, kFT_Zero, info, xf, model, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Flyer, actorParms, CKnockBackMgrMP1::kCS_Large)
, mExternalData(mgr)
, mRelayId(kInvalidUniqueId)
, mCollisionManager(nullptr)
, x838_(1)
, x83c_(1)
, x840_(0)
, x844_(0)
, x848_(0)
, x84c_(false)
, mDeflectSoundTime(0.f)
, mVulnerabilities(vulnerabilities)
, mFaceHealth(220.f, 0.f)
, xbd0_(0.f)
, mHeadColActor(kInvalidUniqueId)
, xbd8_(3)
, xbdc_(3)
, mBeamColor(0.f, 0.f, 0.f, 1.f)
, xbf0_(0.f, 0.f, 0.f, 1.f)
, xc00_(0.f, 0.f, 0.f, 1.f)
, xc10_(0.f)
, mHeadUpAdditiveBodyAnimIndex(
      GetAnimationData()->GetAnimIdByName(string_hashed_case_l(skHeadUpAnimation)))
, xc18_(0.f)
, xc1c_(0.f)
, xc20_0_(false)
, xc20_1_(false)
, xc20_2_(false)
, xc20_3_(false)
, xc20_4_(false)
, mUnderbodyMin(CVector3f::skZeroVector)
, mUnderbodyMax(CVector3f::skZeroVector)
, xc3c_(5.f)
, xc40_0_(false)
, xc44_(-1)
, xc48_(stage)
, xc4c_(0.f)
, xc50_(4.f)
, xc54_(5.f)
, xc58_(0)
, mIceAttack(iceAttack)
, mPlasmaProjectileIds(4, kInvalidUniqueId)
, x13c0_(NParticleUtilsMP1::build_gen_description(particle1, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, x13d0_(NParticleUtilsMP1::elementgen_build(GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), x13c0_,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), this, mExternalData.mData)))
, mCurPlasmaProjectile(-1)
, x13e4_(0.f)
, x13e8_(CVector3f::skZeroVector)
, x13f4_(CVector3f::skZeroVector)
, x1400_(false)
, mBeamSound(TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, beamSound,
                                                               GetArea()->GetAssetId()))
, mBeamSoundVolume(beamSoundVolume)
, x1428_(weapon1, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), damage1)
, x1470_(shakeData4)
, x1580_(weapon2, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), damage2)
, x15c8_(shakeData5)
, mPoisonInfo(poisonInfo)
, mMissileTarget(kInvalidUniqueId)
, x1784_(0)
, x1788_(damage3)
, x17b8_(shakeData6)
, x18c8_(NParticleUtilsMP1::electric_build_description("Effect_Electric"))
, x18d8_(static_cast< CParticleElectric* >(NParticleUtilsMP1::electric_build(GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), x18c8_,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), this, mExternalData.mData))))
, x18e8_(0.f)
, x18ec_(0.f)
, x18f4_(false)
, x18f5_(false)
, x1998_(NParticleUtilsMP1::build_gen_description(particle3, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, x19a8_(NParticleUtilsMP1::build_gen_description(particle4, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, x19b8_(NParticleUtilsMP1::elementgen_build(GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), x1998_,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), this, mExternalData.mData)))
, mBillboardId(kInvalidUniqueId)
, x19e4_(kInvalidUniqueId)
, x19e8_(0.f)
, x19ec_(75.f, 0.f)
, x19f8_0_(false)
, x19f8_1_(false)
, x19f8_2_(false)
, x19f8_3_(false)
, x1a4c_(0.f)
, x1a50_(-1)
, x1a54_(0.f)
, x1a58_(0.f)
, x1a5c_(0.f)
, x1a60_(0.f)
, x1a68_(shakeData1)
, mNextAttack(-1)
, x1cac_(0)
, x1cb0_(shakeData2)
, x1dc0_(shakeData3)
, mShadowOpacity(shadowOpacity)
, mShadow(NEW CShadowProjectorMP1(kSPS_Decal, shadowSize,
                                  NCustomRender::SShadowMapLodParams{0, 0, 255}))
, x1ee0_(0)
, x1ee4_(kInvalidAreaUniqueId)
, x1ee8_(-1)
, x1eec_(CObjectId::Invalid())
, x1efc_0_(false)
, x1efc_1_(false) {
  const CEntityGOC& entity = *info.GetOwner()->EntityGOC();
  const CObjectId& area = entity.GetAreaAssetId();
  const rstl::ncrc_ptr< CSceneProxy >& scene = entity.GetArea()->GetSceneProxy();
  for (int i = 0; i < beams.size(); ++i) {
    const CMetroidPrimeParasiteQueenAttackMP1& beam = beams[i];
    mBeamInfos.push_back(beam.mBeamInfo);
    mBeamAssets.push_back(beam.mAssets);
    x12a8_.push_back(beam.x184_);
    x12ec_.push_back(rstl::pair< float, CDamageInfoMP1 >(beam.x150_, beam.x154_));
    const CObjectId weapon = beam.mWeapon;
    mPlasmaInfos.emplace_back(CProjectileInfoMP1(weapon, area, beam.mDamage));
    mPlasmaInfos[i].Token().Lock();
  }
  KnockBackCtrl().EnableKnockBackPhysics(false);
  KnockBackCtrl().SetEnableBurn(false);
  KnockBackCtrl().SetEnableFreeze(false);
  x1428_.Token().Lock();
  x1580_.Token().Lock();
  if (particle2 != CObjectId::Invalid()) {
    x18f8_.push_back(NParticleUtilsMP1::build_gen_description(particle2, area));
    x18f8_.push_back(NParticleUtilsMP1::build_gen_description(particle2, area));
  }
  x1920_.push_back(NParticleUtilsMP1::build_swoosh_description(swoosh, area));
  x1920_.push_back(NParticleUtilsMP1::build_swoosh_description(swoosh, area));
  if (particle2 != CObjectId::Invalid()) {
    x1948_.push_back(rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(scene, x18f8_[0],
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), this, mExternalData.mData))));
    x1948_.push_back(rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(scene, x18f8_[1],
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), this, mExternalData.mData))));
  }
  x1970_.push_back(rstl::auto_ptr< CParticleSwoosh >(NParticleUtilsMP1::swoosh_build(x1920_[0], scene,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData))));
  x1970_.push_back(rstl::auto_ptr< CParticleSwoosh >(NParticleUtilsMP1::swoosh_build(x1920_[1], scene,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData))));
  for (rstl::auto_ptr< CParticleSwoosh >& particles : x1970_) {
    particles->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
  x19c8_.push_back(skInitialSwooshTime);
  x19c8_.push_back(skInitialSwooshTime);
  x19d4_.push_back(0.f);
  x19d4_.push_back(2.f);
}

void CMetroidPrimeMP1::PlayStatusSound(bool enable, const CObjectId& id) {
  if (enable) {
    if (!(x1eec_ == id)) {
      if (x18f0_.IsValid()) {
        x18f0_.Stop();
        x18f0_.SetNull();
      }
      x1eec_ = id;
      x18f0_ = NMP1AudioUtils::CSfxManager::AddEmitter(
          id, *GetOwnerGOC(), GetAudioEmitterTransform(), CVector3f::skZeroVector, 127, true, true,
          127, 0);
    }
  } else {
    x18f0_.Stop();
    x18f0_.SetNull();
    if (x1eec_ == id) {
      x1eec_ = CObjectId::Invalid();
    }
  }
}

void CMetroidPrimeMP1::CreateCollisionActors(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(26);
  const CAnimDataMP1& animData = *GetAnimationData();
  for (uint i = 0; i < 23; ++i) {
    const SPrimeOBBJointInfo& joint = skBodyJoints[i];
    const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::OBBAutoSizeCollision(
        animData.GetLocatorSegId(rstl::string_l(joint.from)),
        animData.GetLocatorSegId(rstl::string_l(joint.to)),
        CVector3f(joint.bounds[0], joint.bounds[2], joint.bounds[1]),
        SJointCollisionDescriptionMP1::kOT_One,
        rstl::string_l(joint.from) + rstl::string_l(joint.to), 200.f);
    joints.push_back(desc);
  }
  for (uint i = 0; i < 3; ++i) {
    const SSphereJointInfo& joint = skSphereJoints[i];
    const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
        animData.GetLocatorSegId(rstl::string_l(joint.name)), joint.radius,
        rstl::string_l(joint.name), 200.f);
    joints.push_back(desc);
  }
  mCollisionManager.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, GetActive()));
  for (uint i = 0; i < mCollisionManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mCollisionManager->GetCollisionDescFromIndex(i);
    if (desc.mName == rstl::string_l(skHeadLockOnLocator)) {
      mHeadColActor = desc.mActorId;
    }
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(desc.mActorId))) {
      actor->SetDamageVulnerability(*GetDamageVulnerability());
      actor->SetWeaponCollisionResponseType(EWeaponCollisionResponseTypes(109));
      if (desc.mName == rstl::string_l("Skeleton_Root")) {
        MoveScannableObjectInfoToActor(actor, mgr);
      }
    }
  }
  mCollisionManager->AddMaterialList(mgr, CMaterialListMP1(kMT_AIJoint, kMT_CameraPassthrough));
  SetMaterialFilter(mgr, skBodyFilter);
  AddMaterial(kMT_ProjectilePassthrough, mgr);
  RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
  ResetFaceHealth(mgr);
}

void CMetroidPrimeMP1::SetFunctorsActive(CStateManager&, bool) {}

void CMetroidPrimeMP1::UpdateCollision(CStateManager& mgr, float dt) {
  mCollisionManager->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
}

void CMetroidPrimeMP1::UpdateEyeTracking(CStateManager& mgr, float dt) {
  AnimationData()->PreRender(mgr);
  for (int i = 0; i < mEyeTracking.size(); ++i) {
    mEyeTracking[i].Update(dt);
    mEyeTracking[i].PreRender(mgr, *AnimationData(), GetTransform(), GetModelData()->GetScale(),
                              *GetBodyCtrl());
  }
  if (GetPreRenderClipped()) {
    SetPreRenderClipped(!x19f8_0_);
  }
}

void CMetroidPrimeMP1::UpdateFaceHealth(CStateManager& mgr) {
  if (CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadColActor))) {
    if (actor->HealthInfo(mgr)->GetHP() <= 0.f && !xc20_4_) {
      xc20_4_ = true;
      --xbd8_;
      if (xbd8_ == 0) {
        SetWasHit(true);
      }
    }
    if (xc20_4_) {
      ResetFaceHealth(mgr);
    }
    if (static_cast< uint >(xc48_) < 4) {
      if (xc40_0_) {
        HealthInfo(mgr)->SetHP(skHealthConstants[rstl::max_val(0, xc48_ - 1)]);
      } else {
        const float base = skHealthConstants[xc48_];
        const float remaining = mFaceHealth.GetHP() * (xbd8_ - 1);
        const float current = rstl::max_val(actor->HealthInfo(mgr)->GetHP(), 0.f);
        HealthInfo(mgr)->SetHP(base + remaining + current);
      }
    }
  }
}

void CMetroidPrimeMP1::SetFaceVulnerable(CStateManager& mgr, bool enable) {
  xc20_1_ = enable;
  SetFaceVulnerability(mgr, static_cast< EVulnerabilities >(x838_), enable);
  if (HasAnimation()) {
    AnimationData()->SetEffectState(rstl::string_l("Eyes"), enable, mgr);
  }
  if (enable) {
    SetTargetColor(mVulnerabilities[x838_].mColor, mgr);
  } else {
    SetTargetColor(CColor4f(0.f, 0.f, 0.f, 1.f), mgr);
  }
}

void CMetroidPrimeMP1::SetFaceVulnerability(CStateManager& mgr, EVulnerabilities vulnerability,
                                            bool enable) {
  if (x838_ != vulnerability) {
    AnimationData()->SetEffectState(rstl::string_l("ColorChange"), true, mgr);
    const TAreaId area = GetAreaId();
    NMP1AudioUtils::C3DEmitterParmData emitter(1000.f, 0.1f, 1, 127, 20);
    emitter.mTransform = GetAudioEmitterTransform();
    emitter.mVelocity = CVector3f(0.f, 0.f, 0.f);
    emitter.mSfxId = NMP1AudioSounds::SFXmtb_b_colorchg_00_oneshot;
    NMP1AudioUtils::CSfxManager::AddEmitter(emitter, true, false, 0x7f, ushort(area.Value()));
  }
  x838_ = vulnerability;
  SetTargetColor(mVulnerabilities[x838_].mColor, mgr);
  if (CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadColActor))) {
    if (enable) {
      actor->SetDamageVulnerability(mVulnerabilities[x838_].mVulnerability);
      actor->AddMaterial(kMT_Target, kMT_Orbit, mgr);
      actor->SetWeaponCollisionResponseType(EWeaponCollisionResponseTypes(45));
      const float scale = HasModelData() ? GetModelData()->GetScale().GetX() * 1.7320508f : 2.5f;
      actor->SetSphereRadius(0.57735026f * scale * skFaceRadius[x838_]);
    } else {
      actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneVulnerability);
      GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                     CPlayerMP1::kOB_ActivateOrbitSource, mgr);
      actor->RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
      actor->SetWeaponCollisionResponseType(EWeaponCollisionResponseTypes(109));
    }
  }
}

void CMetroidPrimeMP1::UpdateTractorBeams(float dt, CStateManager& mgr) {
  float pull = 0.f;
  if (GetBodyCtrl()->GetPercentageFrozen() > 0.f && x19f8_0_) {
    EnableTractorBeams(mgr, false);
    x19f8_1_ = true;
  }
  for (int i = 0; i < 2; ++i) {
    x19c8_[i] -= dt;
    x19d4_[i] += 5.f * dt;
    const float time = x19c8_[i] / skTractorBeamAttachTime;
    const CVector3f eye =
        GetLctrTransform(rstl::string_l(skTractorBeamLocators[i])).GetTranslation();
    const CVector3f playerCenter = GameLogicMP1(mgr).GetPlayer()->GetTranslation() +
                                   gpTweakPlayer->GetPlayerBallHalfExtent() * CVector3f::skUpVector;
    const CVector3f target = playerCenter + (eye - playerCenter).AsNormalized() *
                                                gpTweakPlayer->GetPlayerBallHalfExtent();
    if (x19f8_0_) {
      const float extension = CMath::Clamp(0.f, 2.f * time - 1.f, 1.f);
      const float width = CMath::Clamp(0.f, 0.5f + time, 1.f);
      const CVector3f end = CVector3f::Lerp(target, eye, extension);
      UpdateTractorBeamFX(eye, end, static_cast< ETractorbeamPosition >(i), 2.f * width,
                          0.5f * width, x19d4_[i]);
      x1970_[i]->HACK_FullUpdateForPreGenerated(dt);
      if (width <= 0.f) {
        pull += 1.f;
        if (!GameLogicMP1(mgr).LineOfSightTest(
                eye, end,
                CMaterialFilterMP1::MakeIncludeExclude(
                    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_Player, kMT_CollisionActor)),
                this) &&
            GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() ==
                CPlayerMP1::kMS_Morphed) {
          x19f8_1_ = true;
        }
      } else if (extension <= 0.f) {
        pull += 1.f - width;
      }
      x19b8_->SetExternalTranslation(end);
    } else if (CParticleSwoosh::GetTotalAliveCount() != 0) {
      const float extension = CMath::Clamp(0.f, 3.f * time - 2.f, 1.f);
      const float width = CMath::Clamp(0.f, 0.5f + time, 1.f);
      const CVector3f end = CVector3f::Lerp(eye, target, extension);
      UpdateTractorBeamFX(eye, end, static_cast< ETractorbeamPosition >(i), width, width,
                          x19d4_[i]);
      x1970_[i]->Update(dt, NParticle::TUpdateFlags(1));
    }
    if (i < x1948_.size()) {
      x1948_[i]->Update(dt, NParticle::TUpdateFlags(1));
    }
  }
  x19b8_->Update(dt, NParticle::TUpdateFlags(1));
  if (0.5f * pull > 0.9f && x19f8_0_) {
    x19b8_->SetParticleEmission(true, CParticleGen::kR_Yes);
    EnableTractorBeamVisorEffect(mgr, true);
  }
  if (__builtin_fabsf(pull) < 1e-05f) {
    return;
  }
  if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    if (GameLogicMP1(mgr).GetPlayer()->GetMorphBall()->IsBoosting()) {
      x19f8_1_ = true;
    }
    if (GameLogicMP1(mgr).GetPlayer()->GetControllerJostleRate() == 1.f) {
      x19f8_1_ = true;
    }
  }
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f jaw = GetLctrTransform(rstl::string_l(skJawLocator)).GetTranslation();
  const CVector3f direction = (jaw - player.GetTranslation()).AsNormalized();
  const float acceleration = player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed
                                 ? skThirdPersonSuckForce
                                 : skFirstPersonSuckForce;
  if ((x19f8_2_ && pull > 0.75f) || x19e8_ > 0.f) {
    const float mass = player.GetMass(mgr);
    if (x19f8_2_) {
      x19f8_2_ = false;
      x19e8_ = CMath::SqrtF(1.5f / kGravityAccel);
    } else {
      x19e8_ -= dt;
    }
    const float force = mass * CMath::SqrtF(1.5f * kGravityAccel);
    player.ApplyImpulseWR(mgr, force * CVector3f::skUpVector * dt, CAxisAngle::ZeroRotation());
    player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
  }
  const float mass = player.GetMass(mgr);
  player.ApplyImpulseWR(mgr, 0.5f * pull * (acceleration * (direction * mass)) * dt,
                        CAxisAngle::ZeroRotation());
  player.SetAccelerationChangeTimer(2.f * dt);
}

void CMetroidPrimeMP1::UpdateTractorBeamFX(const CVector3f& from, const CVector3f& to,
                                           ETractorbeamPosition index, float width, float height,
                                           float phase) {
  CElementGen* const particles = index < x1948_.size() ? x1948_[index].get() : nullptr;
  CParticleSwoosh& swoosh = *x1970_[index];
  CVector3f delta = to - from;
  const float distance = delta.Magnitude();
  CVector3f swooshDelta = delta;
  if (!close_enough(delta, CVector3f::skZeroVector, 0.0001f)) {
    CVector3f position = from;
    const CTransform4f orientation =
        CTransform4f::LookAt(CVector3f::skZeroVector, delta, CVector3f::skUpVector, 1.9073486e-06f);
    const int count = static_cast< int >(2.f * distance + 1.f);
    const float step = 1.f / count;
    delta = step * delta;
    if (particles != nullptr) {
      particles->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
    for (int i = 0; i < count; ++i) {
      const float t = step * i;
      const float x = t * CMath::FastCosR(i + phase) * width;
      const float y = t * CMath::FastSinR(i) * height;
      const CVector3f offset = i > 0 ? orientation * CVector3f(x, y, 0.f) : CVector3f::skZeroVector;
      if (particles != nullptr) {
        NParticleUtilsMP1::elementgen_set_translation(*particles, position + offset);
        NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(
            *particles, 1);
      }
      position += delta;
    }
    if (particles != nullptr) {
      particles->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
    CVector3f swooshPosition = from;
    const float swooshStep = 1.f / (swoosh.GetNodeCount() - 1);
    swooshDelta = swooshStep * swooshDelta;
    for (int i = 0; i < swoosh.GetNodeCount(); ++i) {
      const float t = swooshStep * i;
      const float x = t * CMath::FastCosR(i + phase) * width;
      const float y = t * CMath::FastSinR(i) * height;
      const CVector3f offset = i > 0 ? orientation * CVector3f(x, y, 0.f) : CVector3f::skZeroVector;
      SSwooshData& segment = swoosh.GetNode(i);
      segment.mTranslation = swooshPosition + offset;
      segment.mOrientation = CQuaternion::FromMatrix(orientation);
      swooshPosition += swooshDelta;
    }
  }
}

void CMetroidPrimeMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                       EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile:
    switch (xc58_) {
    case 6: {
      const CTransform4f locator = GetLctrTransform(node);
      CTransform4f xf = CTransform4f::LookAt(locator.GetTranslation() + CVector3f(0.f, 1.5f, 0.f),
                                             GameLogicMP1(mgr).GetPlayer()->GetTranslation(),
                                             CVector3f::skUpVector, 1.9073486e-06f);
      // The game drops the result: these projectiles never lean.
      xf.RotateY(CRelAngle::FromDegrees(Area()->Random().RangeF(-20.f, 20.f)));
      const CObjectId& area = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
      const TUniqueId id = CIceAttackProjectileMP1GOC::CreateIceAttackProjectileGameObject(
          mgr, GetOwnerGOC()->EntityGOC()->GetAreaId(),
          rstl::string_l("MetroidPrime_IceAttackProjectile"),
          NParticleUtilsMP1::build_gen_description(mIceAttack.GetParticle1(), area),
          NParticleUtilsMP1::build_gen_description(mIceAttack.GetParticle2(), area),
          NParticleUtilsMP1::build_gen_description(mIceAttack.GetParticle3(), area),
          GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), xf,
          mIceAttack.mDamage, CAABox(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f)),
          mIceAttack.x60_, CRelAngle::FromDegrees(mIceAttack.x64_).AsRadians(), mIceAttack.mFrozenState,
          mIceAttack.xa8_, mIceAttack.xb8_);
      if (CIceAttackProjectileMP1* const projectile =
              static_cast< CIceAttackProjectileMP1* >(GameLogicMP1(mgr).ObjectById(id))) {
        projectile->SetUseWorldRay(true);
      }
      break;
    }
    case 5:
      if ((x1784_++ & 3) == 0) {
        const CTransform4f locator = GetLctrTransform(node);
        CTransform4f xf =
            CTransform4f::LookAt(locator.GetTranslation() + 0.5f * locator.GetColumn(2),
                                 locator.GetTranslation() + 1.5f * GetTransform().GetColumn(2),
                                 CVector3f::skUpVector, 1.9073486e-06f);
        xf.RotateLocalY(CRelAngle::FromDegrees(Area()->Random().RangeF(-30.f, 30.f)));
        const TUniqueId id = CPoisonProjectileMP1GOC::CreatePoisonProjectileGameObject(
            true, mgr, GetAreaId(), ProjectileInfo()->Token(), kWT_AI, xf, kMT_Character,
            ProjectileInfo()->GetDamage(), GetUniqueId(), mPoisonInfo, mMissileTarget,
            CWeaponMP1::kPA_BigProjectile | CWeaponMP1::kPA_PlayerUnFreeze,
            CVector3f(1.f, 1.f, 1.f), rstl::optional_object< TLockedToken< CGenDescription > >(),
            CObjectId::Invalid(), false);
        if (CPoisonProjectileMP1* const projectile =
                TCastToPtr< CPoisonProjectileMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
          CProjectileWeaponMP1& weapon = projectile->Projectile();
          const CVector3f velocity = weapon.GetVelocity();
          weapon.SetVelocity(Area()->Random().RangeF(0.95f, 1.2f) * velocity);
          projectile->SetCameraShakeData(x1470_);
        }
        break;
      }
      // fallthrough
    case 2:
    case 3:
    case 4: {
      const CTransform4f locator = GetLctrTransform(node);
      CTransform4f xf =
          CTransform4f::LookAt(locator.GetTranslation() + 0.5f * locator.GetColumn(2),
                               locator.GetTranslation() + 1.5f * GetTransform().GetColumn(2),
                               CVector3f::skUpVector, 1.9073486e-06f);
      xf.RotateLocalY(CRelAngle::FromDegrees(Area()->Random().RangeF(-30.f, 30.f)));
      const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
          true, mgr, ProjectileInfo()->Token(), kWT_AI, xf, kMT_Character,
          ProjectileInfo()->GetDamage(), GetUniqueId(), GetAreaId(), mMissileTarget,
          CWeaponMP1::kPA_BigProjectile | CWeaponMP1::kPA_PlayerUnFreeze, false,
          CVector3f(1.f, 1.f, 1.f), rstl::optional_object< TLockedToken< CGenDescription > >(),
          rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
          CObjectId::Invalid(), false, 1.f);
      if (CEnergyProjectileMP1* const projectile =
              TCastToPtr< CEnergyProjectileMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
        CProjectileWeaponMP1& weapon = projectile->Projectile();
        const CVector3f velocity = weapon.GetVelocity();
        weapon.SetVelocity(Area()->Random().RangeF(0.95f, 1.55f) * velocity);
        projectile->SetCameraShakeData(x1470_);
      }
      break;
    }
    case 12:
      LaunchEnergyBall(mgr);
      break;
    }
    handled = true;
    break;
  case kUE_DamageOn:
    switch (xc58_) {
    case 7:
      EnableParasiteQueenProjectile(mgr, true);
      break;
    case 11:
      EnableTractorBeams(mgr, true);
      x19f8_2_ = true;
      break;
    }
    handled = true;
    break;
  case kUE_DamageOff:
    switch (xc58_) {
    case 7:
      EnableParasiteQueenProjectile(mgr, false);
      break;
    case 11:
      EnableTractorBeams(mgr, false);
      break;
    }
    break;
  case kUE_ScreenShake: {
    CCameraShakeDataMP1 shake = x1a68_;
    switch (xc58_) {
    case 0:
      shake = x1a68_;
      break;
    case 9:
      shake = x1dc0_;
      break;
    case 10:
      shake = x1cb0_;
      break;
    case 1: {
      const float distance = (GameLogicMP1(mgr).GetPlayer()->GetTranslation() -
                              GetLctrTransform(node).GetTranslation())
                                 .Magnitude();
      if (distance < x1788_.GetRadius()) {
        const float scale = 1.f - distance / x1788_.GetRadius();
        // The radius is made from the damage of the radius in the game.
        const CDamageInfoMP1 damage(x1788_.GetWeaponMode(), scale * x1788_.GetDamage(),
                                    scale * x1788_.GetRadiusDamage(),
                                    scale * x1788_.GetKnockBackPower(), CObjectId::Invalid(), 1.f,
                                    CDataEnumValue(), false);
        GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(),
                                      GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
                                      damage, NStateManagerLogicDefaults::default_damage_filter(),
                                      NStateManagerLogicDefaults::default_knockback_dir(),
                                      rstl::optional_object< CVector3f >(), true);
      }
      shake = x17b8_;
      shake.SetAttenuation(x1788_.GetRadius(), GetLctrTransform(node).GetTranslation());
      break;
    }
    }
    if (!GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera()) {
      GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(mgr, shake, true, true);
    }
    break;
  }
  case kUE_EffectOn:
    if (xc58_ == 7) {
      x13d0_->SetParticleEmission(true, CParticleGen::kR_Yes);
      if (CPlasmaProjectileMP1* projectile = static_cast< CPlasmaProjectileMP1* >(
              GameLogicMP1(mgr).ObjectById(mPlasmaProjectileIds[x838_]))) {
        CColor4f color = projectile->GetInnerColor();
        color.SetAlpha(1.f);
        x13d0_->SetModulationColor(CColor4i::FromColor4f(color), true);
      }
    }
    break;
  case kUE_EffectOff:
    x13d0_->SetParticleEmission(false, CParticleGen::kR_Yes);
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

void CMetroidPrimeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId other,
                                       CStateManager& mgr) {
  bool handled = false;
  switch (msg) {
  case kSM_Activate:
    mCollisionManager->SetActive(mgr, true);
    break;
  case kSM_Deactivate:
    mCollisionManager->SetActive(mgr, false);
    break;
  case kSM_Registered:
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    SetDrawShadow(false);
    BodyCtrl()->Activate(mgr);
    BodyCtrl()->SetLocomotionType(skLocomotions[1]);
    SetupEyeTracking();
    CreateCollisionActors(mgr);
    SetFaceVulnerable(mgr, true);
    EnableEyeTracking(mgr, true);
    CreateParasiteQueenProjectile(mgr);
    CreateMissileTarget(mgr);
    EnableTractorBeams(mgr, false);
    CreateTractorBeamVisorObject(mgr);
    GameLogicMP1(mgr).GetPlayer()->SetFrozenTimeoutBias(2.f);
    break;
  case kSM_InitializedInArea:
    RemoveMaterial(kMT_AIBlock, mgr);
    AttachToRelayInRoom(mgr, GameLogicMP1(mgr).GetCurrentAreaId());
    if (x1ee4_ == GameLogicMP1(mgr).GetCurrentAreaId()) {
      ForwardScriptMsgs(kSS_MaxReached, mgr);
    }
    if (x18d8_.get() != nullptr) {
      x18d8_->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
    x1cac_ = Area()->Random();
    if (CChar* const character = AnimationData()->GetChar()) {
      character->ConnectScriptSignal(&OnScriptEvent, this);
    }
    break;
  case kSM_Deleted:
    mCollisionManager->Destroy(mgr);
    RemoveParasiteQueenProjectile(mgr);
    DeleteMissileTarget(mgr);
    DeleteTractorBeamVisorObject(mgr);
    if (GameLogicMP1(mgr).GetPlayer() != nullptr) {
      GameLogicMP1(mgr).GetPlayer()->SetFrozenTimeoutBias(0.f);
    }
    break;
  case kSM_Start:
    x1efc_0_ = true;
    break;
  case kSM_Touched:
    DoContactDamage(other, mgr);
    handled = true;
    break;
  case kSM_Damage:
    DoFaceHitCheck(other, mgr);
    handled = true;
    break;
  case kSM_InvulnDamage:
    handled = true;
    break;
  case kSM_SuspendedMove:
    if (mCollisionManager.get() != nullptr) {
      mCollisionManager->ProcessAIUpdateDisabled(mgr);
    }
    break;
  case kSM_Unknown49:
    DoBodyHitCheck(other, mgr);
    handled = true;
    break;
  }
  if (!handled) {
    CPatternedMP1::AcceptScriptMsg(msg, other, mgr);
  }
}

void CMetroidPrimeMP1::DoFaceHitCheck(TUniqueId uid, CStateManager& mgr) {
  if (uid == mHeadColActor) {
    const CCollisionActorMP1* const actor =
        TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(uid));
    if (actor && IsAlive()) {
      const TUniqueId touched = actor->GetLastTouchedObject();
      const CWeaponMP1* const weapon =
          TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(touched));
      if (weapon &&
          actor->GetDamageVulnerability()->WeaponHurts(
              weapon->GetCurrentDamageInfo().GetWeaponMode(), CDamageVulnerabilityMP1::kRD_No)) {
        mDamageCooldownTimer = skDamageHitTime;
        if (uid == mHeadColActor) {
          const CWeaponModeMP1& mode = weapon->GetCurrentDamageInfo().GetWeaponMode();
          if (mode.GetType() == kWT_Ice) {
            if (CCollisionActorMP1* const hitActor =
                    TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
              if (CHealthInfoMP1* health = hitActor->HealthInfo(mgr)) {
                health->SetHP(health->GetHP() + (xbd0_ - health->GetHP()) * -0.5f);
              }
            }
          }
          if (mode.GetType() == kWT_Wave && (mode.IsCharged() || mode.IsComboed())) {
            x18e8_ = skShockDuration;
            EnableElectrocution(mgr, true);
          }
          if (mode.GetType() == kWT_Plasma && (mode.IsCharged() || mode.IsComboed())) {
            x18ec_ = skFlameDuration;
            EnableFire(mgr, true);
            x18f5_ = true;
          }
          if (mode.GetType() == kWT_Ice && mode.IsComboed()) {
            const CUnitVector3f direction(actor->GetTranslation() - weapon->GetTranslation());
            Freeze(mgr, CVector3f(0.f, 0.f, 0.f), direction, skFreezeDuration);
          }
        }
      }
    }
  }
}

// The sound of a shot that does nothing.
void CMetroidPrimeMP1::DoBodyHitCheck(TUniqueId uid, CStateManager& mgr) {
  const CCollisionActorMP1* const actor =
      TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(uid));
  if (actor && IsAlive()) {
    const TUniqueId touched = actor->GetLastTouchedObject();
    if (const CWeaponMP1* const weapon =
            TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(touched))) {
      const CDamageVulnerabilityMP1* const vulnerability = actor->GetDamageVulnerability();
      const CWeaponModeMP1& mode = weapon->GetCurrentDamageInfo().GetWeaponMode();
      if ((vulnerability->GetDeflectionType(mode) == kDT_Ricochet ||
           vulnerability->GetDeflectionType(mode) == kDT_RetargetPlayer ||
           vulnerability->GetDeflectionType(mode) == kDT_RetargetPlayerCombo) &&
          mDeflectSoundTime <= 0.f) {
        const TAreaId area = GetAreaId();
        NMP1AudioUtils::C3DEmitterParmData emitter(1000.f, 0.1f, 1, 127, 60);
        emitter.mTransform = GetAudioEmitterTransform();
        emitter.mVelocity = CVector3f(0.f, 0.f, 0.f);
        emitter.mSfxId = NMP1AudioSounds::SFXmtb_b_rico_00_oneshot;
        NMP1AudioUtils::CSfxManager::AddEmitter(emitter, true, false, 0x7f, ushort(area.Value()));
        mDeflectSoundTime = 0.1f;
      }
    }
  }
}

void CMetroidPrimeMP1::UpdateUnderbodyDamage(CStateManager& mgr) {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const float scale = GetModelData()->GetScale().GetX() * 1.7320508f * 0.57735026f;
  const CAABox bounds(GetTranslation() + scale * CVector3f(-6.f, 2.f, -6.f),
                      GetTranslation() + scale * CVector3f(6.f, 5.5f, 6.f));
  mUnderbodyMin = bounds.GetMinPoint();
  mUnderbodyMax = bounds.GetMaxPoint();
  if (player->GetTouchBounds()->DoBoundsOverlap(bounds) && mCurDamageRemTime <= 0.f) {
    GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                  GetContactDamage(),
                                  NStateManagerLogicDefaults::default_damage_filter(),
                                  NStateManagerLogicDefaults::default_knockback_dir(),
                                  rstl::optional_object< CVector3f >(), true);
    mCurDamageRemTime = mDamageWaitTime;
  }
}

void CMetroidPrimeMP1::UpdateDataFromRelay(CStateManager& mgr) {
  mAttackWeights.clear();
  if (const CMetroidPrimeRelayMP1* const relay =
          TCastToConstPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).GetObjectById(mRelayId))) {
    mAttackWeights = relay->GetRoomParms();
    mFaceHealth = relay->GetHealthInfo1();
    x19ec_ = relay->GetHealthInfo2();
    xc50_ = relay->GetFloat1();
    xc54_ = relay->GetFloat2();
    x1a58_ = relay->GetFloat3();
    xc44_ = GetAnimationData()->GetAnimIdByName(CStringHashedCase(relay->GetName()));
    x84c_ = relay->GetB1();
    x83c_ = relay->GetW2();
    xbdc_ = relay->GetW3();
    x844_ = relay->GetW4();
    x848_ = 0;
    ResetAttackDistribution(mgr);
  }
}

void CMetroidPrimeMP1::AttachToRelayInRoom(CStateManager& mgr, const TAreaId& areaId) {
  TUniqueId relayId = kInvalidUniqueId;
  if (mRelayId != kInvalidUniqueId) {
    if (CMetroidPrimeRelayMP1* const relay =
            TCastToPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).ObjectById(mRelayId))) {
      relay->SetMetroidPrimeExoId(kInvalidUniqueId);
    }
  }
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(areaId);
  if (area.get() != nullptr) {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
    const TEntityMP1List::TObjects& objects =
        static_cast< const TEntityMP1List* >(logic->GetGameObjectSmallList(kGOL_All))->GetObjects();
    for (IMP1EntityBaseGOC* object = objects.first(); object != nullptr;
         object = TEntityMP1List::TObjects::next(*object)) {
      const CMetroidPrimeRelayMP1* const relay =
          TCastToConstPtr< CMetroidPrimeRelayMP1 >(*object->EntityMP1());
      if (relay && relay->GetActive() && relay->GetAreaId() == areaId) {
        relayId = relay->GetUniqueId();
      }
    }
  }
  mRelayId = kInvalidUniqueId;
  x1ee4_ = kInvalidAreaUniqueId;
  if (relayId != kInvalidUniqueId) {
    mRelayId = relayId;
    x1ee4_ = areaId;
    GameLogicMP1(mgr).SetEntityAreaId(*this, areaId);
    if (CMetroidPrimeRelayMP1* const relay =
            TCastToPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).ObjectById(mRelayId))) {
      relay->SetMetroidPrimeExoId(GetUniqueId());
    }
  }
  UpdateDataFromRelay(mgr);
  FindAttachedEnergyBalls(mgr);
}

bool CMetroidPrimeMP1::RoomHasRelay(const CStateManager& mgr, const TAreaId& areaId) const {
  TUniqueId relayId = kInvalidUniqueId;
  for (TMP1ObjectIterator< TEntityMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(EGameObjectListMP1(0)));
       const IMP1EntityBaseGOC* object = it.Next();) {
    const CMetroidPrimeRelayMP1* const relay =
        TCastToConstPtr< CMetroidPrimeRelayMP1 >(*object->GetEntityMP1());
    if (relay && relay->GetActive() && relay->GetAreaId() == areaId) {
      relayId = relay->GetUniqueId();
    }
  }
  return relayId != kInvalidUniqueId;
}

void CMetroidPrimeMP1::UpdateRoomTransition(CStateManager& mgr) {
  if (!xc40_0_) {
    return;
  }
  const TAreaId areaId = GameLogicMP1(mgr).GetCurrentAreaId();
  if (x1ee4_ != areaId) {
    if (!RoomHasRelay(mgr, areaId)) {
      x1efc_1_ = true;
      return;
    }
    AttachToRelayInRoom(mgr, areaId);
  } else {
    if (!x1efc_1_) {
      return;
    }
    x1efc_1_ = false;
  }
  ForwardScriptMsgs(kSS_MaxReached, mgr);
}

void CMetroidPrimeMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  if (!GetActive()) {
    return;
  }
  UpdateRoomTransition(mgr);
  UpdateEyeTracking(mgr, dt);
  UpdateCollision(mgr, dt);
  UpdateFaceHealth(mgr);
  UpdateTargetColor(mgr, dt);
  UpdateAdditiveHeadAnimation(dt);
  UpdateParasiteQueenProjectile(mgr, dt);
  UpdateTractorBeams(dt, mgr);
  UpdateEnergyBall(mgr, dt);
  UpdateMissileTarget(mgr, dt);
  UpdateUnderbodyDamage(mgr);
  if (GetBodyCtrl()->GetPercentageFrozen() == 0.f) {
    x1a54_ -= dt;
    x1a5c_ -= GetAnimationData()->GetPlaybackRate() * dt;
    xc4c_ -= dt;
  }
  if (mDeflectSoundTime > 0.f) {
    mDeflectSoundTime -= dt;
  }
  UpdateFire(mgr, dt);
  UpdateElectricity(mgr, dt);
}

void CMetroidPrimeMP1::ChangeFaceVulnerability(CStateManager& mgr) {
  int vulnerability = x838_;
  if (x84c_) {
    vulnerability = mVulnerabilities[vulnerability].x78_[Area()->Random().Next() & 1];
  } else {
    int attempts = 0;
    uint flag;
    do {
      if (attempts < 9) {
        vulnerability = mVulnerabilities[vulnerability].x78_[Area()->Random().Next() & 1];
      } else if (attempts < 19) {
        vulnerability = mVulnerabilities[vulnerability].x78_[1];
      } else {
        flag = 1u << vulnerability;
        break;
      }
      ++attempts;
      flag = 1u << vulnerability;
    } while ((x844_ != 0 && (flag & x844_) == 0) || (x848_ & flag) != 0);
    x848_ |= flag;
  }
  SetFaceVulnerability(mgr, static_cast< EVulnerabilities >(vulnerability), xc20_1_);
  ResetAttackDistribution(mgr);
}

void CMetroidPrimeMP1::RS14_CreatePQBeamAudioEmitter() {
  if (!mBeamSoundHandle.IsValid() && mBeamSound.valid()) {
    NAudioManager::SSoundParameters parms;
    parms.mRoutingMode = NAudioManager::ERoutingMode(4);
    parms.mAreaAssetId = GetArea()->GetAssetId();
    parms.mTransform = GetLctrTransform(rstl::string_l(skJawLocator));
    mBeamSoundHandle = (*mBeamSound)->Play(parms);
  }
}

void CMetroidPrimeMP1::RS14_DestroyPQBeamAudioEmitter() {
  if (mBeamSoundHandle.IsValid()) {
    mBeamSoundHandle.Stop();
    mBeamSoundHandle.SetNull();
  }
}

void CMetroidPrimeMP1::CreateParasiteQueenProjectile(CStateManager& mgr) {
  x13d0_->SetParticleEmission(false, CParticleGen::kR_Yes);
  x13d0_->SetExternalScale(GetModelData()->GetScale());
  for (int i = 0; i < mBeamInfos.size(); ++i) {
    CProjectileInfoMP1& info = mPlasmaInfos[i];
    const CDamageInfoMP1 damage(info.GetDamage().GetWeaponMode(), info.GetDamage().GetDamage(),
                                info.GetDamage().GetRadius(), info.GetDamage().GetKnockBackPower(),
                                CObjectId::Invalid(), 1.f, skPlasmaDamage, true);
    const EWeaponType type = info.GetDamage().GetWeaponMode().GetType();
    const TUniqueId id = CPlasmaProjectileMP1GOC::CreatePlasmaProjectileGameObject(
        mgr, info.Token(), rstl::string_l(""), type, mBeamInfos[i], CTransform4f::skIdentity,
        kMT_Character, damage, GetUniqueId(), GetOwnerGOC()->EntityGOC()->GetAreaId(), mBeamAssets[i],
        x12a8_[i], CGuid::skInvalidGuidBase, true,
        type == kWT_Ice ? CWeaponMP1::kPA_None : CWeaponMP1::kPA_PlayerUnFreeze,
        NPlasmaProjectileMP1::kRMB_No);
    mPlasmaProjectileIds[i] = id;
    if (CPlasmaProjectileMP1* const projectile =
            TCastToPtr< CPlasmaProjectileMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      projectile->SetPlayerSustainedDamage(x12ec_[i].first, x12ec_[i].second);
    }
  }
}

void CMetroidPrimeMP1::RemoveParasiteQueenProjectile(CStateManager& mgr) {
  for (int i = 0; i < mBeamInfos.size(); ++i) {
    if (mPlasmaProjectileIds[i] != kInvalidUniqueId) {
      GameLogicMP1(mgr).DeleteObjectRequest(mPlasmaProjectileIds[i]);
      mPlasmaProjectileIds[i] = kInvalidUniqueId;
    }
  }
}

void CMetroidPrimeMP1::EnableTractorBeams(CStateManager& mgr, bool enable) {
  for (int i = 0; i < 2; ++i) {
    if (enable) {
      if (!x19f8_0_) {
        x1970_[i]->SetParticleEmission(true, CParticleGen::kR_Yes);
      }
      if (!x19f8_0_) {
        x19c8_[i] = skTractorBeamAttachTime;
        x1970_[i]->HACK_PreGenerate(x1970_[i]->GetNodeCount());
      }
    } else {
      if (x19f8_0_) {
        x1970_[i]->SetParticleEmission(false, CParticleGen::kR_Yes);
        x1970_[i]->HACK_EnableAgingForPreGeneratedNodes();
      }
      x19b8_->SetParticleEmission(false, CParticleGen::kR_Yes);
      EnableTractorBeamVisorEffect(mgr, false);
    }
  }
  x19f8_0_ = enable;
}

void CMetroidPrimeMP1::LaunchEnergyBall(CStateManager& mgr) {
  int type = -1;
  switch (x838_) {
  case 0:
    type = 1;
    break;
  case 1:
    type = 2;
    break;
  case 2:
    type = 3;
    break;
  case 3:
    type = 0;
    break;
  }
  static uint locator = 0;
  for (auto it = x19fc_.begin(); it != x19fc_.end(); ++it) {
    const CEnergyBallMP1* const original = TCastToConstPtr< CEnergyBallMP1 >(
        GameLogicMP1(mgr).GetObjectById(GameLogicMP1(mgr).GetIdForScript(*it)));
    if (original && original->GetBallType() == type) {
      const TUniqueId id = NScriptObjectHelper::LoadScriptObject< IMP1EntityBaseGOC >(
          mgr, *original->GetOwnerGOC(),
          original->GetOwnerGOC()->EntityGOC()->GetInstanceData().mEditorId,
          GetOwnerGOC()->GetUniqueId(), x1ee0_++, CVector3f(0.f, 0.f, 0.f), 1.f, 1.f, true);
      if (CEnergyBallMP1* const ball =
              TCastToPtr< CEnergyBallMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
        ball->SetTransform(GetLctrTransform(rstl::string_l(skDrillerLocators[locator++ & 1])));
        ball->AcceptScriptMsg(kSM_Activate, GetUniqueId(), mgr);
        mEnergyBallIds.push_back(id);
        x1a4c_ = skPlasmaBallBuildupTime;
        return;
      }
    }
  }
}

void CMetroidPrimeMP1::UpdateFire(CStateManager& mgr, float dt) {
  if (x18f5_) {
    x18ec_ -= dt;
    if (x18ec_ <= 0.f) {
      EnableFire(mgr, false);
    }
    if (x18f0_.IsValid()) {
      x18f0_.SetTransform(GetAudioEmitterTransform());
    }
  }
}

// x1eec_ is the sound that x18f0_ plays: {fd20001a-1000-0000-f000-000000001305} is the shock's,
// 1306 the fire's.
void CMetroidPrimeMP1::EnableFire(CStateManager& mgr, bool enable) {
  if (enable && x18f4_) {
    EnableElectrocution(mgr, false);
  }
  AnimationData()->SetEffectState(rstl::string_l("Flame_HeadLockOn"), enable, mgr);
  x18f5_ = enable;
  PlayStatusSound(enable, skFireSound);
}

void CMetroidPrimeMP1::EnableElectrocution(CStateManager& mgr, bool enable) {
  if (enable && x18f5_) {
    EnableFire(mgr, false);
  }
  x18f4_ = enable;
  PlayStatusSound(enable, skShockSound);
  if (enable) {
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCAdditiveReactionCmdMP1(pas::kART_Electrocution, 1.f, true));
  } else {
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_StopReaction));
  }
}

void CMetroidPrimeMP1::CreateMissileTarget(CStateManager& mgr) {
  mMissileTarget = CMissileTargetMP1GOC::CreateMissileTargetGameObject(
      mgr, GetOwnerGOC()->EntityGOC()->GetAreaId());
}

void CMetroidPrimeMP1::CreateTractorBeamVisorObject(CStateManager& mgr) {
  mBillboardId = CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
      mgr, rstl::optional_object< TToken< CGenDescription > >(x19a8_),
      rstl::optional_object< TToken< CElectricDescription > >(),
      rstl::optional_object< TToken< CParticleElectric2Description > >(),
      skBillboardColor, CHUDBillboardEffectMP1::kST_Unknown1);
  if (CHUDBillboardEffectMP1* const effect =
          TCastToPtr< CHUDBillboardEffectMP1 >(GameLogicMP1(mgr).ObjectById(mBillboardId))) {
    effect->SetRunIndefinitely(true);
    effect->GetParticleGen()->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
}

// What the animations tell goes on to the relay's listener.
void CMetroidPrimeMP1::OnScriptEvent(void* self, const CAnimScriptNotify& notify) {
  CMetroidPrimeMP1& prime = *static_cast< CMetroidPrimeMP1* >(self);
  if (!prime.GetActive()) {
    return;
  }
  CStateManager& mgr = *notify.GetStateManager();
  if (CMetroidPrimeRelayMP1* const relay =
          TCastToPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).ObjectById(prime.mRelayId))) {
    const TUniqueId id = relay->GetOwnerGOC()->EntityGOC()->GetFirstComponentByComponentType(
        EGOComponentType(0xc3ccc605)); // CAnimationEventListenerGOC
    if (id != kInvalidUniqueId) {
      if (CAnimationEventListenerGOC* const listener =
              static_cast< CAnimationEventListenerGOC* >(mgr.ObjectManager().ComponentById(id))) {
        listener->OnScriptEventExternal(notify);
      }
    }
  }
}

CVector3f CMetroidPrimeMP1::GetPlayerPosJumpCapped(CStateManager& mgr) {
  const CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
  const CVector3f position = player->GetTranslation();
  const CVector3f direction = CVector3f::skDownVector;
  TEntityList nearList;
  TUniqueId id = kInvalidUniqueId;
  CVector3f target = 0.5f * (player->GetAimPosition(mgr, 0.f) + player->GetTranslation());
  GameLogicMP1(mgr).BuildNearList(nearList, position, direction, 150.f, skFloorFilter, this);
  const CRayCastResultMP1 result = GameLogicMP1(mgr).RayWorldIntersection(
      id, position, direction, 150.f, skFloorCollisionFilter, nearList);
  if (result.IsValid()) {
    target = result.GetPoint() + CVector3f(-0.f, target.GetY() - position.GetY(), 0.f);
  }
  return target;
}

void CMetroidPrimeMP1::EnableParasiteQueenProjectile(CStateManager& mgr, bool enable) {
  if (enable) {
    mCurPlasmaProjectile = x838_;
    CPlasmaProjectileMP1* const projectile = static_cast< CPlasmaProjectileMP1* >(
        GameLogicMP1(mgr).ObjectById(mPlasmaProjectileIds[mCurPlasmaProjectile]));
    if (projectile && !projectile->GetActive()) {
      if (projectile->GetCurrentDamageInfo().GetWeaponMode().GetType() == kWT_Power) {
        projectile->SetDamageDuration(1.4f);
      }
      const CTransform4f jawXf = GetLctrTransform(rstl::string_l(skJawLocator));
      const CVector3f target = GetPlayerPosJumpCapped(mgr);
      x13e8_ = target;
      x13f4_ = target;
      x13e4_ = 0.f;
      projectile->Fire(CTransform4f::LookAt(jawXf.GetTranslation(), x13e8_, CVector3f::skUpVector,
                                            1.9073486e-06f),
                       mgr, false);
      RS14_CreatePQBeamAudioEmitter();
      ForwardScriptMsgs_VunlerabilityCriteria(skBeamStarted, mgr);
      x1400_ = true;
    }
  } else {
    for (int i = 0; i < mBeamInfos.size(); ++i) {
      if (mPlasmaProjectileIds[i] != kInvalidUniqueId) {
        CPlasmaProjectileMP1* const projectile = static_cast< CPlasmaProjectileMP1* >(
            GameLogicMP1(mgr).ObjectById(mPlasmaProjectileIds[i]));
        if (projectile && projectile->IsFiring()) {
          projectile->ResetBeam(mgr, false);
        }
      }
    }
    RS14_DestroyPQBeamAudioEmitter();
    if (x1400_) {
      ForwardScriptMsgs_VunlerabilityCriteria(skBeamStopped, mgr);
    }
    x1400_ = false;
  }
}

void CMetroidPrimeMP1::UpdateParasiteQueenProjectile(CStateManager& mgr, float dt) {
  const CTransform4f jawXf = GetLctrTransform(rstl::string_l(skJawLocator));
  x13d0_->SetExternalTranslation(jawXf.GetTranslation());
  x13d0_->SetExternalRotation(CQuaternion::FromMatrix(jawXf.GetRotation()));
  x13d0_->Update(dt, NParticle::TUpdateFlags(1));
  if (mCurPlasmaProjectile < 0 || mCurPlasmaProjectile > 3) {
    return;
  }
  CPlasmaProjectileMP1* const projectile = static_cast< CPlasmaProjectileMP1* >(
      GameLogicMP1(mgr).ObjectById(mPlasmaProjectileIds[mCurPlasmaProjectile]));
  if (projectile && projectile->GetActive()) {
    if (GetBodyCtrl()->GetPercentageFrozen() > 0.f) {
      EnableParasiteQueenProjectile(mgr, false);
    }
    CTransform4f xf = CTransform4f::skIdentity;
    x13e4_ = CMath::Clamp(0.f, x13e4_ + dt, 1.4f);
    const float t = x13e4_ / 1.4f;
    const CVector3f target = CVector3f::Lerp(x13e8_, x13f4_, t);
    const CVector3f forward = GetTransform().GetColumn(2);
    const CVector3f direction = (target - jawXf.GetTranslation()).AsNormalized();
    if (CVector3f::Dot(forward, direction) > 0.7071067f) {
      xf = CTransform4f::LookAt(jawXf.GetTranslation(), target, CVector3f::skUpVector,
                                1.9073486e-06f);
    } else {
      xf = CQuaternion::Multiply(CQuaternion::LookAt(static_cast< const CUnitVector3f& >(forward),
                                                     static_cast< const CUnitVector3f& >(direction),
                                                     CRelAngle::FromDegrees(45.f)),
                                 CQuaternion::FromMatrix(GetTransform()))
               .BuildTransform4f(jawXf.GetTranslation());
    }
    projectile->UpdateFx(xf, dt, mgr);
    if (mBeamSoundHandle.IsValid()) {
      const CTransform4f soundXf = CTransform4f::Translate(
          projectile->RS14_GetPercentagePositionFromOrigin(mBeamSoundVolume));
      const CVector3f delta =
          soundXf.GetTranslation() - mBeamSoundHandle.GetTransform().GetTranslation();
      mBeamSoundHandle.SetTransformAndFrameDelta(soundXf, delta, dt);
    }
  }
}

// Like CEntityMP1::SendScriptMsgs() of the relay, but only for the connections that name the color
// of the face.
void CMetroidPrimeMP1::ForwardScriptMsgs_VunlerabilityCriteria(NScriptMsg::EScriptEvent event,
                                                               CStateManager& mgr) const {
  CMetroidPrimeRelayMP1* const relay =
      TCastToPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).ObjectById(mRelayId));
  if (relay == nullptr) {
    return;
  }
  const TUniqueId id = relay->GetOwnerGOC()->EntityGOC()->GetFirstComponentByComponentType(
      EGOComponentType(0x622f6b23)); // CMetroidPrimeRelayMP1GOC
  if (id == kInvalidUniqueId) {
    return;
  }
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  if (component == nullptr) {
    return;
  }
  const NScriptMsg::SOriginator originator(component->GetUniqueId(), GetTransform());
  const SConnectionRange connections =
      component->GetConnectionRange(event, ETypedefInterfaceType(0xc015dbdd));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (int(static_cast< const SLdrMetroidPrimeVulnerabilityCriteria& >(*it->mCriteria).x8_) ==
        x838_) {
      component->QueueScriptMessagesForConnection(
          mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CMetroidPrimeMP1::UpdateElectricity(CStateManager& mgr, float dt) {
  if (x18d8_.get()) {
    x18d8_->SetGlobalOrientation(GetTransform().GetRotation());
    x18d8_->SetGlobalTranslation(GetTranslation());
    x18d8_->SetGlobalScale(GetModelData()->GetScale());
    if (x18f4_) {
      if (x18f0_.IsValid()) {
        x18f0_.SetTransform(GetAudioEmitterTransform());
      }
      const CAnimDataMP1& animData = *GetAnimationData();
      x18d8_->SetParticleEmission(true, CParticleGen::kR_Yes);
      for (int i = 0; i < 4; ++i) {
        const CSegId from = animData.GetLocatorSegId(
            rstl::string_l(skElectricLocators[Area()->Random().RangeI(0, 19)]));
        x18d8_->SetStartLocation(animData.GetLocatorTransform(from).GetTranslation());
        const CSegId to = animData.GetLocatorSegId(
            rstl::string_l(skElectricLocators[Area()->Random().RangeI(0, 19)]));
        x18d8_->SetEndLocation(animData.GetLocatorTransform(to).GetTranslation());
        x18d8_->ForceParticleCreation(1, true);
      }
      x18d8_->SetParticleEmission(false, CParticleGen::kR_Yes);
      x18e8_ -= dt;
      if (x18e8_ <= 0.f) {
        EnableElectrocution(mgr, false);
      }
    }
    x18d8_->Update(dt, NParticle::TUpdateFlags(1));
  }
}

void CMetroidPrimeMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CPatternedMP1::PreRender(mgr, frustum);
  SetModelFlags(GetModelFlags().WithStencilWrite(1, 1));
  if (mShadow.get() != nullptr) {
    mShadow->CalculateProjectionInfo(mgr, *GetOwnerGOC(), *GetModelData(), GetTransform(), kSPM_One,
                                     1.f, mShadowOpacity);
  }
}

void CMetroidPrimeMP1::AddToRenderer(const CFrustumPlanes& frustum,
                                     const CStateManager& mgr) const {
  CPatternedMP1::AddToRenderer(frustum, mgr);
  if (!frustum.HasPlanes() || IsInFrustum(frustum, x13d0_->GetRenderBounds())) {
    GameLogicMP1(mgr).AddParticleGen(*x13d0_, 0.f);
  }
  const CAABoxOptional electricBounds = x18d8_->GetBounds();
  if (!frustum.HasPlanes() || IsInFrustum(frustum, electricBounds)) {
    GameLogicMP1(mgr).AddParticleGen(*x18d8_, 0.f);
  }
  if (!frustum.HasPlanes() || IsInFrustum(frustum, x19b8_->GetRenderBounds())) {
    GameLogicMP1(mgr).AddParticleGen(*x19b8_, 0.f);
  }
  for (int i = 0; i < 2; ++i) {
    if (i < x1948_.size() &&
        (!frustum.HasPlanes() || IsInFrustum(frustum, x1948_[i]->GetRenderBounds()))) {
      GameLogicMP1(mgr).AddParticleGen(*x1948_[i], 0.f);
    }
    if (x19f8_0_) {
      GameLogicMP1(mgr).AddParticleGen(*x1970_[i], 0.f);
    }
  }
}

void CMetroidPrimeMP1::Render(const CStateManager& mgr) const {
  const CPlayerStateMP1::EPlayerVisorMP1 visor =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr);
  if (visor == CPlayerStateMP1::kPV_Combat || visor == CPlayerStateMP1::kPV_Scan) {
    const float exposure =
        mgr.SceneManager()->GetPostFXManager()->GetInverseExposure(EExposureUsage(0));
    const CColor4f color = CColor4f::ScaleRGB(mBeamColor, exposure * gpTweakGui->GetX4e8());
    const CVector4f value(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
    if (CSkinnedModelSceneNodeProxyMP1* const model =
            GetModelData()->PickAnimatedModelProxy(CModelDataMP1::GetRenderingModel(mgr))) {
      const CMetroidPrimeRelayMP1* const relay =
          TCastToConstPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).GetObjectById(mRelayId));
      if (relay && relay->GetParms().mVariable.valid()) {
        model->AddMaterialVariableData(
            NMaterialInstance::CVariableData(*relay->GetParms().mVariable, value));
      }
    }
  }
  if (mShadow.get() != nullptr) {
    mShadow->AddToRenderer(mgr);
  }
  CPatternedMP1::Render(mgr);
}

void CMetroidPrimeMP1::FindAttachedEnergyBalls(CStateManager& mgr) {
  const CMetroidPrimeRelayMP1* const relay =
      TCastToConstPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).GetObjectById(mRelayId));
  x19fc_.clear();
  if (relay) {
    const SConnectionList& connections = relay->GetConnectionList();
    for (auto it = connections.begin(); it != connections.end(); ++it) {
      if (relay->IsMP1State(*it, kSS_Patrol, true)) {
        const TUniqueId id = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
        CEntityMP1* const entity = GameLogicMP1(mgr).ObjectById(id);
        if (entity) {
          if (entity->GetActive()) {
            entity->AcceptScriptMsg(kSM_Deactivate, GetUniqueId(), mgr);
          }
          x19fc_.push_back(CObjectId(it->mTarget.mEditorId));
          if (x19fc_.capacity() - x19fc_.size() <= 0) {
            break;
          }
        }
      }
    }
  }
}

TUniqueId CMetroidPrimeMP1::GetConnectedRelayObject(CStateManager& mgr, EScriptObjectState state,
                                                    EScriptObjectMessage msg) {
  if (const CMetroidPrimeRelayMP1* const relay =
          TCastToConstPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).GetObjectById(mRelayId))) {
    rstl::reserved_vector< TUniqueId, 8 > ids;
    const SConnectionList& connections = relay->GetConnectionList();
    for (auto it = connections.begin(); it != connections.end(); ++it) {
      if (relay->IsMP1Connection(mgr, *it, state, msg, true)) {
        const TUniqueId id = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
        const CEntityMP1* entity = GameLogicMP1(mgr).GetObjectById(id);
        if (entity && entity->GetActive()) {
          ids.push_back(id);
          if (ids.capacity() - ids.size() <= 0) {
            break;
          }
        }
      }
    }
    if (!ids.empty()) {
      return ids[Area()->Random().Next() % ids.size()];
    }
  }
  return kInvalidUniqueId;
}

void CMetroidPrimeMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    xc58_ = 9;
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update: {
    TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryStep, 3);
    x1a50_ = 1;
    BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    const CVector3f target = GetRoomCenter(mgr);
    const CVector3f direction = (target - GetTranslation()).AsNormalized();
    const CVector3f playerDelta =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    // New in Remastered: a player below it isn't pushed.
    if (playerDelta.GetY() > -0.25f && CVector3f::Dot(direction, playerDelta) < 15.f) {
      PushPlayer(mgr, target - GameLogicMP1(mgr).GetPlayer()->GetTranslation(), arg);
    }
    break;
  }
  case kStateMsg_Deactivate:
    xc58_ = 0;
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMetroidPrimeMP1::Run(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    xc58_ = 10;
    x1a5c_ = 1.9666666f;
    const TUniqueId id = FindBestAttackWaypoint(mgr, true);
    if (const CScriptWaypointMP1* const waypoint =
            TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
      BodyCtrl()->SetLocomotionType(SeverityForLocomotionType(static_cast< EAttackType >(1)));
      mDestObj = id;
      SetDestPos(waypoint->GetTranslation());
      mReflectedDestPos = GetTranslation();
      mInPosition = false;
      // New in Remastered: turns to the waypoint at once.
      if (x1a50_ == 1) {
        const CVector3f target = waypoint->GetTranslation();
        const CVector3f position = GetTranslation();
        const CVector3f forward = CVector3f(target.GetX() - position.GetX(), 0.f,
                                            target.GetZ() - position.GetZ())
                                      .AsNormalizedOrZero();
        const CVector3f right = -CVector3f::Cross(forward, CVector3f(0.f, 1.f, 0.f));
        SetTransform(
            CTransform4f::FromColumns(right, CVector3f::skUpVector, forward, GetTranslation()));
      }
    }
    SetFaceVulnerable(mgr, false);
    break;
  }
  case kStateMsg_Update:
    ApproachDest(mgr);
    break;
  case kStateMsg_Deactivate:
    xc58_ = 0;
    x1a50_ = 1;
    BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    SetFaceVulnerable(mgr, true);
    ResetAttackTimeOut(mgr);
    break;
  }
}

void CMetroidPrimeMP1::Suck(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(SeverityForLocomotionType(static_cast< EAttackType >(10)));
    xc58_ = 11;
    x19f8_1_ = false;
    x1a5c_ = 0.8f;
    GameLogicMP1(mgr).GetPlayer()->AttachActorToPlayer(GetUniqueId(), false);
    RemoveFaceLockOn(mgr);
    SetFaceVulnerable(mgr, false);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    GameLogicMP1(mgr).GetPlayer()->DetachActorFromPlayer();
    SetFaceVulnerable(mgr, true);
    x1a50_ = 1;
    BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    xc58_ = 0;
    EnableTractorBeams(mgr, false);
    ResetAttackTimeOut(mgr);
    x1a60_ = 0.6f;
    if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
      GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                     CPlayerMP1::kOB_ActivateOrbitSource, mgr);
      mMakingBigStrike = true;
      mDamageDur = 0.35f;
      GameLogicMP1(mgr).DeliverScriptMsg(GameLogicMP1(mgr).GetPlayer()->GetUniqueId(),
                                         GetUniqueId(), kSM_Damage);
      const CVector3f playerDelta =
          GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      const CVector3f direction(playerDelta.GetX(), 0.f, playerDelta.GetZ());
      CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
      player.ApplyImpulseWR(mgr, 60.f * (player.GetMass(mgr) * direction.AsNormalized()),
                            CAxisAngle::ZeroRotation());
    }
    x19f8_3_ = true;
    break;
  }
}

void* CMetroidPrimeMP1::TypesMatch(int type) const {
  if (type == kTI_CMetroidPrimeMP1) {
    return const_cast< CMetroidPrimeMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

bool CMetroidPrimeMP1::CodeTrigger(CStateManager& mgr, float arg) { return x1efc_0_; }

bool CMetroidPrimeMP1::InPosition(CStateManager& mgr, float arg) { return x1a5c_ <= 0.f; }

bool CMetroidPrimeMP1::ShouldFlinch(CStateManager& mgr, float arg) { return xc20_3_; }

bool CMetroidPrimeMP1::ShouldRetreat(CStateManager& mgr, float arg) { return xc20_4_; }

bool CMetroidPrimeMP1::StartAttack(CStateManager& mgr, float arg) { return xc4c_ <= 0.f; }

bool CMetroidPrimeMP1::ShouldMove(CStateManager& mgr, float arg) { return mNextAttack == 1; }

bool CMetroidPrimeMP1::CoveringFire(CStateManager& mgr, float arg) { return mNextAttack == 13; }

bool CMetroidPrimeMP1::ShouldDoubleSnap(CStateManager& mgr, float arg) {
  return mInPosition || mDestObj == kInvalidUniqueId || !CanJump(mgr, 11.f);
}

bool CMetroidPrimeMP1::TooClose(CStateManager& mgr, float arg) {
  return CPatternedMP1::TooClose(mgr, arg);
}

bool CMetroidPrimeMP1::InMaxRange(CStateManager& mgr, float arg) {
  return CPatternedMP1::InMaxRange(mgr, arg) ||
         (!CanJump(mgr, skLungeJumpDistances[0]) && !CanJump(mgr, skLungeJumpDistances[1]) &&
          !CanJump(mgr, skLungeJumpDistances[2]));
}

bool CMetroidPrimeMP1::ShouldSpecialAttack(CStateManager& mgr, float arg) {
  return mNextAttack == 2 || mNextAttack == 3 || mNextAttack == 4 || mNextAttack == 5;
}

bool CMetroidPrimeMP1::ShouldFire(CStateManager& mgr, float arg) {
  return mNextAttack == 6 || mNextAttack == 7 || mNextAttack == 8;
}

bool CMetroidPrimeMP1::ShouldAttack(CStateManager& mgr, float arg) { return mNextAttack == 9; }

bool CMetroidPrimeMP1::CoverFind(CStateManager& mgr, float arg) { return mNextAttack == 12; }

bool CMetroidPrimeMP1::ShouldCrouch(CStateManager& mgr, float arg) { return mNextAttack == 10; }

bool CMetroidPrimeMP1::AttackOver(CStateManager& mgr, float arg) {
  return x19f8_1_;
}

bool CMetroidPrimeMP1::ShouldJumpBack(CStateManager& mgr, float arg) { return mNextAttack == 11; }

bool CMetroidPrimeMP1::AIStage(CStateManager& mgr, float arg) {
  return (arg < 0.25f && x1a50_ == 0) || (arg > 0.75f && x1a50_ == 2) ||
         (x1a50_ == 1 && arg >= 0.25f && arg <= 0.75f);
}

bool CMetroidPrimeMP1::AggressionCheck(CStateManager& mgr, float arg) {
  const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  const CVector3f jawPos = GetLctrTransform(rstl::string_l(skJawLocator)).GetTranslation();
  return (playerPos - jawPos).MagSquared() < 324.f;
}

bool CMetroidPrimeMP1::CoverCheck(CStateManager& mgr, float arg) { return CanJump(mgr, -8.f); }

bool CMetroidPrimeMP1::PlayerSpot(CStateManager& mgr, float arg) {
  return GameLogicMP1(mgr).GetPlayer()->GetFrozenState();
}

void CMetroidPrimeMP1::SetupEyeTracking() {
  for (uint i = 0; i < 6; ++i) {
    mEyeTracking.push_back(CBoneTrackingMP1(
        *GetAnimationData(), rstl::string_l(skEyeTrackingNames[i]), CMath::Deg2Rad(80.f),
        CMath::Deg2Rad(180.f), CBoneTrackingMP1::kBTF_NoParentOrigin));
  }
}

void CMetroidPrimeMP1::ResetFaceHealth(CStateManager& mgr) {
  if (CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadColActor))) {
    *actor->HealthInfo(mgr) = mFaceHealth;
  }
}

void CMetroidPrimeMP1::EnableEyeTracking(CStateManager& mgr, const bool active) {
  for (int i = 0; i < mEyeTracking.size(); ++i) {
    mEyeTracking[i].SetActive(active);
    mEyeTracking[i].SetTarget(GameLogicMP1(mgr).GetPlayer()->GetUniqueId());
  }
}

void CMetroidPrimeMP1::UpdateTargetColor(CStateManager& mgr, float dt) {
  if (xc20_0_) {
    if (xc10_ < 1.f) {
      xc10_ = rstl::min_val(1.f, xc10_ + dt / 0.3f);
      mBeamColor = CColor4f::Lerp(xbf0_, xc00_, xc10_);
    } else {
      mBeamColor = xc00_;
      xc20_0_ = false;
      AnimationData()->SetEffectState(rstl::string_l("ColorChange"), false, mgr);
    }
  }
}

void CMetroidPrimeMP1::PreThink(float dt, CStateManager& mgr) {
  CPatternedMP1::PreThink(dt, mgr);
  if (!GetActive()) {
    return;
  }
  if (const CCollisionActorMP1* const actor =
          TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(mHeadColActor))) {
    if (const CHealthInfoMP1* health = actor->GetHealthInfo(mgr)) {
      xbd0_ = health->GetHP();
    }
  }
}

void CMetroidPrimeMP1::ForwardScriptMsgs(EScriptObjectState state, CStateManager& mgr) const {
  if (CMetroidPrimeRelayMP1* const relay =
          TCastToPtr< CMetroidPrimeRelayMP1 >(GameLogicMP1(mgr).ObjectById(mRelayId))) {
    relay->SendScriptMsgs(state, mgr, kSM_None);
  }
}

void CMetroidPrimeMP1::PushPlayer(CStateManager& mgr, const CVector3f& direction, float dt) {
  const CVector3f horizontal(direction.GetX(), 0.f, direction.GetZ());
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (!GameLogicMP1(mgr).LineOfSightTest(
          player.GetTranslation(), player.GetTranslation() + 0.2f * CVector3f::skDownVector,
          CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Floor, kMT_Platform)), this)) {
    player.ApplyImpulseWR(mgr, (10.f * player.GetMass(mgr)) * CVector3f::skUpVector,
                          CAxisAngle::ZeroRotation());
    player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
  }
  if (!close_enough(horizontal, CVector3f::skZeroVector, 0.0001f)) {
    const CVector3f away = 120.f * horizontal.AsNormalized();
    player.ApplyImpulseWR(mgr, dt * (player.GetMass(mgr) * away), CAxisAngle::ZeroRotation());
    player.UseCollisionImpulses(mgr);
    player.SetAccelerationChangeTimer(2.f * dt);
  }
}

void CMetroidPrimeMP1::UpdateEnergyBall(CStateManager& mgr, float dt) {
  if (x1a4c_ <= 0.f) {
    mEnergyBallIds.clear();
  } else {
    x1a4c_ -= dt;
    int locator = 0;
    for (auto it = (mEnergyBallIds.begin()); it != mEnergyBallIds.end(); ++it) {
      CEnergyBallMP1* const ball = TCastToPtr< CEnergyBallMP1 >(GameLogicMP1(mgr).ObjectById(*it));
      if (ball) {
        ball->SetTransform(GetLctrTransform(rstl::string_l(skDrillerLocators[locator++])));
      }
    }
  }
}

void CMetroidPrimeMP1::UpdateMissileTarget(CStateManager& mgr, float dt) {
  CPhysicsActorMP1* const target =
      TCastToPtr< CPhysicsActorMP1 >(GameLogicMP1(mgr).ObjectById(mMissileTarget));
  if (target) {
    const CVector3f delta =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() - target->GetTranslation();
    if (!close_enough(delta, CVector3f::skZeroVector, 0.0001f)) {
      const CVector3f direction = delta.AsNormalized();
      const float speed = CVector3f::Dot(GetTransform().GetColumn(2), direction) > 0.f ? 7.5f : 5.f;
      target->SetVelocityWR(mgr, speed * direction);
    } else {
      target->SetVelocityWR(mgr, CVector3f::skZeroVector);
    }
  }
}

void CMetroidPrimeMP1::DoContactDamage(TUniqueId id, CStateManager& mgr) {
  const CCollisionActorMP1* const collision =
      TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(id));
  if (collision && IsAlive()) {
    const TUniqueId touched = collision->GetLastTouchedObject();
    const CDamageInfoMP1& damage = GetContactDamage();
    if (touched == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
      if (GameLogicMP1(mgr).GetPlayer()->GetFrozenState()) {
        GameLogicMP1(mgr).GetPlayer()->BreakFrozenState(mgr);
      }
      if (0.f >= mCurDamageRemTime) {
        GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), touched, GetUniqueId(), damage,
                                      NStateManagerLogicDefaults::default_damage_filter(),
                                      NStateManagerLogicDefaults::default_knockback_dir(),
                                      rstl::optional_object< CVector3f >(), true);
        mCurDamageRemTime = mDamageWaitTime;
      }
    } else {
      const CActorMP1* const actor =
          TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(touched));
      if (actor && actor->GetMaterialList().HasMaterial(kMT_Platform)) {
        const CWeaponModeMP1& mode = CWeaponModeMP1(kWT_AI, false, false, true);
        GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), touched, GetUniqueId(), damage,
                                      NStateManagerLogicDefaults::default_damage_filter(),
                                      NStateManagerLogicDefaults::default_knockback_dir(),
                                      rstl::optional_object< CVector3f >(), true);
      }
    }
  }
}

void CMetroidPrimeMP1::PickNextMajorAttack(CStateManager& mgr) {
  int flags = 0x13c1;
  const TUniqueId id = FindBestAttackWaypoint(mgr, true);
  if (id != kInvalidUniqueId) {
    const CScriptWaypointMP1* const waypoint =
        TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id));
    if (waypoint && (waypoint->GetTranslation() - GetTranslation()).MagSquared() > 16.f) {
      flags |= 2;
    }
  }
  if (!x19f8_3_) {
    flags |= 0x400;
  }
  const CVector3f playerDelta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  if (CVector3f::Dot(GetTransform().GetColumn(2), playerDelta) > 30.f) {
    flags |= 0x3c;
  }
  if (GetActiveEnergyBallCount(mgr) == 0) {
    flags |= 0x2000;
  }
  if (CanJump(mgr, skLungeJumpDistances[1])) {
    flags |= 0x800;
  }
  PickNextAttack(mgr, flags);
}

int CMetroidPrimeMP1::GetActiveEnergyBallCount(CStateManager& mgr) {
  int count = 0;
  for (TMP1ObjectIterator< TPhysicsActorMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_PhysicsActor));
       const IMP1EntityBaseGOC* object = it.Next();) {
    const CEnergyBallMP1* const ball =
        TCastToConstPtr< CEnergyBallMP1 >(object->GetEntityMP1());
    if (ball && ball->GetAreaId() == x1ee4_ && ball->GetActive()) {
      ++count;
    }
  }
  return count;
}

void CMetroidPrimeMP1::PickNextAttack(CStateManager& mgr, int attack) {
  float total = 0.f;
  const CMetroidPrimeAttackWeights& weights = mAttackWeights[x838_];
  for (int i = 0; i <= 13; ++i) {
    if ((attack & (1 << i)) != 0 && CanTransitionFromReady(static_cast< EAttackType >(i))) {
      total += GetDistributedAttackWeight(weights, i);
    }
  }
  if (total > 30000.f) {
    NormalizeAttackDistribution();
  }
  const float selected = x1cac_.RangeF(0.f, total);
  mNextAttack = -1;
  float accumulated = 0.f;
  for (int i = 0; i <= 13; ++i) {
    if ((attack & (1 << i)) != 0 && CanTransitionFromReady(static_cast< EAttackType >(i))) {
      const float weight = GetDistributedAttackWeight(weights, i);
      if (selected > accumulated && selected < accumulated + weight) {
        mNextAttack = i;
        mAttackDistribution[i] += 3.f;
        break;
      }
      accumulated += weight;
    }
  }
}

float CMetroidPrimeMP1::GetDistributedAttackWeight(const CMetroidPrimeAttackWeights& weights,
                                                   int attack) const {
  float weight = 0.f;
  if (close_enough(mAttackDistribution[attack], 0.f)) {
    return weight;
  } else {
    const float base = weights.GetAttackWeight(static_cast< EAttackType >(attack));
    weight = base * base / mAttackDistribution[attack];
  }
  return weight;
}

void CMetroidPrimeMP1::NormalizeAttackDistribution() {
  float total = 0.f;
  for (int i = 0; i < mAttackDistribution.size(); ++i) {
    total += mAttackDistribution[i];
  }
  if (close_enough(total, 0.f)) {
    return;
  }
  for (int i = 0; i < mAttackDistribution.size(); ++i) {
    mAttackDistribution[i] /= total;
  }
}

void CMetroidPrimeMP1::ResetAttackDistribution(CStateManager& mgr) {
  if (x838_ != -1) {
    mAttackDistribution.clear();
    const CMetroidPrimeAttackWeights& weights = mAttackWeights[x838_];
    for (int i = 0; i <= 13; ++i) {
      mAttackDistribution.push_back(weights.GetAttackWeight(static_cast< EAttackType >(i)));
    }
    if (x1a50_ != -1) {
      for (int i = 0; i < 40; ++i) {
        PickNextAttack(mgr, -1);
      }
    }
  }
}

int CMetroidPrimeMP1::SeverityForAttackType(EAttackType attack) const {
  return skAttackSeverity[attack][x1a50_];
}

pas::ELocomotionType CMetroidPrimeMP1::SeverityForLocomotionType(EAttackType attack) const {
  return skLocomotionSeverity[attack][x1a50_];
}

bool CMetroidPrimeMP1::CanTransitionFromReady(EAttackType attack) {
  switch (skAttackAnimationStates[attack]) {
  case pas::kAS_MeleeAttack:
  case pas::kAS_ProjectileAttack:
    return skAttackSeverity[attack][x1a50_] != -1;
  case pas::kAS_Locomotion:
    return skLocomotionSeverity[attack][x1a50_] != pas::kLT_Invalid;
  case pas::kAS_Scripted:
    return true;
  default:
    return false;
  }
}

void CMetroidPrimeMP1::TryScripted(CStateManager& mgr, int arg) {
  CBodyStateCmdMgrMP1& cmdMgr = BodyCtrl()->CommandMgr();
  cmdMgr.DeliverCmd(CBCScriptedCmdMP1(arg, false, false, 0.f));
}

void CMetroidPrimeMP1::UpdateAdditiveHeadAnimation(float dt) {
  if (mHeadUpAdditiveBodyAnimIndex == -1) {
    return;
  }
  if (xc20_1_) {
    if (xc18_ < 1.f) {
      xc18_ += dt / 0.5f;
      if (xc18_ >= 1.f) {
        xc18_ = 1.f;
      }
    }
  } else if (xc18_ > 0.f) {
    xc18_ -= dt / 0.1f;
    if (xc18_ <= 0.f) {
      xc18_ = 0.f;
    }
  }
  if (xc18_ > 0.f || xc20_2_) {
    if (xc18_ > 0.0001f) {
      AnimationData()->AddAdditiveAnimation(mHeadUpAdditiveBodyAnimIndex, xc18_, true, false);
      xc20_2_ = true;
    } else {
      AnimationData()->DelAdditiveAnimation(mHeadUpAdditiveBodyAnimIndex);
      xc20_2_ = false;
    }
  }
}

void CMetroidPrimeMP1::SetTargetColor(const CColor4f& color, CStateManager& mgr) {
  xc10_ = 0.f;
  xc20_0_ = true;
  xc00_ = color;
  xbf0_ = mBeamColor;
}

void CMetroidPrimeMP1::UpdateTimers(float dt) {
  if (GetBodyCtrl()->GetPercentageFrozen() == 0.f) {
    x1a54_ -= dt;
    x1a5c_ -= dt * GetAnimationData()->GetPlaybackRate();
    xc4c_ -= dt;
  }
  if (mDeflectSoundTime > 0.f) {
    mDeflectSoundTime -= dt;
  }
}

// The mouth is no target of its own in Remastered: these three do nothing.
void CMetroidPrimeMP1::UpdateMouthHealth(CStateManager& mgr) {}

void CMetroidPrimeMP1::SetMouthLockOn(CStateManager& mgr, bool p2) {}

void CMetroidPrimeMP1::UpdateFaceLockOnChange(CStateManager& mgr) {}

void CMetroidPrimeMP1::ResetMouthHealth(CStateManager& mgr) {
  if (CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(x19e4_))) {
    *actor->HealthInfo(mgr) = x19ec_;
  }
}

CTransform4f CMetroidPrimeMP1::GetAudioEmitterTransform() const {
  const CTransform4f locatorXf = GetLctrTransform(rstl::string_l(skHeadLockOnLocator));
  return GetTransform().WithTranslation(locatorXf.GetTranslation());
}

void CMetroidPrimeMP1::RemoveFaceLockOn(CStateManager& mgr) {
  if (CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadColActor))) {
    actor->RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
  }
}

void CMetroidPrimeMP1::ResetFaceLockOn(CStateManager& mgr) {
  if (CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadColActor))) {
    actor->AddMaterial(kMT_Target, kMT_Orbit, mgr);
  }
}

bool CMetroidPrimeMP1::CanRenderUnsorted(const CStateManager& mgr) const {
  return GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_XRay;
}

CVector3f CMetroidPrimeMP1::GetRoomCenter(CStateManager& mgr) {
  TUniqueId id = GetConnectedRelayObject(mgr, kSS_Attack, kSM_Follow);
  float count = 0.f;
  CVector3f center = CVector3f::skZeroVector;
  while (id != kInvalidUniqueId) {
    CScriptWaypointMP1* const waypoint =
        TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(id));
    if (waypoint) {
      center += waypoint->GetTranslation();
      count += 1.f;
    }
    id = waypoint->NextWaypoint(mgr);
  }
  if (count > 0.f) {
    return (1.f / count) * center;
  }
  return CVector3f::skZeroVector;
}

void CMetroidPrimeMP1::DeleteTractorBeamVisorObject(CStateManager& mgr) {
  GameLogicMP1(mgr).DeleteObjectRequest(mBillboardId);
}

void CMetroidPrimeMP1::EnableTractorBeamVisorEffect(CStateManager& mgr, bool enable) {
  if (CHUDBillboardEffectMP1* const effect =
          TCastToPtr< CHUDBillboardEffectMP1 >(GameLogicMP1(mgr).ObjectById(mBillboardId))) {
    effect->GetParticleGen()->SetParticleEmission(enable, CParticleGen::kR_Yes);
  }
}

void CMetroidPrimeMP1::DeleteMissileTarget(CStateManager& mgr) {
  GameLogicMP1(mgr).DeleteObjectRequest(mMissileTarget);
}

void CMetroidPrimeMP1::ResetMissileTarget(CStateManager& mgr) {
  if (CActorMP1* const target =
          TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mMissileTarget))) {
    target->SetTranslation(GameLogicMP1(mgr).GetPlayer()->GetTranslation());
  }
}

TUniqueId CMetroidPrimeMP1::FindBestAttackWaypoint(CStateManager& mgr, bool forward) {
  TUniqueId id = GetConnectedRelayObject(mgr, kSS_Attack, kSM_Follow);
  TUniqueId bestId = kInvalidUniqueId;
  float bestDistance = 0.f;
  while (id != kInvalidUniqueId) {
    if (CScriptWaypointMP1* const waypoint =
            TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      const CVector3f delta = waypoint->GetTranslation() - GetTranslation();
      const float distance = CVector3f::Dot(GetTransform().GetColumn(2), delta);
      if (forward && distance > 0.f && distance > bestDistance) {
        bestDistance = distance;
        bestId = id;
      } else if (!forward && distance < 0.f && distance < bestDistance) {
        bestId = id;
        bestDistance = distance;
      }
      id = waypoint->NextWaypoint(mgr);
    } else {
      id = kInvalidUniqueId;
    }
  }
  return bestId;
}

void CMetroidPrimeMP1::ResetAttackTimeOut(CStateManager& mgr) {
  xc4c_ = Area()->Random().RangeF(xc50_, xc54_);
}

bool CMetroidPrimeMP1::CanJump(CStateManager& mgr, float distance) {
  const TUniqueId id = FindBestAttackWaypoint(mgr, distance >= 0.f);
  if (const CScriptWaypointMP1* const waypoint =
          TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
    const CModelDataMP1* modelData = GetModelData();
    const CVector3f delta = waypoint->GetTranslation() - GetTranslation();
    const float projectedDistance = CVector3f::Dot(GetTransform().GetColumn(2), delta);
    const float scale = modelData->GetScale().GetX() * 1.7320508f * 0.57735026f;
    if (distance >= 0.f) {
      return projectedDistance > distance * scale;
    }
    return projectedDistance < distance * scale;
  }
  return false;
}

bool CMetroidPrimeMP1::ShouldTurn(CStateManager& mgr, float arg) {
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  const float projectedDistance = CVector3f::Dot(GetTransform().GetColumn(2), delta);
  const float scale = GetModelData()->GetScale().GetX() * 1.7320508f * 0.57735026f;
  return projectedDistance < 0.f * scale;
}

bool CMetroidPrimeMP1::Stuck(CStateManager& mgr, float arg) {
  const CVector3f playerDelta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  const float playerDistance = CVector3f::Dot(GetTransform().GetColumn(2), playerDelta);
  const float scale = GetModelData()->GetScale().GetX() * 1.7320508f * 0.57735026f;
  if (playerDistance < 5.f * scale) {
    return false;
  }
  const TUniqueId id = FindBestAttackWaypoint(mgr, true);
  if (const CScriptWaypointMP1* const waypoint =
          TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
    const CModelDataMP1* modelData = GetModelData();
    const CVector3f waypointDelta = waypoint->GetTranslation() - GetTranslation();
    const float waypointDistance = CVector3f::Dot(GetTransform().GetColumn(2), waypointDelta);
    const float waypointScale = modelData->GetScale().GetX() * 1.7320508f * 0.57735026f;
    return waypointDistance < 2.f * waypointScale;
  }
  return true;
}

CProjectileInfoMP1* CMetroidPrimeMP1::ProjectileInfo() {
  switch (xc58_) {
  case 2:
  case 3:
  case 4:
    return &x1428_;
  case 5:
    return &x1580_;
  default:
    return nullptr;
  }
}

void CMetroidPrimeMP1::Touch(CActorMP1& actor, CStateManager& mgr) {}

CMetroidPrimeMP1::~CMetroidPrimeMP1() {}

void CMetroidPrimeMP1::InActive(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x1a5c_ = x1a58_;
    x1a5c_ = 0.2f;
    SetWasHit(false);
    xc40_0_ = true;
    SetFaceVulnerable(mgr, false);
    x1a50_ = 1;
    BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    ResetFaceHealth(mgr);
    mSpeed = 1.f;
    break;
  case kStateMsg_Update:
    if (x1a54_ < 0.f && x1a5c_ < 0.f) {
      x1a54_ = x1a58_;
      x1a5c_ = 0.90000004f;
      x1a50_ = Area()->Random().Next() % 3;
      BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    }
    break;
  case kStateMsg_Deactivate:
    xc40_0_ = false;
    x1efc_0_ = false;
    SetFaceVulnerable(mgr, true);
    ResetAttackTimeOut(mgr);
    x1a5c_ = x1a58_;
    x1a60_ = x1a5c_;
    GameLogicMP1(mgr).SetEnergyBarActorInfo(GetUniqueId(), 2860.f,
                                            CStateManagerGameLogicMP1::EBossType(5), true);
    xbd8_ = xbdc_;
    break;
  }
}

void CMetroidPrimeMP1::Active(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x1a54_ = 0.4f;
    x1a5c_ = x1a60_;
    mSpeed = 1.f;
    break;
  case kStateMsg_Update:
    if ((x838_ != 0 || x1a50_ != 1) && x1a54_ < 0.f && x1a5c_ < 0.f) {
      x1a54_ = x1a58_;
      x1a5c_ = 0.90000004f;
      x1a50_ = Area()->Random().Next() % 3;
      BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    }
    break;
  case kStateMsg_Deactivate:
    x1a60_ = 0.2f;
    break;
  }
}

void CMetroidPrimeMP1::SelectTarget(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateMachineState.SetDelay(CMath::Clamp(0.2f, xc50_ / 4.f, 1.f));
    break;
  case kStateMsg_Update:
    PickNextMajorAttack(mgr);
    break;
  case kStateMsg_Deactivate:
    ResetAttackTimeOut(mgr);
    x19f8_3_ = false;
    break;
  }
}

void CMetroidPrimeMP1::Taunt(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Taunt, &CPatternedMP1::TryTaunt, skTaunts[x1a50_]);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMetroidPrimeMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    xc58_ = 7;
    x1a5c_ = 1.0999999f;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack,
               SeverityForAttackType(static_cast< EAttackType >(mNextAttack)));
    if (mAnimState == kAS_Repeat) {
      x1a50_ = 1;
      BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    xc58_ = 0;
    ResetAttackTimeOut(mgr);
    x1a60_ = 1.2166667f;
    x13d0_->SetParticleEmission(false, CParticleGen::kR_Yes);
    EnableParasiteQueenProjectile(mgr, false);
    mNextAttack = 2;
    break;
  }
}

void CMetroidPrimeMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    xc58_ = 6;
    x1a5c_ = 0.2f;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack,
               SeverityForAttackType(static_cast< EAttackType >(9)));
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    xc58_ = 0;
    ResetAttackTimeOut(mgr);
    mNextAttack = 2;
    break;
  }
}

void CMetroidPrimeMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    switch (mNextAttack) {
    case 2:
      xc58_ = 2;
      break;
    case 3:
      xc58_ = 3;
      break;
    case 4:
      xc58_ = 4;
      break;
    case 5:
      xc58_ = 5;
      break;
    }
    x1a5c_ = 1.2666667f;
    ResetMissileTarget(mgr);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack,
               SeverityForAttackType(static_cast< EAttackType >(mNextAttack)));
    if (mAnimState == kAS_Repeat) {
      x1a50_ = 1;
      BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    xc58_ = 0;
    ResetAttackTimeOut(mgr);
    break;
  }
}

void CMetroidPrimeMP1::Cover(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    xc58_ = 12;
    x1a5c_ = 1.2666667f;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack,
               SeverityForAttackType(static_cast< EAttackType >(13)));
    if (mAnimState == kAS_Repeat) {
      x1a50_ = 1;
      BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    xc58_ = 0;
    ResetAttackTimeOut(mgr);
    mNextAttack = 2;
    break;
  }
}

void CMetroidPrimeMP1::CoverAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    xc58_ = 1;
    x1a5c_ = 1.9666666f;
    break;
  case kStateMsg_Update: {
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack,
               SeverityForAttackType(static_cast< EAttackType >(0)));
    if (mAnimState == kAS_Repeat) {
      x1a50_ = 1;
      BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    }
    const CVector3f target = 16.f * GetTransform().GetColumn(2) + GetTranslation();
    const CVector3f direction = (target - GetTranslation()).AsNormalized();
    const CVector3f playerDelta =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    if (CVector3f::Dot(direction, playerDelta) < 15.f) {
      PushPlayer(mgr, target - GameLogicMP1(mgr).GetPlayer()->GetTranslation(), arg);
    }
    break;
  }
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    xc58_ = 0;
    break;
  }
}

void CMetroidPrimeMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    SetFaceVulnerable(mgr, false);
    RemoveFaceLockOn(mgr);
    xc20_4_ = false;
    xc20_3_ = false;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_KnockBack, &CPatternedMP1::TryFlinch, 5);
    if (mDamageCooldownTimer < 0.25f * skDamageHitTime) {
      mDamageCooldownTimer = skDamageHitTime;
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    SetFaceVulnerable(mgr, true);
    x1a50_ = 1;
    BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    ResetFaceLockOn(mgr);
    break;
  }
}

void CMetroidPrimeMP1::Retreat(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mAnimState = kAS_Ready;
    ForwardScriptMsgs(kSS_Zero, mgr);
    const TUniqueId id = GetConnectedRelayObject(mgr, kSS_CloseIn, kSM_Follow);
    if (const CScriptWaypointMP1* const waypoint =
            TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
      SetTransform(waypoint->GetTransform());
    }
    x1a50_ = 1;
    BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Scripted, static_cast< FTryCommand >(&CMetroidPrimeMP1::TryScripted),
               xc44_);
    break;
  case kStateMsg_Deactivate: {
    mAnimState = kAS_NotReady;
    const TUniqueId id = GetConnectedRelayObject(mgr, kSS_Retreat, kSM_Follow);
    if (const CScriptWaypointMP1* const waypoint =
            TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
      SetTransform(waypoint->GetTransform());
    }
    ++xc48_;
    break;
  }
  }
}

void CMetroidPrimeMP1::Crouch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 5);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    ResetAttackTimeOut(mgr);
    break;
  }
}

void CMetroidPrimeMP1::Dodge(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    x1a50_ = 1;
    BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryStep, 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMetroidPrimeMP1::Enraged(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    ChangeFaceVulnerability(mgr);
    break;
  }
}

void CMetroidPrimeMP1::Land(CStateManager& mgr, EStateMsg msg, float arg) {
  if (msg == kStateMsg_Activate) {
    ChangeFaceVulnerability(mgr);
  }
}

void CMetroidPrimeMP1::Growth(CStateManager& mgr, EStateMsg msg, float arg) {
  if (msg == kStateMsg_Activate) {
    mSpeed = 1.4f;
  }
}

void CMetroidPrimeMP1::Approach(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    SetFaceVulnerable(mgr, false);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 2);
    if (mAnimState == kAS_Repeat) {
      x1a50_ = 1;
      BodyCtrl()->SetLocomotionType(skLocomotions[x1a50_]);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    SetFaceVulnerable(mgr, true);
    ResetAttackTimeOut(mgr);
    break;
  }
}

CCameraShakeEnvelope CMetroidPrimeCameraShakeAxisDataEnvelopeMP1::CreateCameraShakeEnvelopeData() const {
  return CCameraShakeEnvelope(0, mAttackTime, mSustainTime, mDuration, mMagnitude);
}

CCameraShakeAxisData CMetroidPrimeCameraShakeAxisDataMP1::CreateCameraShakeAxisData() const {
  return CCameraShakeAxisData(mUseModulation, mAM.CreateCameraShakeEnvelopeData(),
                              mFM.CreateCameraShakeEnvelopeData());
}
