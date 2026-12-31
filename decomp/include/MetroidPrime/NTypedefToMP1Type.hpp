#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CVisorFlareMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CActorParametersMP1;
class CAnimationParametersMP1;
class CBeamInfoMP1;
class CCameraShakeAxisData;
class CCameraShakeDataMP1;
class CCameraShakeEnvelope;
class CDamageInfoMP1;
class CDamageVulnerabilityMP1;
class CFlameInfoMP1;
class CGrappleParametersMP1;
class CHealthInfoMP1;
class CLightParametersMP1;
class CObjectId;
class CPatternedInfoMP1;
class CPoisonInfoMP1;
class CScannableParametersMP1;
class CVisorParametersMP1;
struct CWeaponAssetInfoMP1;
struct SLdrActorInformation_MP1Typedef;
struct SLdrAmplitudeEnvelope_MP1Typedef;
struct SLdrAmplitude_MP1Typedef;
struct SLdrAnimSet_MP1Typedef;
struct SLdrColor_MP1Typedef;
struct SLdrContactDamage_MP1Typedef;
struct SLdrFlags2_MP1Typedef;
struct SLdrFlags3_MP1Typedef;
struct SLdrFlags4_MP1Typedef;
struct SLdrFlags5_MP1Typedef;
struct SLdrFlags6_MP1Typedef;
struct SLdrFlags7_MP1Typedef;
struct SLdrFlags9_MP1Typedef;
struct SLdrFlags_MP1Typedef;
struct SLdrFlameThrowerInfo_MP1Typedef;
struct SLdrFlare1_MP1Typedef;
struct SLdrGrappleInfo_MP1Typedef;
struct SLdrHealth_MP1Typedef;
struct SLdrHorizontalMotion2_MP1Typedef;
struct SLdrHorizontalMotion_MP1Typedef;
struct SLdrIdleCameraShakeData_MP1Typedef;
struct SLdrInterpolateFlags_MP1Typedef;
struct SLdrIntroBossAttack_MP1Typedef;
struct SLdrLighting_MP1Typedef;
struct SLdrNearFarPlane_MP1Typedef;
struct SLdrPatterned_MP1Typedef;
struct SLdrPoisonMissileCloud_MP1Typedef;
struct SLdrScannable_MP1Typedef;
struct SLdrSecondaryEffect_MP1Typedef;
struct SLdrVector_MP1Typedef;
struct SLdrVisor_MP1Typedef;
struct SLdrVulnerability_MP1Typedef;

// From the old game's properties to its classes.
namespace NTypedefToMP1Type {

// The old game's Z is up and Y is forward; here Y is up. BasisVector also mirrors X.
CVector3f SLdrMP1BasisVectorToRS14BasisVector3f(const SLdrVector_MP1Typedef& from);
CVector3f SLdrXYZVectorToXZYVector3f(const SLdrVector_MP1Typedef& from);
CDamageInfoMP1 SLdrContactDamageToDamageInfoMP1(const SLdrContactDamage_MP1Typedef& from);
CHealthInfoMP1 SLdrHealthToHealthInfoMP1(const SLdrHealth_MP1Typedef& from);
CDamageVulnerabilityMP1 SLdrVulnerabilityToVulnerabilityMP1(const SLdrVulnerability_MP1Typedef& from);
CColor4f SLdrColorToColor4f(const SLdrColor_MP1Typedef& from);
CLightParametersMP1 SLdrLighting_MP1TypedefToLightParametersMP1(const SLdrLighting_MP1Typedef& from);
CScannableParametersMP1
SLdrScannable_MP1TypedefToScannableParametersMP1(const SLdrScannable_MP1Typedef& from);
CVisorParametersMP1 SLdrVisor_MP1TypedefToVisorParametersMP1(const SLdrVisor_MP1Typedef& from);
CActorParametersMP1
SLdrActorInformation_MP1TypedefToActorParametersMP1(const SLdrActorInformation_MP1Typedef& from);
CAnimationParametersMP1
SLdrAnimSet_MP1TypedefToAnimationParametersMP1(const SLdrAnimSet_MP1Typedef& from);
// Nothing without a texture.
rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 >
SLdrFlare1_MP1TypeDefToFlareDefMP1(const CObjectId& owner, const SLdrFlare1_MP1Typedef& from);
CCameraShakeEnvelope
SLdrAmplitude_MP1TypedefToCameraShakeEnvelope(const SLdrAmplitude_MP1Typedef& from);
CCameraShakeEnvelope
SLdrAmplitudeEnvelope_MP1TypedefToCameraShakeEnvelope(const SLdrAmplitudeEnvelope_MP1Typedef& from);
CCameraShakeAxisData
SLdrHorizontalMotion_MP1TypedefToCameraShakeAxisData(const SLdrHorizontalMotion_MP1Typedef& from);
CCameraShakeAxisData
SLdrHorizontalMotion2_MP1TypedefToCameraShakeAxisData(const SLdrHorizontalMotion2_MP1Typedef& from);
CCameraShakeDataMP1 SLdrIdleCameraShakeData_MP1TypedefToCameraShakeDataMP1(
    const SLdrIdleCameraShakeData_MP1Typedef& from);
CGrappleParametersMP1
SLdrGrappleInfo_MP1TypedefToGrappleParametersMP1(const SLdrGrappleInfo_MP1Typedef& from);
CVector2f SLdrNearFarPlaneToVector2f(const SLdrNearFarPlane_MP1Typedef& from);
CPatternedInfoMP1 SLdrPatterned_MP1TypedefToPatternedInfoMP1(const SLdrPatterned_MP1Typedef& from);
CBeamInfoMP1
SLdrIntroBossAttack_MP1TypedefToBeamInfoMP1(const SLdrIntroBossAttack_MP1Typedef& from);
CFlameInfoMP1
SLdrFlameThrowerInfo_MP1TypedefToFlameInfoMP1(const SLdrFlameThrowerInfo_MP1Typedef& from);
CWeaponAssetInfoMP1
SLdrSecondaryEffect_MP1TypedefToWeaponAssetInfo(const SLdrSecondaryEffect_MP1Typedef& from);
CPoisonInfoMP1 SLdrPoisonMissileCloud_MP1TypedefToPoisonInfo(
    const SLdrPoisonMissileCloud_MP1Typedef& from, const CObjectId& owner);

// Bit 0 is the first one; the bool before it doesn't count.
uint SLdrFlags_MP1TypedefToFlags(const SLdrFlags_MP1Typedef& from);
uint SLdrFlags2_MP1TypedefToFlags(const SLdrFlags2_MP1Typedef& from);
uint SLdrFlags3_MP1TypedefToFlags(const SLdrFlags3_MP1Typedef& from);
uint SLdrFlags4_MP1TypedefToFlags(const SLdrFlags4_MP1Typedef& from);
uint SLdrFlags5_MP1TypedefToFlags(const SLdrFlags5_MP1Typedef& from);
uint SLdrFlags6_MP1TypedefToFlags(const SLdrFlags6_MP1Typedef& from);
uint SLdrFlags7_MP1TypedefToFlags(const SLdrFlags7_MP1Typedef& from);
uint SLdrFlags9_MP1TypedefToFlags(const SLdrFlags9_MP1Typedef& from);
uint SLdrInterpolateFlags_MP1TypedefToFlags(const SLdrInterpolateFlags_MP1Typedef& from);

} // namespace NTypedefToMP1Type
