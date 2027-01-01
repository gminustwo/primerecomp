#include "MetroidPrime/Enemies/CRidleyMP1.hpp"

#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CShadowProjectorMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Components/CMaterialVariableDriverMP1GOC.hpp"
#include "MetroidPrime/Components/CPlasmaProjectileMP1GOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/HUD/CHUDMemoParmsMP1.hpp"
#include "MetroidPrime/HUD/CSamusHudMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRidleyMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CBeamProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CPlasmaProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "libm.h"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

const float CRidleyMP1::skMouthLocatorRotation = -40.f;
const float CRidleyMP1::skHeadTrackAngle = CRelAngle::FromDegrees(40.f).AsRadians();
const float CRidleyMP1::skHeadTrackSpeedLaserRun = CRelAngle::FromDegrees(10.f).AsRadians();
const float CRidleyMP1::skHeadTrackSpeedLaserSweep = CRelAngle::FromDegrees(180.f).AsRadians();
const float CRidleyMP1::skDragFactor = 0.2f;
const float CRidleyMP1::skCollisionActorMass = 10.f;
const float CRidleyMP1::skCollisionActorHealth = 1000.f;
const float CRidleyMP1::skPopupDistance = 44.f;
const float CRidleyMP1::skDodgeDistance = 20.f;
const float CRidleyMP1::skLandHeight = 9.f;
const float CRidleyMP1::skWingHeight = 3.33f;
const float CRidleyMP1::skGravityConstant = 50.f;
const float CRidleyMP1::skMinPerspScale = 0.3f;
const float CRidleyMP1::skMinPerspDist = 100.f;
const float CRidleyMP1::skMaxPerspDist = 350.f;
const float CRidleyMP1::skLaserTurnRate = 120.f;
const float CRidleyMP1::skLaserMoveRate = 90.f;
const float CRidleyMP1::skMaxLaserAcceleration = 0.5f;
const float CRidleyMP1::skLaserAccelerationSpeed = 0.5f;
const float CRidleyMP1::skRadarRange = 350.f;
const float CRidleyMP1::skRadarHalfHeight = 175.f;
const int CRidleyMP1::skCinematicBombingRunRandomSeed = 4000;
const float CRidleyMP1::skBeamSphereCastRadius = 1.55f;
const CRidleyMP1::STailJoint CRidleyMP1::skTailJointList[4] = {
    {"Tail_1", "Tail_3", 1.48f},
    {"Tail_3", "Tail_5", 1.48f},
    {"Tail_5", "Tail_7", 1.48f},
    {"Tail_7", "Tail_9", 1.48f},
};
const rstl::string CRidleyMP1::skBreastPlateSegName = rstl::string_l("breastPlate_LCTR");
const rstl::string CRidleyMP1::skMouthSegName = rstl::string_l("mouth_LCTR");
const rstl::string CRidleyMP1::skHeadSegName = rstl::string_l("Head_1");
const rstl::string CRidleyMP1::skRootSegName = rstl::string_l("Skeleton_Root");
const CColor4f CRidleyMP1::skYellowDamageColor = CColor4f(0.15f, 0.15f, 0.f, 1.f);
const CColor4f CRidleyMP1::skRedDamageColorStage2 = CColor4f(0.5f, 0.f, 0.f, 1.f);
const CColor4f CRidleyMP1::skRedDamageColorStage3 = CColor4f(0.23f, 0.f, 0.f, 1.f);
const CRidleyMP1::SSphereJoint CRidleyMP1::skSphereJointList[10] = {
    {"Skeleton_Root", 1.35f}, {"Spine_2", 1.35f},  {"breastPlate_LCTR", 0.68f}, {"Head_1", 1.35f},
    {"L_wrist", 1.1f},        {"R_wrist", 1.1f},   {"L_ankle", 1.35f},          {"R_ankle", 1.35f},
    {"L_pinky_1", 0.9f},      {"R_pinky_1", 0.9f},
};
const CDamageVulnerabilityMP1 CRidleyMP1::skNoRadiusDamageVulnerability =
    CDamageVulnerabilityMP1(kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal,
                            kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal, kVN_DirectImmune,
                            kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal,
                            kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal, kDT_None);
const CDamageVulnerabilityMP1 CRidleyMP1::skMouthDamageVulnerability =
    CDamageVulnerabilityMP1(kVN_DirectNormal, kVN_DirectWeak, kVN_DirectNormal, kVN_DirectNormal,
                            kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal, kVN_DirectImmune,
                            kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal,
                            kVN_DirectNormal, kVN_DirectNormal, kVN_DirectNormal, kDT_None);

static const float skDamageHitTime = 0.33f;
static const CColor4f skNoDamageColor(0.f, 0.f, 0.f, 1.f);
static const CColor4f skLandEffectColor(1.f, 1.f, 1.f, 1.f);

// The model without the energy in the wings, for the last part of the fight.
static const rstl::string skNoEnergyModel = rstl::string_l("Ridley_no_energy");

static const rstl::string skWingEffects[24] = {
    rstl::string_l("WingSmokeSmall1"), rstl::string_l("WingSmokeSmall2"),
    rstl::string_l("WingSmokeSmall3"), rstl::string_l("WingSmokeSmall4"),
    rstl::string_l("WingSmokeSmall5"), rstl::string_l("WingSmokeSmall6"),
    rstl::string_l("WingSmokeSmall7"), rstl::string_l("WingSmokeSmall8"),
    rstl::string_l("WingFire1"),       rstl::string_l("WingFire2"),
    rstl::string_l("WingFire3"),       rstl::string_l("WingFire4"),
    rstl::string_l("WingFire5"),       rstl::string_l("WingFire6"),
    rstl::string_l("WingFire7"),       rstl::string_l("WingFire8"),
    rstl::string_l("WingSparks1"),     rstl::string_l("WingSparks2"),
    rstl::string_l("WingSparks3"),     rstl::string_l("WingSparks4"),
    rstl::string_l("WingSparks5"),     rstl::string_l("WingSparks6"),
    rstl::string_l("WingSparks7"),     rstl::string_l("WingSparks8"),
};
static const rstl::string skWingBones[30] = {
    rstl::string_l("L_wingBone1_1"),    rstl::string_l("L_wingBone1_2"),
    rstl::string_l("L_wingBone2_1"),    rstl::string_l("L_wingBone2_2"),
    rstl::string_l("L_wingBone3_1"),    rstl::string_l("L_wingBone3_2"),
    rstl::string_l("L_wingFlesh1_1"),   rstl::string_l("L_wingFlesh1_2"),
    rstl::string_l("L_wingFlesh2_1"),   rstl::string_l("L_wingFlesh2_2"),
    rstl::string_l("L_wingFlesh3_1"),   rstl::string_l("L_wingFlesh3_2"),
    rstl::string_l("R_wingBone1_1"),    rstl::string_l("R_wingBone1_2"),
    rstl::string_l("R_wingBone2_1"),    rstl::string_l("R_wingBone2_2"),
    rstl::string_l("R_wingBone3_1"),    rstl::string_l("R_wingBone3_2"),
    rstl::string_l("R_wingFlesh1_1"),   rstl::string_l("R_wingFlesh1_2"),
    rstl::string_l("R_wingFlesh2_1"),   rstl::string_l("R_wingFlesh2_2"),
    rstl::string_l("R_wingFlesh3_1"),   rstl::string_l("R_wingFlesh3_2"),
    rstl::string_l("L_wingtip_1_LCTR"), rstl::string_l("L_wingtip_2_LCTR"),
    rstl::string_l("L_wingtip_3_LCTR"), rstl::string_l("R_wingtip_1_LCTR"),
    rstl::string_l("R_wingtip_2_LCTR"), rstl::string_l("R_wingtip_3_LCTR"),
};

// What the attack is and how likely, else the other one.
struct SRidleyAttack {
  int mPrimary;
  float mProbability;
  int mAlternate;
  constexpr SRidleyAttack(int primary = -1, float probability = 100.f, int alternate = -1)
  : mPrimary(primary)
  , mProbability(probability)
  , mAlternate(alternate) {}
};
static const SRidleyAttack skStage3Attacks[4][7] = {
    {SRidleyAttack(2), SRidleyAttack(1), SRidleyAttack(2), SRidleyAttack(5, 100.f, 7),
     SRidleyAttack(1)},
    {SRidleyAttack(6), SRidleyAttack(5, 100.f, 2), SRidleyAttack(6), SRidleyAttack(2),
     SRidleyAttack(1)},
    {SRidleyAttack(5), SRidleyAttack(2), SRidleyAttack(6), SRidleyAttack(5, 100.f, 6),
     SRidleyAttack(1)},
    {SRidleyAttack(2, 30.f, 7), SRidleyAttack(5, 100.f, 5), SRidleyAttack(5, 100.f, 5),
     SRidleyAttack(5, 100.f, 5), SRidleyAttack(1), SRidleyAttack(6, 50.f, 7)},
};
static const SRidleyAttack skStage2Attacks[5][12] = {
    {SRidleyAttack(0), SRidleyAttack(3), SRidleyAttack(2), SRidleyAttack(3, 50.f, 4),
     SRidleyAttack(0), SRidleyAttack(3), SRidleyAttack(2), SRidleyAttack(3, 50.f, 4),
     SRidleyAttack(5)},
    {SRidleyAttack(5), SRidleyAttack(1), SRidleyAttack(1), SRidleyAttack(1), SRidleyAttack(1)},
    {SRidleyAttack(5), SRidleyAttack(0), SRidleyAttack(0, 50.f, 4), SRidleyAttack(2),
     SRidleyAttack(3, 50.f, 4), SRidleyAttack(2), SRidleyAttack(3, 50.f, 4), SRidleyAttack(0),
     SRidleyAttack(2, 50.f, 3), SRidleyAttack(2)},
    {SRidleyAttack(5), SRidleyAttack(1), SRidleyAttack(1), SRidleyAttack(1), SRidleyAttack(1)},
    {SRidleyAttack(5), SRidleyAttack(0), SRidleyAttack(0, 50.f, 3), SRidleyAttack(3),
     SRidleyAttack(0, 50.f, 3), SRidleyAttack(2), SRidleyAttack(2, 50.f, 4), SRidleyAttack(0)},
};

// How Ridley flies by while bombing, for each fifth of its energy.
struct SBombingRun {
  int mStep;
  int mBeam;
};
static const SBombingRun skBombingRuns[5] = {
    {1, 0}, {2, 0}, {2, 1}, {2, 0}, {2, 1}};

CRidleyDataMP1::CRidleyDataMP1(const SLdrRidleyMP1& properties)
: mBreastPlateModel(properties.x300_)
, mBreastPlateArmorModel(properties.x310_)
, mLandEffect(properties.x340_)
, x30_(properties.x678_)
, x34_(properties.x67c_)
, x38_(properties.x680_)
, x3c_(properties.x684_)
, x40_(properties.x350_)
, x50_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x3e0_))
, mBeamInfo(
      NTypedefToMP1Type::SLdrIntroBossAttack_MP1TypedefToBeamInfoMP1(properties.mIntroBossAttack))
, mBeamSound(properties.x360_)
, mBeamSoundPosition(properties.x688_)
, x120_(properties.x380_)
, x130_(properties.x390_)
, x140_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x494_))
, x170_(CCameraShakeDataMP1::SoftHorizShake(0.5f, 0.75f))
, x280_(properties.x3a0_)
, x290_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x4dc_))
, x2c0_(CCameraShakeDataMP1::SoftHorizShake(0.5f, 0.75f))
, x3d0_(properties.x3b0_)
, x3e0_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x524_))
, x410_(CCameraShakeDataMP1::SoftHorizShake(0.5f, 0.75f))
, x520_(properties.x68c_)
, x524_(properties.x690_)
, x528_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x56c_))
, x558_(properties.x694_)
, x55c_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x594_))
, x58c_(properties.x698_)
, x590_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x5bc_))
, x5c0_(properties.x69c_)
, mElectric(properties.x3c0_)
, x5d4_(properties.x6a0_)
, x5d8_(properties.x3d0_)
, x5e8_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x5e4_))
, mWingDisintegration(properties.mSpline)
, mShadowOpacity(CMath::Clamp(0.f, properties.mProjectedShadowDataMP1.x4_, 1.f))
, x654_(properties.x370_) {}

CRidleyMP1::CRidleyMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                       const CModelDataMP1& model, const CPatternedInfoMP1& pInfo,
                       const CActorParametersMP1& actParms, const SLdrRidleyMP1& properties)
: CPatternedMP1(kPA_Ridley, kFT_Zero, info, xf, model, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Flyer, actParms, CKnockBackMgrMP1::kCS_Large)
, mExternalData(mgr)
, mData(properties)
, mTailCollision(nullptr)
, mBodyCollision(nullptr)
, mHeadId(kInvalidUniqueId)
, mBreastPlateId(kInvalidUniqueId)
, mLandEffect(NParticleUtilsMP1::build_gen_description(
      CObjectId(mData.mLandEffect), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mBreastPlateModel(*GetOwnerGOC(),
                    CStaticResMPT(CObjectId(mData.mBreastPlateModel), CScale3f(model.GetScale())),
                    CModelLightingDataMP1::FromParams(actParms))
, mBreastPlateArmorModel(
      *GetOwnerGOC(),
      CStaticResMPT(CObjectId(mData.mBreastPlateArmorModel), CScale3f(model.GetScale())),
      CModelLightingDataMP1::FromParams(actParms))
, mBreastPlateSegId(GetModelData()->GetAnimationData()->GetLocatorSegId(skBreastPlateSegName))
, x1054_0_(true)
, x1054_1_(true)
, x1054_2_(false)
, x1054_3_(false)
, x1054_4_(false)
, x1054_5_(false)
, x1054_6_(false)
, x1054_7_(false)
, x1054_8_(false)
, x1054_9_(false)
, x1054_10_(false)
, mShotAt(false)
, x1054_13_(false)
, x1054_15_(true)
, x1054_16_(false)
, x1054_17_(true)
, x1054_18_(false)
, mShadowEnabled(true)
, x1054_20_(false)
, x1054_21_(false)
, x1054_22_(false)
, x1054_23_(false)
, x1054_24_(false)
, x1054_25_(false)
, x1054_27_(true)
, x1054_29_(false)
, x1054_30_(false)
, x1054_31_(true)
, x1058_(CTransform4f::skIdentity)
, x1088_(20.f)
, x108c_(12.f)
, x1090_(40.f)
, x1094_(10.f)
, x1098_(CAABox::skInvertedBox)
, x10b0_(GetModelData()->GetScale().GetX() * skPopupDistance)
, x10b4_(GetModelData()->GetScale().GetX() * skDodgeDistance)
, x10bc_(GetModelData()->GetScale().GetX() * skLandHeight)
, x10c0_(0.f, 0.f, 0.f)
, x10cc_(0.f, 0.f, 0.f)
, x10d8_(2)
, x10dc_(0)
, x10e0_(0)
, x10e4_(0.f)
, x10e8_(mData.x34_)
, x10ec_(mData.x38_)
, x10f0_(mData.x3c_)
, x10f4_(0.f)
, x10f8_(0.f)
, x10fc_(GetModelData()->GetAnimationData()->GetLocatorSegId(skRootSegName))
, mHeadTracking(*GetAnimationData(), skHeadSegName, skHeadTrackAngle, skHeadTrackSpeedLaserSweep,
                CBoneTrackingMP1::EBoneTrackingFlags(CBoneTrackingMP1::kBTF_NoParentOrigin |
                                                     CBoneTrackingMP1::kBTF_ParentIk))
, mPlasmaProjectile(kInvalidUniqueId)
, x1140_(CObjectId(mData.x40_), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), mData.x50_)
, mHeadSegId(GetModelData()->GetAnimationData()->GetLocatorSegId(skHeadSegName))
, mMouthSegId(GetModelData()->GetAnimationData()->GetLocatorSegId(skMouthSegName))
, x1190_(CTransform4f::RotateX(CRelAngle::FromDegrees(-skMouthLocatorRotation)))
, x11c0_(0.f, 0.f, 0.f)
, x11cc_(0.f, 0.f, 0.f)
, x11e0_(0.f, 0.f, 0.f)
, x11ec_(0.f, 0.f, 1.f)
, x11f8_(0.f, 0.f, 1.f)
, x1204_(0.f)
, x1208_(0.f)
, x120c_(120.f)
, x1210_(CObjectId(mData.x120_), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), mData.x140_)
, x1258_(CObjectId(mData.x130_), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), mData.x140_)
, x12a0_(CObjectId(mData.x280_), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), mData.x290_)
, mAiStage(2)
, x12ec_(0.f)
, x12f0_(0.f)
, x12f4_(0.f)
, x12f8_(0.f)
, x1300_(4)
, x1304_(2)
, x1308_(GetContactDamage())
, mBeamSound(TOptionalToken< CAudioSoundEffect >::GetObjLocked(
      *gpResourceStore, CObjectId(mData.mBeamSound), GetArea()->GetAssetId()))
, x135c_(0)
, x1360_(0)
, x1364_(0.f)
, x1368_(0.f)
, x136c_(1)
, x1370_(1)
, x1374_(0.f)
, mElectricDesc(static_cast< CElectricDescription* >(nullptr))
, mElectric2Desc(static_cast< CParticleElectric2Description* >(nullptr))
, x149c_(0.f)
, x14a4_(3, CSegId())
, x14b4_(3, 0)
, mShadow(NEW CShadowProjectorMP1(kSPS_Decal, properties.mProjectedShadowDataMP1.x0_,
                                  NCustomRender::SShadowMapLodParams{0xff, 0, 0xff}))
, x14d0_(false)
, x14d4_(0x845fed)
, x14d8_(1.f)
, x14dc_(0.f)
, x14e0_0_(false)
, x14e0_1_(false)
, x14e4_(CObjectId::Invalid())
, x1530_(false)
, mBodyDamageReactionDriverId(kInvalidUniqueId)
, x156c_(false) {
  SetDoTargetDistanceTest(false);
  x1140_.Token().Lock();
  x1210_.Token().Lock();
  x1258_.Token().Lock();
  x12a0_.Token().Lock();
  const CObjectId electric = mData.mElectric;
  if (electric != gkInvalidAssetId) {
    const CObjectId& areaId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
    CGameArea& area = *GetOwnerGOC()->EntityGOC()->GetArea();
    if (gpResourceFactory->GetTypeById(electric) == CElectricDescription::ResType()) {
      mElectricDesc = NParticleUtilsMP1::electric_build_description(electric, areaId);
      for (int i = 0; i < 3; ++i) {
        mElectric.push_back(rstl::auto_ptr< CParticleElectric >(
            static_cast< CParticleElectric* >(NParticleUtilsMP1::electric_build(
                area.GetSceneProxy(), mElectricDesc,
                NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                                mExternalData.mData)))));
        mElectric.back()->SetParticleEmission(false, CParticleGen::kR_Yes);
      }
    } else {
      mElectric2Desc = TLockedToken< CParticleElectric2Description >(gpResourceStore->GetObj(
          CObjectTag(CParticleElectric2::StaticResType(), electric, areaId, nullptr)));
      for (int i = 0; i < 3; ++i) {
        mElectric2.push_back(rstl::auto_ptr< CParticleElectric2 >(
            static_cast< CParticleElectric2* >(NParticleUtilsMP1::electric2_build(
                area.GetSceneProxy(), mElectric2Desc,
                NParticleUtilsMP1::build_params(mgr, area, &info, mExternalData.mData), i != 0))));
        mElectric2.back()->SetParticleEmission(false, CParticleGen::kR_Yes);
      }
    }
  }
  for (int i = 0; i < 30; ++i) {
    mWingBoneIds.push_back(GetModelData()->GetAnimationData()->GetLocatorSegId(skWingBones[i]));
  }
  x10b8_ = GetModelData()->GetScale().GetX() *
           GetAnimationDistance(CPASAnimParmData(pas::kAS_MeleeAttack, CPASAnimParm::FromEnum(4),
                                                 CPASAnimParm::FromEnum(3)));
  KnockBackCtrl().SetAnimReactionRange(CKnockBackMgrMP1::kAR_Flinch, CKnockBackMgrMP1::kAR_Flinch);
  KnockBackCtrl().SetEnableBurn(false);
  KnockBackCtrl().SetEnableFreeze(false);
  KnockBackCtrl().SetEnableShock(false);
  KnockBackCtrl().SetEnableLaggedBurnDeath(false);
  SetDrawShadow(false);
  mBreastPlateArmorModel.SetXRayModel(
      *GetOwnerGOC(), CModelDataMP1::TModelIds(properties.x330_, CObjectId::Invalid()));
  mBreastPlateModel.SetXRayModel(*GetOwnerGOC(),
                                 CModelDataMP1::TModelIds(properties.x320_, CObjectId::Invalid()));
  const rstl::optional_object< CObjectId > noEnergyModel =
      AnimationData()->GetSubCharacterModelIdByName(CStringHashedCase(skNoEnergyModel), true);
  if (noEnergyModel.valid()) {
    x14e4_ = *noEnergyModel;
  }
}

CRidleyMP1::~CRidleyMP1() {}

CTransform4f CRidleyMP1::GetAudioEmitterTransform() const {
  const CVector3f position = GetLctrTransform(skBreastPlateSegName).GetTranslation();
  return GetTransform().WithTranslation(position);
}

void CRidleyMP1::SetBodyDamageReactionDriverId(TUniqueId id) { mBodyDamageReactionDriverId = id; }

void CRidleyMP1::DeliverScriptMessage(CStateManager& mgr, TUniqueId target,
                                      EScriptObjectMessage msg) const {
  GameLogicMP1(mgr).DeliverScriptMsg(target, GetUniqueId(), msg);
}

void* CRidleyMP1::TypesMatch(int type) const {
  if (type == kTI_CRidleyMP1) {
    return const_cast< CRidleyMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CRidleyMP1::Touch(CActorMP1& actor, CStateManager& mgr) { CPatternedMP1::Touch(actor, mgr); }

void CRidleyMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered:
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    BodyCtrl()->Activate(mgr);
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    SetupCollisionManagers(mgr);
    x1364_ = HealthInfo(mgr)->GetHP();
    x10e4_ = x1364_;
    x1368_ = 0.8f * x1364_;
    break;
  case kSM_Reset:
    x1054_25_ = true;
    if (GetActive()) {
      x156c_ = true;
      break;
    }
    CPatternedMP1::AcceptScriptMsg(kSM_Activate, uid, mgr);
  case kSM_Activate: {
    gameLogic.SetEnergyBarActorInfo(GetUniqueId(), x10f0_ + (x1364_ + x10ec_),
                                    CStateManagerGameLogicMP1::kBT_Ridley, true);
    HealthInfo(mgr)->SetHP(x10f0_ + (x10e4_ + x10ec_));
    CPlayerMP1& player = *gameLogic.GetPlayer();
    player.SetIsOverrideRadarRadius(true);
    player.SetRadarXYRadiusOverride(skRadarRange);
    player.SetRadarZRadiusOverride(skRadarHalfHeight);
    break;
  }
  case kSM_Deactivate:
    mBodyCollision->SetActive(mgr, false);
    mTailCollision->SetActive(mgr, false);
    gameLogic.GetPlayer()->SetIsOverrideRadarRadius(false);
    break;
  case kSM_Deleted:
    mBodyCollision->Destroy(mgr);
    mTailCollision->Destroy(mgr);
    if (mPlasmaProjectile != kInvalidUniqueId) {
      gameLogic.DeleteObjectRequest(mPlasmaProjectile);
      mPlasmaProjectile = kInvalidUniqueId;
    }
    break;
  case kSM_InitializedInArea: {
    const TUniqueId id = GetConnectedObject(mgr, kSS_Patrol, kSM_Follow);
    if (id != kInvalidUniqueId) {
      if (CScriptWaypointMP1* const center =
              TCastToPtr< CScriptWaypointMP1 >(gameLogic.ObjectById(id))) {
        x1058_ = center->GetTransform();
        if (CScriptWaypointMP1* const next =
                TCastToPtr< CScriptWaypointMP1 >(gameLogic.ObjectById(center->NextWaypoint(mgr)))) {
          const CVector3f nextDelta = next->GetTranslation() - center->GetTranslation();
          x1088_ = CVector2f(nextDelta.GetX(), nextDelta.GetZ()).Magnitude();
          x108c_ = next->GetTranslation().GetY() - x1058_.GetTranslation().GetY();
          if (const CScriptWaypointMP1* const last = TCastToConstPtr< CScriptWaypointMP1 >(
                  gameLogic.GetObjectById(next->NextWaypoint(mgr)))) {
            const CVector3f lastDelta = last->GetTranslation() - x1058_.GetTranslation();
            x1090_ = CVector2f(lastDelta.GetX(), lastDelta.GetZ()).Magnitude();
            x1094_ = last->GetTranslation().GetY() - x1058_.GetTranslation().GetY();
            const CVector3f middle = x1058_.GetTranslation();
            const CVector3f extent(x1090_, 0.f, x1090_);
            x1098_ = CAABox(middle - extent - CVector3f(0.f, 10.f, 0.f),
                            middle + extent + CVector3f(0.f, 100.f, 0.f));
          }
        }
      }
    }
    break;
  }
  case kSM_Damage:
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(gameLogic.ObjectById(uid))) {
      const float damage = skCollisionActorHealth - actor->HealthInfo(mgr)->GetHP();
      actor->HealthInfo(mgr)->SetHP(skCollisionActorHealth);
      bool suppressKnockback = false;
      bool generate = false;
      switch (mAiStage) {
      case 2:
        if (x1054_20_) {
          suppressKnockback = true;
        } else {
          bool spread = false;
          x10e4_ -= damage;
          x10f8_ = skDamageHitTime;
          mDamageColor = skRedDamageColorStage2;
          if (x10e4_ <= 0.f) {
            mAiStage = 3;
            x1054_1_ = false;
            SetStage3Immunity(mgr);
            x1368_ = 0.6667f * mData.x38_;
            if (GetBodyCtrl()->GetLocomotionType() != pas::kLT_Combat) {
              for (int i = 0; i < 24; ++i) {
                ModelData()->AnimationData()->SetEffectState(skWingEffects[i], true, mgr);
              }
            }
            spread = true;
            x1374_ = 2.f * skDamageHitTime;
            x10e4_ = 0.f;
          } else if (x10e4_ < x1368_) {
            x1360_ = 0;
            x1054_11_ = true;
            suppressKnockback = true;
            spread = true;
            x1374_ = 2.f * skDamageHitTime;
            x135c_ = x135c_ < 4 ? x135c_ + 1 : 4;
            x1368_ = 0.2f * static_cast< float >(4 - x135c_) * x1364_;
          } else if (x1054_18_ && !x1054_7_ && damage > mData.x5d4_) {
            suppressKnockback = true;
            BodyCtrl()->CommandMgr().DeliverCmd(
                CBCKnockBackCmdMP1(GetTransform().GetColumn(2), pas::kS_Zero));
          }
          ActivateWingElectricity(2.f * skDamageHitTime, spread);
        }
        break;
      case 3:
        if (x1054_13_) {
          const CTransform4f headXf = GetLctrTransform(mHeadSegId);
          if (CVector3f::Dot(gameLogic.GetPlayer()->GetTranslation() - headXf.GetTranslation(),
                             headXf.GetColumn(2)) < 0.5f) {
            suppressKnockback = true;
            break;
          }
        }
        TakeDamage(CVector3f::skForwardVector, 1.f);
        x10f4_ = skDamageHitTime;
        if (x1054_13_) {
          x10e8_ -= damage;
          mDamageColor = skYellowDamageColor;
          if (x10e8_ <= 0.f) {
            x1054_13_ = false;
            suppressKnockback = true;
            mShotAt = true;
            x10e8_ = mData.x34_;
          } else {
            generate = damage >= 40.f && x1054_30_;
          }
        } else if (x1054_3_) {
          mDamageColor = GetRedDamageColor(mAiStage);
          if (x10ec_ > 0.f) {
            x10ec_ -= damage;
            if (x10ec_ <= 0.f) {
              x1054_2_ = true;
              suppressKnockback = true;
              x10ec_ = 0.f;
              x1368_ = 0.6667f * mData.x3c_;
              x135c_ = 3;
            } else if (x10ec_ < x1368_) {
              suppressKnockback = true;
              BodyCtrl()->CommandMgr().DeliverCmd(
                  CBCKnockBackCmdMP1(GetTransform().GetColumn(2), pas::kS_Six));
              x1368_ -= 0.3333f * mData.x38_;
            }
          } else {
            x10f0_ -= damage;
            if (x10f0_ <= 0.f) {
              mPendingDeath = true;
              gameLogic.GetPlayer()->SetIsOverrideRadarRadius(false);
              x10f0_ = 0.f;
            } else if (x10f0_ < x1368_) {
              suppressKnockback = true;
              BodyCtrl()->CommandMgr().DeliverCmd(
                  CBCKnockBackCmdMP1(GetTransform().GetColumn(2), pas::kS_Six));
              x1368_ -= 0.3333f * mData.x3c_;
            }
          }
        }
        break;
      }
      HealthInfo(mgr)->SetHP(x10f0_ + (x10e4_ + x10ec_));
      if (generate) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::EGenerateType(5), CVector3f(0.f, 0.f, 0.f)));
        x1054_30_ = false;
      } else if (!suppressKnockback) {
        if (const CGameProjectileMP1* const projectile = TCastToConstPtr< CGameProjectileMP1 >(
                gameLogic.GetObjectById(actor->GetLastTouchedObject()))) {
          const CDamageInfoMP1& info = projectile->GetCurrentDamageInfo();
          KnockBack(projectile->GetVelocity(), mgr, info, info.GetKnockBackPower(), true, false);
        }
      }
    }
    break;
  case kSM_InvulnDamage:
    if (const CGameProjectileMP1* const projectile =
            TCastToConstPtr< CGameProjectileMP1 >(gameLogic.GetObjectById(uid))) {
      TUniqueId target = kInvalidUniqueId;
      bool applyDamage = false;
      switch (mAiStage) {
      case 2:
        if (!x1054_7_) {
          target = mBreastPlateId;
          applyDamage = true;
        }
        break;
      case 3:
        if (x1054_13_) {
          target = mHeadId;
          applyDamage = true;
        } else if (x1054_3_) {
          target = mBreastPlateId;
          applyDamage = true;
        }
        break;
      }
      if (applyDamage) {
        CDamageInfoMP1 damage = projectile->GetCurrentDamageInfo();
        damage.SetRadius(0.f);
        gameLogic.ApplyDamage(mgr, uid, target, projectile->GetOwnerId(), damage,
                              NStateManagerLogicDefaults::default_damage_filter(),
                              NStateManagerLogicDefaults::default_knockback_dir(),
                              rstl::optional_object< CVector3f >(), true);
      }
    }
    break;
  case kSM_Touched:
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(gameLogic.ObjectById(uid))) {
      if (actor->GetMaterialFilter().Passes(CMaterialListMP1(kMT_Platform))) {
        if (CScriptPlatformMP1* const platform =
                TCastToPtr< CScriptPlatformMP1 >(const_cast< CEntityMP1* >(
                    gameLogic.GetObjectById(actor->GetLastTouchedObject())))) {
          const TUniqueId id = GetUniqueId();
          const TUniqueId platformId = platform->GetUniqueId();
          gameLogic.ApplyDamage(
              mgr, id, platformId, id,
              CDamageInfoMP1(CWeaponModeMP1(kWT_AI), 1.f + platform->HealthInfo(mgr)->GetHP(), 0.f,
                             1.f, CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), false),
              NStateManagerLogicDefaults::default_damage_filter(),
              NStateManagerLogicDefaults::default_knockback_dir(),
              rstl::optional_object< CVector3f >(), true);
        }
      }
      if (actor->GetLastTouchedObject() == gameLogic.GetPlayer()->GetUniqueId() &&
          mCurDamageRemTime <= 0.f) {
        gameLogic.ApplyDamage(mgr, GetUniqueId(), gameLogic.GetPlayer()->GetUniqueId(),
                              GetUniqueId(), x1308_,
                              NStateManagerLogicDefaults::default_damage_filter(),
                              NStateManagerLogicDefaults::default_knockback_dir(),
                              rstl::optional_object< CVector3f >(), true);
        mCurDamageRemTime = mDamageWaitTime;
      }
    }
    break;
  case kSM_SuspendedMove:
    if (mBodyCollision.get()) {
      mBodyCollision->ProcessAIUpdateDisabled(mgr);
    }
    if (mTailCollision.get()) {
      mTailCollision->ProcessAIUpdateDisabled(mgr);
    }
    break;
  }
}

void CRidleyMP1::SetupCollisionManagers(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  const CAnimDataMP1& animData = *GetModelData()->GetAnimationData();
  joints.reserve(rstl::max_val(4u, 10u));
  for (int i = 0; i < 4; ++i) {
    const STailJoint& joint = skTailJointList[i];
    const float radius = joint.mRadius;
    joints.push_back(SJointCollisionDescriptionMP1::OBBAutoSizeCollision(
        animData.GetLocatorSegId(rstl::string_l(joint.mFrom)),
        animData.GetLocatorSegId(rstl::string_l(joint.mTo)), CVector3f(radius, radius, radius),
        SJointCollisionDescriptionMP1::kOT_One,
        rstl::string_l(" - Collision Actor ") + rstl::string_l(joint.mFrom), skCollisionActorMass));
  }
  mTailCollision.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, false));
  joints.clear();
  for (int i = 0; i < 10; ++i) {
    const SSphereJoint& joint = skSphereJointList[i];
    const float radius = joint.mRadius;
    joints.push_back(SJointCollisionDescriptionMP1::SphereCollision(
        animData.GetLocatorSegId(rstl::string_l(joint.mName)), radius,
        rstl::string_l(" - Collision Actor ") + rstl::string_l(joint.mName), skCollisionActorMass));
  }
  mBodyCollision.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, false));
  mHeadId = mBodyCollision->GetCollisionDescFromIndex(3).mActorId;
  mBreastPlateId = mBodyCollision->GetCollisionDescFromIndex(2).mActorId;
  SetStage2Vulnerability(mgr);
  CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
  CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
  const CMaterialListMP1 removed(kMT_Solid, kMT_CollisionActor, kMT_AIPassthrough, kMT_Player,
                                 kMT_Platform);
  include.Remove(removed);
  exclude.Add(removed);
  SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(include, exclude));
  AddMaterial(kMT_ProjectilePassthrough, mgr);
}

CColor4f CRidleyMP1::GetRedDamageColor(uint stage) const {
  return stage == 2 ? skRedDamageColorStage2 : skRedDamageColorStage3;
}

CColor4f CRidleyMP1::GetYellowDamageColor() const { return skYellowDamageColor; }

int CRidleyMP1::GetCinematicBombingRunRandomSeed() const { return skCinematicBombingRunRandomSeed; }

float CRidleyMP1::GetBeamSphereCastRadius() const { return skBeamSphereCastRadius; }

CParticleGen* CRidleyMP1::GetWingElectricGenAnyInstance() const {
  if (mElectric.size() != 0) {
    return mElectric[0].get();
  }
  return mElectric2[0].get();
}

void CRidleyMP1::ActivateWingElectricity(float duration, bool spread) {
  if (mElectric.size() != 0) {
    for (auto& electric : mElectric) {
      electric->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
  } else {
    for (auto& electric : mElectric2) {
      electric->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
  }
  for (int& frames : x14b4_) {
    frames = 0;
  }
  x1054_14_ = spread;
  x149c_ = spread ? 2.f * duration : duration;
  if (!x14a0_.IsValid()) {
    NMP1AudioUtils::C3DEmitterParmData parms(500.f, 0.1f, 1, 127, 63);
    parms.mTransform = GetAudioEmitterTransform();
    parms.mVelocity = CVector3f(0.f, 0.f, 0.f);
    parms.mSfxId = mData.x5d8_;
    parms.mAreaAssetId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
    parms.mEntityId = GetOwnerGOC()->GetEntityUniqueId();
    x14a0_ = NMP1AudioUtils::CSfxManager::AddEmitter(parms, true, true, 0x7f, 0);
  }
}

void CRidleyMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                 EUserEventType type, float dt) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  switch (type) {
  case kUE_Projectile: {
    if (mAiStage != 2 || !gameLogic.CanCreateProjectile(GetUniqueId(), kWT_AI, 9)) {
      return;
    }
    const float x = Area()->Random().RangeF(-1.f, 1.f);
    const float angle = atan2f(Area()->Random().RangeF(-1.f, 1.f), x);
    CTransform4f xf =
        GetLctrTransform(mBreastPlateSegId) * CTransform4f::RotateX(CRelAngle::FromDegrees(90.f));
    if (!x1054_27_) {
      xf = xf * CTransform4f::RotateZ(CRelAngle::FromRadians(angle));
    }
    const CVector3f offset(-0.f, 1.f, 1.f);
    xf.SetTranslation(xf * offset);
    const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
        true, mgr, x1054_27_ ? x1258_.Token() : x1210_.Token(), kWT_AI, xf, kMT_Character,
        x1210_.GetDamage(), GetUniqueId(), GetAreaId(), gameLogic.GetPlayer()->GetUniqueId(),
        CWeaponMP1::kPA_None, false, CVector3f(1.f, 1.f, 1.f),
        rstl::optional_object< TLockedToken< CGenDescription > >(),
        rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
        CObjectId::Invalid(), false, 1.f);
    if (CEnergyProjectileMP1* const projectile =
            TCastToPtr< CEnergyProjectileMP1 >(gameLogic.ObjectById(id))) {
      projectile->SetCameraShakeData(mData.x170_);
      projectile->SetMinHomingDistance(20.f);
      x1054_27_ = false;
    }
    return;
  }
  case kUE_EggLay: {
    if (!x1054_8_) {
      if (mAiStage == 3) {
        x1054_0_ = false;
      }
      return;
    }
    if (!x12a0_.Token().TryToCache() || !gameLogic.CanCreateProjectile(GetUniqueId(), kWT_AI, 8)) {
      return;
    }
    CRandom16* random = &Area()->Random();
    if (x1054_15_) {
      // The first bombs are part of a cinematic and always fall the same.
      if (!x14f4_.valid()) {
        x14f4_.emplace(GetCinematicBombingRunRandomSeed());
      }
      random = &*x14f4_;
    }
    const float x = random->RangeF(-1.f, 1.f);
    const float z = random->RangeF(-1.f, 1.f);
    const CVector3f offset(-x, z, 1.f);
    const CVector3f position = GetLctrTransform(mBreastPlateSegId) * offset;
    CTransform4f xf = CTransform4f::LookAt(
        position, gameLogic.GetPlayer()->GetTranslation() + CVector3f(-(10.f * x), 0.f, 10.f * z),
        CVector3f::skUpVector, 1.9073486e-06f);
    xf.SetTranslation(position);
    const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
        true, mgr, x12a0_.Token(), kWT_AI, xf, kMT_Character, x12a0_.GetDamage(), GetUniqueId(),
        GetAreaId(), kInvalidUniqueId, CWeaponMP1::kPA_None, false, CVector3f(1.f, 1.f, 1.f),
        rstl::optional_object< TLockedToken< CGenDescription > >(),
        rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
        CObjectId::Invalid(), false, 1.f);
    if (CEnergyProjectileMP1* const projectile =
            TCastToPtr< CEnergyProjectileMP1 >(gameLogic.ObjectById(id))) {
      projectile->SetCameraShakeData(mData.x2c0_);
    }
    return;
  }
  case kUE_DamageOn:
    if (!x14d0_) {
      switch (mAiStage) {
      case 2:
        x1054_20_ = false;
        break;
      case 3:
        SetStage3ThroatVulnerability(mgr);
        break;
      }
    }
    break;
  case kUE_DamageOff:
    if (!x14d0_) {
      switch (mAiStage) {
      case 2:
        if (x1054_23_) {
          x1054_20_ = true;
        }
        break;
      case 3:
        SetStage3Immunity(mgr);
        break;
      }
    }
    break;
  case kUE_Landing:
    SetVelocityWR(mgr, CVector3f::skDownVector);
    x10c0_ = CVector3f(0.f, 0.f, 0.f);
    x10cc_ = CVector3f(0.f, 0.f, 0.f);
    break;
  case kUE_FadeOut:
    x14e0_0_ = true;
    return;
  case kUE_ScreenShake:
    mVerticalMovement = false;
    if (gameLogic.GetPlayer()->GetTranslation().GetY() - x1058_.GetTranslation().GetY() < 1.f &&
        (gameLogic.GetPlayer()->GetTranslation() - GetTranslation()).Magnitude() < mData.x520_) {
      gameLogic.ApplyDamage(mgr, GetUniqueId(), gameLogic.GetPlayer()->GetUniqueId(), GetUniqueId(),
                            mData.x3e0_, NStateManagerLogicDefaults::default_damage_filter(),
                            NStateManagerLogicDefaults::default_knockback_dir(),
                            rstl::optional_object< CVector3f >(), true);
    }
    break;
  case kUE_BeginAction:
    if (x1054_9_) {
      if (!x1054_5_) {
        ActivateBeam(mgr);
      }
      if (x1054_7_) {
        x11ec_ = -x1058_.GetColumn(0);
        if (CVector3f::Dot(GetTranslation() - x1058_.GetTranslation(), x11ec_) > 0.f) {
          x11ec_ = -x11ec_;
        }
        x11f8_ = x11ec_;
        x11e0_ = x1058_.GetTranslation() - x1090_ * x11ec_;
        const CVector3f playerDelta =
            gameLogic.GetPlayer()->GetTranslation() - x1058_.GetTranslation();
        x11e0_ += CVector3f::Dot(playerDelta, x1058_.GetColumn(2)) * x1058_.GetColumn(2);
      }
    }
    break;
  case kUE_EndAction:
    if (x1054_5_) {
      DeactivateBeam(mgr, false);
    }
    break;
  case kUE_IkLock:
    x1054_10_ = true;
    break;
  case kUE_IkRelease:
    x1054_10_ = false;
    break;
  case kUE_BreakLockOn:
    if (IsAlive() && x1054_31_) {
      gameLogic.GetPlayer()->TryToBreakOrbit(GetUniqueId(), CPlayerMP1::EOrbitBrokenType(8), mgr);
    }
    return;
  case kUE_EventStart: {
    mDamageDur = mData.x58c_;
    mMakingBigStrike = mDamageDur > 0.f;
    x1308_ = mData.x55c_;
    // Which wing strikes: the small finger of that hand reaches farther.
    const SJointCollisionDescriptionMP1& finger =
        mBodyCollision->GetCollisionDescFromIndex(*node.GetLocatorName_cstr() == 'L' ? 8 : 9);
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(gameLogic.ObjectById(finger.mActorId))) {
      actor->SetExtendedTouchBounds(CVector3f(7.f, 7.f, 7.f));
    }
    break;
  }
  case kUE_SoundPlay:
    if (!x1054_9_) {
      NMP1AudioUtils::C3DEmitterParmData parms(1000.f, 0.1f, 1, 127, 63);
      parms.mTransform = GetAudioEmitterTransform();
      parms.mVelocity = CVector3f(0.f, 0.f, 0.f);
      parms.mSfxId = mData.x3d0_;
      parms.mAreaAssetId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
      parms.mEntityId = GetOwnerGOC()->GetEntityUniqueId();
      x1358_ = NMP1AudioUtils::CSfxManager::AddEmitter(parms, true, false, 0xff, 0);
    }
    break;
  }
  CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
}

const CDamageVulnerabilityMP1* CRidleyMP1::GetDamageVulnerability() const {
  return &CDamageVulnerabilityMP1::sImmuneVulnerability;
}

CAABox CRidleyMP1::GetSortingBounds(const CStateManager& mgr) const { return GetBoundingBox(); }

void CRidleyMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  CPatternedMP1::AddToRenderer(frustum, mgr);
  if (mElectric.size() != 0) {
    for (const auto& electric : mElectric) {
      const CAABoxOptional bounds = electric->GetBounds();
      if (!frustum.HasPlanes() || (bounds.valid() && frustum.BoxInFrustumPlanes(*bounds))) {
        GameLogicMP1(mgr).AddParticleGen(*electric, 0.f);
      }
    }
  } else {
    for (const auto& electric : mElectric2) {
      const CAABoxOptional bounds = electric->GetBounds();
      if (!frustum.HasPlanes() || (bounds.valid() && frustum.BoxInFrustumPlanes(*bounds))) {
        GameLogicMP1(mgr).AddParticleGen(*electric, 0.f);
      }
    }
  }
  if (mShadow.get() != nullptr) {
    mShadow->AddToRenderer(mgr);
  }
}

static inline uint GetWingMaterials() {
  static const uint sHash = NMaterialInstance::generate_material_set_hash(rstl::string_l("Ridley_Wings_MSet"));
  return sHash;
}

static inline NMaterialInstance::CVariableBindingKey GetIncandescenceKey() {
  static const NMaterialInstance::CVariableBindingKey sKey =
      NMaterialInstance::CVariableBindingKey::Generate(GetWingMaterials(), CFourCC('ICNI'));
  return sKey;
}

static inline NMaterialInstance::CVariableBindingKey GetDissolveKey() {
  static const NMaterialInstance::CVariableBindingKey sKey =
      NMaterialInstance::CVariableBindingKey::Generate(GetWingMaterials(), CFourCC('IMEP'));
  return sKey;
}

void CRidleyMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  const CPlayerStateMP1::EPlayerVisorMP1 visor =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr);
  bool shadow = false;
  if (mShadowEnabled) {
    const float height = GetTranslation().GetY() - x1058_.GetTranslation().GetY();
    const float above = height <= 0.f ? 0.f : height;
    x1378_ = 1.f + CMath::Clamp(0.f, 0.05f * (above - 20.f), 1.f);
    const CAABox& bounds = GetRenderBoundsCached();
    const CVector3f size = bounds.GetMaxPoint() - bounds.GetMinPoint();
    const CVector3f grow = 0.5f * (x1378_ * size - size);
    const CAABox box(bounds.GetMinPoint() - grow, bounds.GetMaxPoint() + grow);
    if (visor == CPlayerStateMP1::kPV_Combat || visor == CPlayerStateMP1::kPV_Scan) {
      if (x1098_.DoBoundsOverlap(box) && above > -10.f) {
        mShadow->CalculateProjectionInfo(mgr, *GetOwnerGOC(), *GetModelData(), GetTransform(),
                                         EShadowProjectorMeshes(x14e0_1_), x1378_,
                                         mData.mShadowOpacity);
        shadow = true;
      }
    }
  }
  if (!shadow) {
    mShadow->MakeInvalid();
  }
  // With the shadow on the ground it's drawn from anywhere.
  static const CFrustumPlanes sNoFrustum;
  CPatternedMP1::PreRender(mgr, shadow ? sNoFrustum : frustum);
  mHeadTracking.PreRender(mgr, *AnimationData(), GetTransform(), GetModelData()->GetScale(),
                          *GetBodyCtrl());
  SetModelFlags(
      GetModelFlags().DrawUnsortedOnly(visor == CPlayerStateMP1::kPV_Thermal && x14e0_1_));
  SetModelFlags(GetModelFlags().WithStencilWrite(1, 1));
  if (CSkinnedModelSceneNodeProxyMP1* const model =
          GetModelData()->PickAnimatedModelProxy(CModelDataMP1::GetRenderingModel(mgr))) {
    model->AddMaterialVariableData(NMaterialInstance::CVariableData(GetIncandescenceKey(), x14d8_));
    model->AddMaterialVariableData(NMaterialInstance::CVariableData(
        GetDissolveKey(), mData.mWingDisintegration.EvaluateAt(x14dc_, nullptr)));
  }
  if (CMaterialVariableDriverMP1GOC* const driver = const_cast< CMaterialVariableDriverMP1GOC* >(
          CMaterialVariableDriverMP1GOC::CastToConstPtr(
              mgr.GetObjectManager().GetComponentById(mBodyDamageReactionDriverId)))) {
    driver->CMaterialVariableDriverMP1GOC::ApplyFloat(mgr, mAiStage != 2 ? 1.f : 0.f);
  }
}

void CRidleyMP1::Render(const CStateManager& mgr) const {
  CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
  if (x1054_1_) {
    const CTransform4f xf = GetLctrTransform(mBreastPlateSegId);
    CModelFlagsMPT flags = GetModelFlags();
    if (x10f8_ > 0.f) {
      const CColor4f color =
          CColor4f::Lerp(skNoDamageColor, mDamageColor, x10f8_ / skDamageHitTime);
      flags = flags.WithColorAdd(color).WithOtherFlags(CModelFlagsMPT::TFlags(0x4000));
    }
    mBreastPlateArmorModel.Render(state, mgr, xf, flags, nullptr);
  } else if (x1054_0_) {
    const CTransform4f xf = GetLctrTransform(mBreastPlateSegId);
    CModelFlagsMPT flags = GetModelFlags();
    if (x10f4_ > 0.f) {
      const CColor4f color =
          CColor4f::Lerp(skNoDamageColor, mDamageColor, x10f4_ / skDamageHitTime);
      flags = flags.WithColorAdd(color).WithOtherFlags(CModelFlagsMPT::TFlags(0x4000));
    }
    mBreastPlateModel.Render(state, mgr, xf, flags, nullptr);
  }
  CPatternedMP1::Render(mgr);
}

void CRidleyMP1::SetStage2Vulnerability(CStateManager& mgr) const {
  for (uint i = 0; i < mTailCollision->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mTailCollision->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneVulnerability);
      actor->HealthInfo(mgr)->SetHP(1000.f);
      actor->SetMaterialFilter(
          mgr, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Player, kMT_Platform)));
      actor->SetWeaponCollisionResponseType(kWCR_EnemyNormal);
    }
  }
  const CMaterialListMP1& tailMaterials = CMaterialListMP1(kMT_AIJoint);
  mTailCollision->AddMaterialList(mgr, tailMaterials);
  for (uint i = 0; i < mBodyCollision->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mBodyCollision->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->SetDamageVulnerability(skNoRadiusDamageVulnerability);
      actor->HealthInfo(mgr)->SetHP(1000.f);
      actor->SetMaterialFilter(
          mgr, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Player, kMT_Platform)));
      actor->SetWeaponCollisionResponseType(kWCR_EnemyNormal);
    }
  }
  const CMaterialListMP1& bodyMaterials = CMaterialListMP1(kMT_AIJoint);
  mBodyCollision->AddMaterialList(mgr, bodyMaterials);
}

void CRidleyMP1::SetStage3ThroatVulnerability(CStateManager& mgr) {
  for (uint i = 0; i < mBodyCollision->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mBodyCollision->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->SetDamageVulnerability(i == 3 ? skMouthDamageVulnerability
                                           : CDamageVulnerabilityMP1::sImmuneVulnerability);
      actor->HealthInfo(mgr)->SetHP(1000.f);
    }
  }
  x1054_13_ = true;
  x1054_3_ = false;
}

void CRidleyMP1::SetStage3BreastVulnerability(CStateManager& mgr) {
  for (uint i = 0; i < mBodyCollision->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mBodyCollision->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->SetDamageVulnerability(i == 2 ? skNoRadiusDamageVulnerability
                                           : CDamageVulnerabilityMP1::sImmuneVulnerability);
      actor->HealthInfo(mgr)->SetHP(1000.f);
    }
  }
  x1054_13_ = false;
  x1054_3_ = true;
}

void CRidleyMP1::SetStage3Immunity(CStateManager& mgr) {
  for (uint i = 0; i < mBodyCollision->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mBodyCollision->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneVulnerability);
      actor->HealthInfo(mgr)->SetHP(1000.f);
    }
  }
  x1054_13_ = false;
  x1054_3_ = false;
}

void CRidleyMP1::ScaleCollisionSpheres(CStateManager& mgr, float scale) const {
  for (uint i = 0; i < mBodyCollision->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mBodyCollision->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->SetSphereRadius(scale * actor->GetSphereRadius());
    }
  }
}

CVector3f CRidleyMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (mAiStage == 3 && !mShotAt) {
    return GetLctrTransform(mHeadSegId).GetTranslation();
  }
  return GetLctrTransform(mBreastPlateSegId).GetTranslation();
}

void CRidleyMP1::RandomSpeedUp(CStateManager& mgr) {
  if (!x1054_0_) {
    mSpeed = 1.2f;
  }
}

void CRidleyMP1::RandomSlowDown() const {}

void CRidleyMP1::ConstrainToHenge(CStateManager& mgr, float dt) {
  if (mAiStage == 3 && !mVerticalMovement) {
    SetTranslation(CVector3f(GetTranslation().GetX(), x1058_.GetTranslation().GetY(),
                             GetTranslation().GetZ()));
    CVector3f delta = GetTranslation() - x1058_.GetTranslation();
    const float mag = delta.Magnitude();
    delta *= 1.f / mag;
    float dot = CVector3f::Dot(x1058_.GetColumn(2), delta);
    dot = CMath::Clamp(-1.f, dot, 0.f);
    const float extension = -6.f * dot;
    if (mag > x1088_ + extension) {
      if (CVector3f::Dot(GetVelocityWR(mgr), delta) > 0.f) {
        Stop(mgr);
      }
      MoveInOneFrameWR(mgr, GetTranslation() - delta, dt);
    }
  }
}

void CRidleyMP1::ActivateBeam(CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  if (mPlasmaProjectile == kInvalidUniqueId) {
    mPlasmaProjectile = CPlasmaProjectileMP1GOC::CreatePlasmaProjectileGameObject(
        mgr, x1140_.Token(), rstl::string_l(""), kWT_AI, mData.mBeamInfo, CTransform4f::skIdentity,
        kMT_Character, x1140_.GetDamage(), GetUniqueId(), GetOwnerGOC()->EntityGOC()->GetAreaId(),
        CWeaponAssetInfoMP1(CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                            CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                            CObjectId::Invalid(), CObjectId::Invalid()),
        CObjectId(mData.x654_), CGuid::skInvalidGuidBase, false, CWeaponMP1::kPA_KeepInCinematic,
        NPlasmaProjectileMP1::ERenderMotionBlurWithBeamOverride(0));
  }
  if (CPlasmaProjectileMP1* const projectile =
          static_cast< CPlasmaProjectileMP1* >(gameLogic.ObjectById(mPlasmaProjectile))) {
    projectile->Fire(GetLctrTransform(mMouthSegId), mgr, false);
    x1054_5_ = true;
    if (!mBeamSoundHandle.IsValid() && mBeamSound.valid()) {
      NAudioManager::SSoundParameters parms;
      parms.mRoutingMode = NAudioManager::ERoutingMode(4);
      parms.mAreaAssetId = GetArea()->GetAssetId();
      parms.mTransform = GetLctrTransform(skMouthSegName);
      mBeamSoundHandle = (*mBeamSound)->Play(parms);
    }
  }
}

void CRidleyMP1::UpdateBeam(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  CPlasmaProjectileMP1* const projectile =
      static_cast< CPlasmaProjectileMP1* >(gameLogic.ObjectById(mPlasmaProjectile));
  if (!projectile) {
    return;
  }
  if (!projectile->GetActive()) {
    x14fc_.clear();
    x1530_ = false;
    return;
  }
  const CTransform4f mouthXf = GetLctrTransform(mMouthSegId);
  CVector3f soundPos;
  if (mAiStage == 3) {
    if (!x1530_ && x14fc_.valid()) {
      // The beam swept over the player since the last frame: make it hit.
      const CVector3f delta = gameLogic.GetPlayer()->GetTranslation() - mouthXf.GetTranslation();
      const float cross = delta.GetX() * mouthXf.GetColumn(2).GetZ() - delta.GetZ() * mouthXf.GetColumn(2).GetX();
      const float side = cross >= 0.f ? 1.f : -1.f;
      const CVector3f lastDelta = gameLogic.GetPlayer()->GetTranslation() - x14fc_->GetTranslation();
      const float lastCross =
          lastDelta.GetX() * x14fc_->GetColumn(2).GetZ() - lastDelta.GetZ() * x14fc_->GetColumn(2).GetX();
      const float lastSide = lastCross >= 0.f ? 1.f : -1.f;
      if (side != lastSide) {
        projectile->SetSphereCastData(CBeamProjectileMP1::SSphereCastData{
            CIncludeCollisionFilter(CCollisionFilterList(6)), skBeamSphereCastRadius});
      }
    }
    projectile->UpdateFx(mouthXf, dt, mgr);
    x14fc_ = mouthXf;
    x1530_ = gameLogic.GetPlayer()->WasDamaged();
    soundPos = projectile->RS14_GetClosestPositionToCamera(mgr);
  } else {
    projectile->UpdateFx(CTransform4f::LookAt(mouthXf.GetTranslation(), x11e0_,
                                              CVector3f::skUpVector, 1.9073486e-06f),
                         dt, mgr);
    const CVector3f side = CVector3f::Cross(x11ec_, CVector3f::skUpVector);
    const CVector3f target =
        gameLogic.GetPlayer()->GetTranslation() + CVector3f::skUpVector - x11e0_;
    const float speed = CVector3f::Dot(side, target) > 0.f ? -x120c_ : x120c_;
    const CQuaternion rotation = CQuaternion::YawRotation(CRelAngle::FromDegrees(speed * dt));
    const CVector3f direction = rotation.Transform(x11ec_);
    const float dot = CVector3f::Dot(x11f8_, direction);
    if (dot > 0.5f || dot > CVector3f::Dot(x11f8_, x11ec_)) {
      x11ec_ = direction;
    }
    soundPos = projectile->RS14_GetPercentagePositionFromOrigin(mData.mBeamSoundPosition);
  }
  if (mBeamSoundHandle.IsValid()) {
    const CTransform4f xf = CTransform4f::Translate(soundPos);
    mBeamSoundHandle.SetTransformAndFrameDelta(
        xf, xf.GetTranslation() - mBeamSoundHandle.GetTransform().GetTranslation(), dt);
  }
}

void CRidleyMP1::DeactivateBeam(CStateManager& mgr, bool reset) {
  if (CPlasmaProjectileMP1* const projectile =
          static_cast< CPlasmaProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mPlasmaProjectile))) {
    projectile->ResetBeam(mgr, reset);
  }
  if (mBeamSoundHandle.IsValid()) {
    mBeamSoundHandle.Stop();
    mBeamSoundHandle.SetNull();
  }
  x1054_5_ = false;
}

void CRidleyMP1::UpdateWingElectricity(CStateManager& mgr, float dt) {
  CParticleGen* const first = GetWingElectricGenAnyInstance();
  if (first == nullptr) {
    if (x14a0_.IsValid()) {
      x14a0_.Stop();
      x14a0_.SetNull();
    }
  } else {
    if (mElectric.size() != 0) {
      for (auto& electric : mElectric) {
        electric->MPT_SetGlobalOrientation(GetTransform().GetRotation());
        electric->MPT_SetGlobalTranslation(GetTranslation());
        electric->MPT_SetGlobalScale(GetModelData()->GetScale());
      }
    } else {
      for (auto& electric : mElectric2) {
        electric->SetExternalRotation(CQuaternion::FromMatrix(GetTransform().GetRotation()));
        electric->SetExternalTranslation(GetTranslation());
        electric->SetExternalScale(GetModelData()->GetScale());
      }
    }
    bool stopSound = true;
    if (first->GetParticleEmission()) {
      x149c_ -= dt;
      if (x149c_ <= 0.f) {
        if (mElectric.size() != 0) {
          for (auto& electric : mElectric) {
            electric->SetParticleEmission(false, CParticleGen::kR_Yes);
          }
        } else {
          for (auto& electric : mElectric2) {
            electric->SetParticleEmission(false, CParticleGen::kR_Yes);
          }
        }
      } else {
        stopSound = false;
        const CAnimDataMP1& animData = *ModelData()->AnimationData();
        const CVector3f start = animData.GetLocatorTransform(mBreastPlateSegId).GetTranslation();
        for (int i = 0; i < 3; ++i) {
          if (x14b4_[i] == 0) {
            const int count = mWingBoneIds.size();
            const int max = x1054_14_ ? count - 1 : count - 7;
            const int min = x1054_14_ ? count - 13 : 0;
            x14a4_[i] = mWingBoneIds[Area()->Random().RangeI(min, max)];
            x14b4_[i] = Area()->Random().RangeI(10, 20);
          } else {
            --x14b4_[i];
          }
          const CVector3f end = animData.GetLocatorTransform(x14a4_[i]).GetTranslation();
          if (mElectric.size() != 0) {
            mElectric[i]->SetStartLocation(start);
            mElectric[i]->SetEndLocation(end);
            mElectric[i]->ForceParticleCreation(1, true);
          } else {
            mElectric2[i]->SetStartLocation(start);
            mElectric2[i]->SetEndLocation(end);
            mElectric2[i]->ForceParticleCreation(1, true);
          }
        }
      }
    }
    if (stopSound && x14a0_.IsValid()) {
      x14a0_.Stop();
      x14a0_.SetNull();
    }
    if (mElectric.size() != 0) {
      for (auto& electric : mElectric) {
        electric->Update(dt, NParticle::TUpdateFlags(1));
      }
    } else {
      for (auto& electric : mElectric2) {
        electric->Update(dt, NParticle::TUpdateFlags(1));
      }
    }
  }
  if (x14a0_.IsValid()) {
    x14a0_.SetTransform(GetAudioEmitterTransform());
  }
}

void CRidleyMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  UpdateFlight(mgr, dt);
  CPatternedMP1::Think(dt, mgr);
  ConstrainToHenge(mgr, dt);
  mBodyCollision->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  mTailCollision->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  x10f4_ = CMath::FastMax(0.f, x10f4_ - dt);
  float damage = 0.f;
  if (x10f8_ > 0.f) {
    x10f8_ = CMath::FastMax(0.f, x10f8_ - dt);
    damage = x10f8_ / skDamageHitTime;
    mColor = CColor4f::Lerp(skNoDamageColor, mDamageColor, damage);
  }
  x1374_ = CMath::FastMax(0.f, x1374_ - dt);
  x14d8_ = x1374_ > 0.f ? x14d4_.RangeF(0.f, 1.f) : 1.f - damage;
  UpdateBeam(mgr, dt);
  UpdateWingElectricity(mgr, dt);
  mHeadTracking.Update(dt);
  UpdateWingDisintegration(dt);
}

void CRidleyMP1::UpdateFlight(CStateManager& mgr, float dt) {
  if (IsAlive()) {
    if (x10c0_.IsNormalizable()) {
      const float mag = x10c0_.Magnitude();
      const CVector3f direction = (1.f / mag) * x10c0_;
      float damping = skDragFactor;
      if (x10cc_.MagSquared() == 0.f) {
        damping = 3.f * skDragFactor;
      }
      const float decay = CMath::Clamp(0.f, dt * (damping * mag), 0.5f);
      x10c0_ = (mag - decay * mag) * direction;
      ApplyImpulseWR(mgr, GetMass(mgr) * x10c0_, CAxisAngle::ZeroRotation());
    }
  } else {
    x10c0_ = CVector3f(0.f, 0.f, 0.f);
  }
  x10cc_ = CVector3f(0.f, 0.f, 0.f);
}

void CRidleyMP1::Fly(const CVector3f& direction, float speed, float dt) {
  x10cc_ = (speed * (skDragFactor * speed)) * direction;
  x10c0_ += dt * x10cc_;
  if (x10c0_.IsNormalizable() && x10c0_.Magnitude() > speed) {
    x10c0_ = speed * x10c0_.AsNormalized();
  }
}

void CRidleyMP1::FacePlayer(CStateManager& mgr, float dt) const {
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  if (delta.IsNormalizable()) {
    BodyCtrl()->FaceDirection(mgr, delta.AsNormalized(), dt);
  }
}

void CRidleyMP1::PushPlayer(CStateManager& mgr) const {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f delta = player.GetTranslation() - GetTranslation();
  const CVector3f horizontal(delta.GetX(), 0.f, delta.GetZ());
  if (horizontal.IsNormalizable() && delta.Magnitude() < 8.f) {
    const float impulse = player.GetMass(mgr) * (8.f - delta.Magnitude());
    player.ApplyImpulseWR(mgr, impulse * horizontal.AsNormalized(), CAxisAngle::ZeroRotation());
  }
}

void CRidleyMP1::ChooseStage2Attack(CStateManager& mgr) {
  const SRidleyAttack& attack = skStage2Attacks[x135c_][x1360_];
  x10d8_ = Area()->Random().RangeF(0.f, 100.f) <= attack.mProbability ? attack.mPrimary
                                                                      : attack.mAlternate;
  if (x10d8_ == -1) {
    x1360_ = 0;
    const SRidleyAttack& attack = skStage2Attacks[x135c_][0];
    x10d8_ = Area()->Random().RangeF(0.f, 100.f) <= attack.mProbability ? attack.mPrimary
                                                                        : attack.mAlternate;
  }
  ++x1360_;
  x1370_ = 1;
}

void CRidleyMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    ChooseStage2Attack(mgr);
    x1054_11_ = false;
    x1054_18_ = true;
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CRidleyMP1::Taunt(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Taunt, static_cast< FTryCommand >(&CPatternedMP1::TryTaunt), 3);
    FacePlayer(mgr, arg);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CRidleyMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x1054_25_ = false;
    SetTranslation(x1058_ * CVector3f(-0.f, x1094_ - x10b0_, x1090_));
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    x1054_15_ = false;
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CRidleyMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Taunt, static_cast< FTryCommand >(&CPatternedMP1::TryTaunt), 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CRidleyMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x11e0_ = GameLogicMP1(mgr).GetPlayer()->GetTranslation() + CVector3f::skUpVector -
             8.f * -GetTransform().GetColumn(0);
    x11ec_ = -GetTransform().GetColumn(0);
    x11f8_ = x11ec_;
    x1204_ = 0.f;
    x1208_ = 0.f;
    x120c_ = 240.f;
    mAnimState = kAS_Ready;
    x1054_9_ = true;
    --x1370_;
    break;
  case kStateMsg_Update:
    if (x1054_5_) {
      x1208_ = CMath::FastMin(skMaxLaserAcceleration, skLaserAccelerationSpeed * arg + x1208_);
      x1204_ = arg * x1208_ + x1204_;
      x11e0_ += x1204_ * x11ec_;
    } else {
      FacePlayer(mgr, arg);
    }
    TryCommand(mgr, pas::kAS_ProjectileAttack,
               static_cast< FTryCommand >(&CPatternedMP1::TryProjectileAttack), 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    DeactivateBeam(mgr, true);
    x1054_9_ = false;
    break;
  }
}

void CRidleyMP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetStage3ThroatVulnerability(mgr);
    mAnimState = kAS_Ready;
    x1054_9_ = true;
    RandomSpeedUp(mgr);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack,
               static_cast< FTryCommand >(&CPatternedMP1::TryProjectileAttack), x1054_29_);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    DeactivateBeam(mgr, true);
    SetStage3Immunity(mgr);
    x1054_9_ = false;
    x1054_29_ = true;
    RandomSlowDown();
    break;
  }
}

void CRidleyMP1::Flee(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    const CVector3f direction = (GetTranslation() - x1058_.GetTranslation()).AsNormalized();
    CVector3f dest = x1058_.GetTranslation() + (40.f + x1090_) * direction;
    dest.SetY(x1094_ + x1058_.GetTranslation().GetY());
    SetDestPos(dest);
    break;
  }
  case kStateMsg_Update: {
    CVector3f direction = mDestPos - GetTranslation();
    if (direction.IsNormalizable()) {
      direction.Normalize();
      Fly(direction, 50.f, arg);
      BodyCtrl()->FaceDirection(mgr, direction, arg);
    }
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CRidleyMP1::Retreat(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, static_cast< FTryCommand >(&CPatternedMP1::TryDodge), 5);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CRidleyMP1::Lurk(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    if (!x1054_17_) {
      CVector3f delta = GetTranslation() - x1058_.GetTranslation();
      delta.SetY(0.f);
      float angle = CVector3f::GetAngleDiff(x1058_.GetColumn(2), delta);
      if (CVector3f::Dot(delta, -x1058_.GetColumn(0)) < 0.f) {
        angle = -angle;
      }
      for (int i = 0; i < 1; ++i) {
        if (__builtin_fabsf(Area()->Random().RangeF(-1.2566371f, 1.2566371f) - angle) <
            0.39269909f) {
          continue;
        }
        break;
      }
    } else {
      mBodyCollision->SetActive(mgr, true);
      mTailCollision->SetActive(mgr, true);
    }
    x1054_17_ = false;
    const float height = x1094_ - x10b0_;
    const float y = x1090_ * CMath::FastCosR(0.f);
    const float x = x1090_ * CMath::FastSinR(0.f);
    const CVector3f offset(-x, height, y);
    SetDestPos(x1058_ * offset);
    if (x156c_) {
      x156c_ = false;
      SetDestPos(mDestPos + CVector3f(0.f, -0.5f, 0.f));
    }
    const CVector3f forward =
        CVector3f(GetTransform().GetColumn(2).GetX(), 0.f, GetTransform().GetColumn(2).GetZ())
            .AsNormalizedOrZero();
    const CVector3f right = CVector3f::Cross(forward, CVector3f::skUpVector);
    SetTransform(
        CTransform4f::FromColumns(-right, CVector3f::skUpVector, forward, GetTranslation()));
    mShadowEnabled = false;
    x1054_25_ = false;
    break;
  }
  case kStateMsg_Update: {
    const CVector3f delta = mDestPos - GetTranslation();
    if (delta.IsNormalizable()) {
      Fly(delta.AsNormalized(), 50.f, arg);
    }
    FacePlayer(mgr, 10.f * arg);
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CRidleyMP1::Enraged(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mAnimState = kAS_Ready;
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    const CVector3f direction = CVector3f(delta.GetX(), 0.f, delta.GetZ()).AsNormalizedOrZero();
    CVector3f position = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - 20.f * direction;
    position.SetY(x1058_.GetTranslation().GetY());
    const CVector3f right = CVector3f::Cross(direction, CVector3f::skUpVector);
    CExplosionMP1GOC::CreateExplosionGameObject(
        mgr, mLandEffect, *GetOwnerGOC()->EntityGOC()->GetArea(), rstl::string_l(""),
        CTransform4f::FromColumns(-right, CVector3f::skUpVector, direction, position), 0,
        CVector3f(1.f, 1.f, 1.f), skLandEffectColor);
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, static_cast< FTryCommand >(&CPatternedMP1::TryDodge), 4);
    FacePlayer(mgr, arg);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mShadowEnabled = true;
    if (!x1538_.valid()) {
      x1538_ = GetTransform();
    }
    break;
  }
}

void CRidleyMP1::LoopedAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    if (x1054_15_) {
      x1054_16_ = false;
      x11c0_ = GetTranslation();
      x11cc_ = GetTransform().GetColumn(2);
      mReflectedDestPos = GetTranslation();
    } else {
      x1054_16_ =
          CVector3f::Dot(-x1058_.GetColumn(0), GetTranslation() - x1058_.GetTranslation()) < 0.f;
      for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
        if (!IsMP1Connection(mgr, *it, kSS_Attack, kSM_Follow, true)) {
          continue;
        }
        const TUniqueId uid = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
        if (uid == kInvalidUniqueId) {
          continue;
        }
        if (const CScriptWaypointMP1* waypoint =
                TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
          const float side = CVector3f::Dot(-x1058_.GetColumn(0),
                                            waypoint->GetTranslation() - x1058_.GetTranslation());
          if ((x1054_16_ && side > 0.f) || (!x1054_16_ && side <= 0.f)) {
            x11c0_ = waypoint->GetTranslation();
            x11cc_ = waypoint->GetTransform().GetColumn(2);
            mReflectedDestPos = GetTranslation();
            break;
          }
        }
      }
    }
    x11d8_ = 0.f;
    x11dc_ = 800.f;
    x1054_6_ = false;
    x1054_7_ = true;
    x120c_ = 120.f;
    x1054_8_ = true;
    x136c_ = skBombingRuns[x135c_].mStep;
    x12ec_ = GetModelData()->GetScale().GetX();
    ScaleCollisionSpheres(mgr, 2.f);
    break;
  case kStateMsg_Update: {
    const CVector3f delta = GetTranslation() - x1058_.GetTranslation();
    const float distance = delta.Magnitude();
    const float t = CMath::Clamp(0.f, distance - skMinPerspDist, 250.f) / 250.f;
    float scale = 1.f - 0.7f * ((3.f - 2.f * t) * (t * t));
    scale = CMath::Clamp(skMinPerspScale, scale, 1.f);
    const float inverseScale = 1.f / scale;
    const float modelScale = x12ec_ * scale;
    ModelData()->SetEntityScale(CScale3f(modelScale, modelScale, modelScale),
                                *GetOwnerGOC()->EntityGOC());
    mMoveScale = CVector3f(inverseScale, inverseScale, inverseScale);
    mBreastPlateArmorModel.SetScale(CVector3f(modelScale, modelScale, modelScale));
    if (mStateMachineState.GetTime() > 1.f && skBombingRuns[x135c_].mBeam != 0) {
      x1054_9_ = true;
    }
    if (x1054_9_ && x1054_5_) {
      x11e0_ += (skLaserMoveRate * arg) * x11ec_;
    }
    if (x1054_8_ && x1358_.IsValid()) {
      x1358_.SetTransform(GetAudioEmitterTransform());
    }
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
      return;
    }
    if (!x1054_6_) {
      CVector3f direction = x11c0_ - GetTranslation();
      const float distance = direction.Magnitude();
      if (distance > 2.f && CVector3f::Dot(direction, x11c0_ - mReflectedDestPos) > 0.f) {
        direction *= 1.f / distance;
        x11d8_ += CMath::Clamp(-100.f * arg, x11dc_ - x11d8_, 100.f * arg);
        Fly(direction, x11d8_, arg);
        const float turnRate = CMath::Clamp(1.f, 10.f / distance, 10.f);
        BodyCtrl()->FaceDirection(mgr, x11cc_, arg * turnRate);
      } else {
        const pas::EStepDirection baseStep = x1054_15_ ? pas::kSD_Left : pas::kSD_Right;
        pas::EStepDirection step = baseStep;
        switch (x136c_) {
        case 2:
          step = pas::kSD_Forward;
          break;
        case 3:
          step = pas::kSD_Up;
          break;
        }
        const pas::EStepType type = x1054_16_ ? pas::kStep_BreakDodge : pas::kStep_Normal;
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(step, type));
        x1054_6_ = true;
      }
    } else {
      mStateMachineState.SetCodeTrigger();
    }
    break;
  }
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    if (x1054_8_) {
      x1358_.Stop();
      x1358_.SetNull();
    }
    x1054_8_ = false;
    DeactivateBeam(mgr, true);
    x1054_9_ = false;
    if (HasModelData()) {
      ModelData()->SetEntityScale(CScale3f(x12ec_, x12ec_, x12ec_), *GetOwnerGOC()->EntityGOC());
    }
    mBreastPlateArmorModel.SetScale(CVector3f(x12ec_, x12ec_, x12ec_));
    x1054_7_ = false;
    mMoveScale = CVector3f(1.f, 1.f, 1.f);
    SetStage2Vulnerability(mgr);
    ScaleCollisionSpheres(mgr, 0.5f);
    x1054_15_ = false;
    break;
  }
}

void CRidleyMP1::Explode(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x1054_11_ = false;
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_KnockBack, static_cast< FTryCommand >(&CPatternedMP1::TryKnockBack),
               2);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CRidleyMP1::Approach(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    const bool first = mAiStage == 3 && !x1054_24_;
    if (first && x1538_.valid()) {
      SetTransform(*x1538_);
    }
    const CVector3f direction = (GetTranslation() - x1058_.GetTranslation()).AsNormalized();
    CVector3f dest = x1058_.GetTranslation() + x1088_ * direction;
    dest.SetY(x10bc_ + x1058_.GetTranslation().GetY() - 1.f);
    SetDestPos(dest);
    x1054_18_ = false;
    if (first) {
      x1054_24_ = true;
      SendScriptMsgs(kSS_CameraPath, mgr, kSM_None);
    }
    break;
  }
  case kStateMsg_Update: {
    const CVector3f delta = mDestPos - GetTranslation();
    if (delta.IsNormalizable()) {
      Fly(delta.AsNormalized(), 50.f, arg);
    }
    FacePlayer(mgr, arg);
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CRidleyMP1::Land(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - x1058_.GetTranslation();
    delta.SetY(0.f);
    const float distance = CMath::FastMin(5.f + x1088_, delta.Magnitude());
    delta.Normalize();
    SetDestPos(x1058_.GetTranslation() + distance * delta);
    mAnimState = kAS_Ready;
    AddMaterial(kMT_Solid, mgr);
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Remove(kMT_Solid);
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(
                 GetMaterialFilter().GetIncludeList().Union(CMaterialListMP1(kMT_Solid)), exclude));
    if (mAiStage == 3) {
      AddMaterial(kMT_GroundCollider, kMT_Solid, mgr);
    }
    const float duration = mData.x524_;
    mMakingBigStrike = duration > 0.f;
    mDamageDur = duration;
    break;
  }
  case kStateMsg_Update:
    if (IsOnGround()) {
      SetMovementType(mgr, CPhysicsActorMP1::kMT_OnGround);
    }
    TryCommand(mgr, pas::kAS_MeleeAttack,
               static_cast< FTryCommand >(&CPatternedMP1::TryMeleeAttackAlign), 8);
    if (mAnimState == kAS_Repeat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    }
    PushPlayer(mgr);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mMakingBigStrike = false;
    mDamageDur = 0.f;
    x1054_22_ = false;
    x1054_21_ = false;
    if (Area()->Random().RangeF(0.f, 100.f) < 50.f) {
      if (CVector3f::Dot(GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation(),
                         GetTransform().GetColumn(2)) > 0.f) {
        x1054_22_ = true;
      } else {
        x1054_21_ = true;
      }
    }
    break;
  }
}

void CRidleyMP1::JumpBack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mAnimState = kAS_Ready;
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    mVerticalMovement = true;
    SetDestPos(x1058_.GetTranslation() + x1090_ * x1058_.GetColumn(2) +
               CVector3f(-0.f, x1094_, 0.f));
    RemoveMaterial(kMT_Solid, mgr);
    CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
    include.Remove(kMT_Solid);
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(
                 include, GetMaterialFilter().GetExcludeList().Union(CMaterialListMP1(kMT_Solid))));
    x1054_10_ = false;
    const CVector3f delta = mDestPos - GetTranslation();
    const CVector3f& forward = GetTransform().GetColumn(2);
    x12f4_ = CVector2f::GetAngleDiff(CVector2f(forward.GetX(), forward.GetZ()), CVector2f(delta.GetX(), delta.GetZ()));
    if (CVector3f::Dot(-GetTransform().GetColumn(0), delta) > 0.f) {
      x12f4_ = -x12f4_;
    }
    x12f0_ = 0.f;
    break;
  }
  case kStateMsg_Update:
    if (GetTranslation().GetY() > x1058_.GetTranslation().GetY() + 0.05f) {
      SetMovementType(mgr, CPhysicsActorMP1::kMT_Stepped);
    }
    TryCommand(mgr, pas::kAS_Generate, static_cast< FTryCommand >(&CPatternedMP1::TryGenerate), 4);
    switch (mAnimState) {
    case kAS_Repeat:
      BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
      if (x12f0_ == 0.f) {
        const CCharAnimTime lock =
            ModelData()->AnimationData()->GetTimeOfUserEvent(kUE_IkLock, CCharAnimTime::Infinity());
        const CCharAnimTime release = ModelData()->AnimationData()->GetTimeOfUserEvent(
            kUE_IkRelease, CCharAnimTime::Infinity());
        if (!(lock == CCharAnimTime::Infinity()) && !(release == CCharAnimTime::Infinity())) {
          x12f0_ = release.GetSeconds() - lock.GetSeconds();
        }
      }
      if (x1054_10_) {
        const CQuaternion rotation =
            CQuaternion::YawRotation(CRelAngle::FromRadians(x12f4_ * arg / x12f0_));
        RotateInOneFrameOR(mgr, rotation, arg);
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CRidleyMP1::Crouch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetConstantForceWR(mgr, GetGravityConstant() * CVector3f::skDownVector);
    if (mAiStage == 3) {
      ChooseStage3Attack(mgr);
    }
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Turn) {
      const CVector3f direction =
          (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized();
      if (CVector3f::Dot(direction, GetTransform().GetColumn(2)) < 0.9f) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f(0.f, 0.f, 0.f), direction, 1.f));
      }
    }
    break;
  case kStateMsg_Deactivate:
    x1054_29_ = false;
    break;
  }
}

void CRidleyMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    --x1370_;
    x1054_23_ = true;
    x1054_27_ = true;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack,
               static_cast< FTryCommand >(&CPatternedMP1::TryProjectileAttack), 2);
    FacePlayer(mgr, arg);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    x1054_20_ = false;
    x1054_23_ = false;
    break;
  }
}

bool CRidleyMP1::CanJumpAttack() const {
  const CVector3f forward = (0.5f * x10b8_) * GetTransform().GetColumn(2);
  const CVector3f target = GetTranslation() + forward;
  const CVector3f delta = target - x1058_.GetTranslation();
  const bool ret = delta.Magnitude() < 0.5f * (x1088_ + x1090_);
  return ret;
}

void CRidleyMP1::ChooseStage3Attack(CStateManager& mgr) {
  const SRidleyAttack* attack = &skStage3Attacks[x135c_][x1360_];
  x10e0_ = Area()->Random().RangeF(0.f, 100.f) <= attack->mProbability ? attack->mPrimary
                                                                       : attack->mAlternate;
  if (x10e0_ == -1) {
    x1360_ = 0;
    attack = &skStage3Attacks[x135c_][0];
    x10e0_ = Area()->Random().RangeF(0.f, 100.f) <= attack->mProbability ? attack->mPrimary
                                                                         : attack->mAlternate;
  }
  CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  const float distance = delta.Magnitude();
  delta *= 1.f / distance;
  const float dot = CVector3f::Dot(delta, GetTransform().GetColumn(2));
  const bool behind = dot < 0.f && distance < mMaxAttackRange;
  bool chosen = true;
  if (behind) {
    x10e0_ = 3;
  }
  if (dot > 0.f && distance < mMinAttackRange && x10dc_ != 4) {
    x10e0_ = 4;
    chosen = false;
  } else {
    switch (x10e0_) {
    case 2:
    case 7:
      if (dot < 0.5f) {
        x10e0_ = 0;
        chosen = false;
      }
      break;
    case 5:
      if (dot < 0.5f) {
        x10e0_ = 0;
        chosen = false;
      } else if (!CanJumpAttack()) {
        x10e0_ = attack->mAlternate;
      }
      break;
    case 6:
      if (dot < 0.f) {
        x10e0_ = 0;
        chosen = false;
      }
      break;
    }
  }
  if (chosen && !behind) {
    ++x1360_;
  }
  x10dc_ = x10e0_;
}

void CRidleyMP1::FadeOut(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    for (uint i = 0; i < 24; ++i) {
      ModelData()->AnimationData()->SetEffectState(skWingEffects[i], false, mgr);
    }
    if (!x1054_24_) {
      x1054_24_ = true;
    }
    x1140_.SetDamage(mData.x5e8_);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_KnockBack, static_cast< FTryCommand >(&CPatternedMP1::TryKnockBack),
               5);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    x1368_ = 0.6667f * mData.x38_;
    x135c_ = 0;
    x1360_ = 0;
    if (x14e4_ != CObjectId::Invalid()) {
      CAnimDataMP1* const animData = AnimationData();
      animData->EnableSkinnedModel(x14e4_);
      animData->SetXRayModel(x14e4_);
      animData->SetInfraModel(x14e4_);
    }
    break;
  }
}

bool CRidleyMP1::ShouldStrafe(CStateManager& mgr, float arg) { return x1054_21_; }

bool CRidleyMP1::ShouldDoubleSnap(CStateManager& mgr, float arg) { return x1054_22_; }

void CRidleyMP1::DoubleSnap(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mAnimState = kAS_Ready;
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    x1304_ = delta.Magnitude() < 0.66f * mMinAttackRange ? 2 : 7;
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack,
               static_cast< FTryCommand >(&CPatternedMP1::TryMeleeAttack), x1304_);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mMakingBigStrike = false;
    mDamageDur = 0.f;
    x1308_ = GetContactDamage();
    for (int i = 8; i < 10; ++i) {
      if (CCollisionActorMP1* const actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(
                  mBodyCollision->GetCollisionDescFromIndex(i).mActorId))) {
        actor->SetExtendedTouchBounds(CVector3f(0.f, 0.f, 0.f));
      }
    }
    break;
  }
}

void CRidleyMP1::Jump(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mAnimState = kAS_Ready;
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    if (delta.Magnitude() > x10b8_) {
      x1300_ = 5;
    } else {
      x1300_ = 4;
    }
    const float duration = mData.x558_;
    mMakingBigStrike = duration > 0.f;
    mDamageDur = duration;
    x1308_ = mData.x528_;
    x1054_30_ = true;
    x1054_31_ = true;
    RandomSpeedUp(mgr);
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack,
               static_cast< FTryCommand >(&CPatternedMP1::TryMeleeAttack), x1300_);
    if (mStateMachineState.GetTime() < 1.75f) {
      FacePlayer(mgr, arg);
    }
    break;
  case kStateMsg_Deactivate:
    x1054_31_ = false;
    mMakingBigStrike = false;
    mDamageDur = 0.f;
    x1308_ = GetContactDamage();
    x1054_30_ = false;
    mAnimState = kAS_NotReady;
    RandomSlowDown();
    break;
  }
}

void CRidleyMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetStage3BreastVulnerability(mgr);
    mAnimState = kAS_Ready;
    x14d0_ = true;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_KnockBack, static_cast< FTryCommand >(&CPatternedMP1::TryKnockBack),
               3);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    SetStage3Immunity(mgr);
    mShotAt = false;
    x14d0_ = false;
    x1360_ = 0;
    if (x135c_ < 3) {
      x135c_ = x135c_ == 2 ? 1 : x135c_ + 1;
    }
    break;
  }
}

void CRidleyMP1::Hurled(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetStage3Immunity(mgr);
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCKnockBackCmdMP1(GetTransform().GetColumn(2), pas::kS_Four));
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CRidleyMP1::Dodge(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    const CVector3f delta = GetTranslation() - x1058_.GetTranslation();
    const CVector3f direction = CVector3f(delta.GetX(), 0.f, delta.GetZ()).AsNormalizedOrZero();
    float chance = 2.f * CVector3f::Dot(direction, -x1058_.GetColumn(0)) + 1.f;
    chance = CMath::Clamp(0.f, chance, 1.f);
    x12fc_ = 2;
    if (Area()->Random().Float() < chance) {
      x12fc_ = 3;
    }
    mAnimState = kAS_Ready;
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, static_cast< FTryCommand >(&CPatternedMP1::TryDodge), x12fc_);
    if (mAnimState == kAS_Over) {
      const CVector3f delta = GetTranslation() - x1058_.GetTranslation();
      const CVector3f direction = CVector3f(delta.GetX(), 0.f, delta.GetZ()).AsNormalizedOrZero();
      CVector3f dest = x1090_ * direction;
      dest.SetY(x1094_);
      dest = x1058_.GetTranslation() + dest;
      CVector3f movement = dest - GetTranslation();
      if (movement.Magnitude() > 1.f) {
        movement.Normalize();
      }
      Fly(movement, 10.f, arg);
    }
    BodyCtrl()->FaceDirection(mgr, (x1058_.GetTranslation() - GetTranslation()).AsNormalized(),
                              arg);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CRidleyMP1::CoverAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mAnimState = kAS_Ready;
    const float duration = mData.x5c0_;
    mMakingBigStrike = duration > 0.f;
    mDamageDur = duration;
    x1308_ = mData.x590_;
    RandomSpeedUp(mgr);
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack,
               static_cast< FTryCommand >(&CPatternedMP1::TryMeleeAttack), 1);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mMakingBigStrike = false;
    mDamageDur = 0.f;
    x1308_ = GetContactDamage();
    RandomSlowDown();
    break;
  }
}

void CRidleyMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    GameLogicMP1(mgr).SetEnergyBarActorInfo(kInvalidUniqueId, 0.f,
                                            CStateManagerGameLogicMP1::EBossType(-1), true);
    if (!gpGameState->GameOptions().IsGalleryItemSelectable(
            NGalleryItemsMP1::EGalleryItemsMP1(58))) {
      gpGameState->GameOptions().SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(58),
                                                          NGalleryItemsMP1::EGalleryItemState(1));
      if (gpGameState->GameOptions().GetIsExtrasAlertsOn()) {
        CSamusHudMP1::DisplayHudMemo(0x918e5d6f, 0, CHUDMemoParmsMP1(5.f, true));
      }
    }
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

bool CRidleyMP1::ShouldTaunt(CStateManager& mgr, float arg) {
  bool ret = false;
  switch (mAiStage) {
  case 2:
    ret = x10d8_ == 4;
    break;
  case 3:
    ret = x10e0_ == 1;
    break;
  }
  return ret;
}

bool CRidleyMP1::ShouldFire(CStateManager& mgr, float arg) {
  bool ret = false;
  switch (mAiStage) {
  case 2:
    ret = x10d8_ == 2;
    break;
  }
  return ret;
}

bool CRidleyMP1::ShouldAttack(CStateManager& mgr, float arg) {
  bool ret = false;
  switch (mAiStage) {
  case 2:
    ret = x10d8_ == 0;
    break;
  case 3:
    ret = x10e0_ == 2 || x10e0_ == 7;
    break;
  }
  return ret;
}

bool CRidleyMP1::AIStage(CStateManager& mgr, float arg) {
  return mAiStage >= static_cast< int >(arg);
}

bool CRidleyMP1::InRange(CStateManager& mgr, float arg) {
  const CVector3f& pos = GetTranslation();
  const CVector3f delta = pos - mDestPos;
  return delta.Magnitude() < 2.f;
}

bool CRidleyMP1::ShouldCrouch(CStateManager& mgr, float arg) { return x10d8_ == 1; }

bool CRidleyMP1::ShouldRetreat(CStateManager& mgr, float arg) { return x1054_25_; }

bool CRidleyMP1::ShouldDodge(CStateManager& mgr, float arg) { return x10d8_ == 3; }

bool CRidleyMP1::ShouldTurn(CStateManager& mgr, float arg) { return x10d8_ == 5; }

bool CRidleyMP1::AttackOver(CStateManager& mgr, float arg) { return x1370_ == 0; }

bool CRidleyMP1::TooClose(CStateManager& mgr, float arg) {
  if (x10e0_ == 4) {
    return true;
  }
  if (x10dc_ != 4) {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    const float distance = delta.Magnitude();
    if (distance < mMinAttackRange &&
        CVector3f::Dot(delta, GetTransform().GetColumn(2)) > 0.7f * distance) {
      x10e0_ = 4;
      return true;
    }
  }
  return false;
}

bool CRidleyMP1::ShouldMove(CStateManager& mgr, float arg) { return x10e0_ == 5; }

bool CRidleyMP1::IsDizzy(CStateManager& mgr, float arg) { return x10e0_ == 3; }

bool CRidleyMP1::ShotAt(CStateManager& mgr, float arg) { return mShotAt; }

bool CRidleyMP1::Attacked(CStateManager& mgr, float arg) { return x1054_0_ && x1054_2_; }

bool CRidleyMP1::HitSomething(CStateManager& mgr, float arg) { return x1054_11_ || mAiStage == 3; }

bool CRidleyMP1::SetAIStage(CStateManager& mgr, float arg) {
  mAiStage = static_cast< int >(arg);
  return true;
}

EWeaponCollisionResponseTypes
CRidleyMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2, const CVector3f& p3,
                                     const CWeaponModeMP1& p4, int p5) const {
  return kWCR_EnemyNormal;
}

float CRidleyMP1::GetGravityConstant() const { return skGravityConstant; }

CVector3f CRidleyMP1::AdjustForMouthTilt(const CTransform4f& xf, const CVector3f& position) const {
  return ((xf * x1190_) * xf.GetQuickInverse()) * position;
}

void CRidleyMP1::UpdateWingDisintegration(float dt) {
  if (!x14e0_0_) {
    x14dc_ = mData.mWingDisintegration.GetMinTime();
  } else {
    x14dc_ = CMath::FastMin(x14dc_ + dt, mData.mWingDisintegration.GetMaxTime());
    x14e0_1_ = __builtin_fabsf(mData.mWingDisintegration.GetMaxTime() - x14dc_) < 0.00001f;
  }
}

void CRidleyMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Turn) {
      const CVector3f direction =
          (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized();
      if (CVector3f::Dot(direction, GetTransform().GetColumn(2)) < 0.9f) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f(0.f, 0.f, 0.f), direction, 1.f));
      }
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CRidleyMP1::Bounce(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - x1058_.GetTranslation();
    delta.SetY(0.f);
    const float distance = CMath::FastMin(15.f + x1088_, delta.Magnitude());
    delta.Normalize();
    SetDestPos(x1058_.GetTranslation() + distance * delta);
    mAnimState = kAS_Ready;
    const float duration = mData.x524_;
    mMakingBigStrike = duration > 0.f;
    mDamageDur = duration;
    break;
  }
  case kStateMsg_Update:
    if (mStateMachineState.GetTime() < 1.f) {
      FacePlayer(mgr, arg);
    }
    TryCommand(mgr, pas::kAS_MeleeAttack,
               static_cast< FTryCommand >(&CPatternedMP1::TryMeleeAttackAlign), 8);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mMakingBigStrike = false;
    mDamageDur = 0.f;
    break;
  }
}

bool CRidleyMP1::BounceFind(CStateManager& mgr, float arg) { return x10e0_ == 6; }

bool CRidleyMP1::AggressionCheck(CStateManager& mgr, float arg) { return x10e0_ == 7; }

bool CRidleyMP1::SpotPlayer(CStateManager& mgr, float arg) {
  const float minDot = CMath::FastCosR(arg * 0.5f * (1.f / 360.f) * 6.2831855f);
  const CVector3f direction =
      (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized();
  return minDot < CVector3f::Dot(direction, GetTransform().GetColumn(2));
}
