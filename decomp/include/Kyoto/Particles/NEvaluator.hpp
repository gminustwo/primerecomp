#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "types.h"

class IParticleChar;
class CColor4f16;
class CParticleGen;
class CRandom16;
class CVector3f;
struct SModelParticleRenderData;

namespace NParticle {
class CParticle;
}

class CActorInfoProxy;
class CParticleExternalData;

// What the elements of a particle effect are evaluated with. The names of the enumerators are made
// from the classes and are guesses.
namespace NEvaluator {

enum EValueType {
  kVT_Bool = 0,
  kVT_Int = 1,
  kVT_Real = 2,
  kVT_Vector = 3,
  kVT_Rotation = 4,
  kVT_Color = 5,
  kVT_Texture = 6,
  kVT_Model = 7,
  kVT_Emitter = 8,
  kVT_VelocityMod = 9,
  kVT_MoverModifier = 0xa,
  kVT_Description = 0xb, // has other elements, but no value
  kVT_Complex = 0xc,
  kVT_TextureTransform = 0xd,
  kVT_CustomMaterialTextureTransform = 0xe,
  kVT_Mover = 0xf
};

enum EValueFlags {
  kVF_None = 0,
  kVF_AddVar = 1, // reads a variable
};

// Which element it is.
enum EType {
  kET_Null = 0,
  kET_IEConstant = 0x1,
  kET_IEAdd = 0x2,
  kET_IESubtract = 0x3,
  kET_IEMultiply = 0x4,
  kET_IEDivide = 0x5,
  kET_IEModulus = 0x6,
  kET_IEAbsoluteValue = 0x7,
  kET_IEClamp = 0x8,
  kET_IEClampConstant = 0x9, // guess: the game never makes one
  kET_IEMaxConstant = 0xa,
  kET_IEMinConstant = 0xb, // guess
  kET_IERandom = 0xc,
  kET_IERandomConstant = 0xd, // guess
  kET_IERandom2 = 0xe, // guess
  kET_MPT_CIERandom = 0xf,
  kET_IEInitialRandom = 0x10,
  kET_IEInitialRandomConstant = 0x11, // guess
  kET_IEImpulse = 0x12,
  kET_IEPulse = 0x13,
  kET_IETimescale = 0x14,
  kET_IEChain = 0x15, // guess
  kET_IEKeepInitial = 0x16,
  kET_IEInitialSwitch = 0x17,
  kET_IETimeChain = 0x18,
  kET_IEKeyframeEmitter = 0x19,
  kET_IEKeyframeInput = 0x1a,
  kET_IEKeyframeWholeSwoosh = 0x1b,
  kET_IERealToInt = 0x1c,
  kET_IERealToIntScaled = 0x1d, // guess
  kET_IESelection = 0x1e,
  kET_IEFrameIndexFromAnimationTime = 0x1f,
  kET_IESecondsToTicks = 0x20,
  kET_IEElapsedTicks = 0x21,
  kET_REConstant = 0x22,
  kET_REAdd = 0x23,
  kET_RESubtract = 0x24,
  kET_REMultiply = 0x25,
  kET_REMultiplyConstant = 0x26,
  kET_REMultiplyAdd = 0x27,
  kET_REMultiplyAddConstant = 0x28,
  kET_REDivide = 0x29,
  kET_RENegate = 0x2a,
  kET_REReciprocal = 0x2b,
  kET_REAbsoluteValue = 0x2c,
  kET_REBlendConstant = 0x2d, // guess
  kET_REMin = 0x2e,
  kET_REMax = 0x2f,
  kET_REClamp = 0x30, // CREPulse too
  kET_REClampConstant = 0x31,
  kET_REKeepInitial = 0x32,
  kET_REInitialSwitch = 0x33,
  kET_RETimeChain = 0x34,
  kET_RERandom = 0x35,
  kET_RERandomConstant = 0x36,
  kET_REInitialRandom = 0x37,
  kET_REInitialRandomConstant = 0x38, // guess
  kET_RETimeScale = 0x39,
  kET_REDegreesNormalized = 0x3a,
  kET_REKeyframeEmitter = 0x3b,
  kET_REKeyframeParticle = 0x3c,
  kET_REKeyframeInput = 0x3d,
  kET_REKeyframeWholeSwoosh = 0x3e,
  kET_REKeyframeMIDIBeat = 0x3f,
  kET_RESolveUsingSystemTime = 0x40,
  kET_RELifetimeTween = 0x41,
  kET_REBlendByLifetimeConstant = 0x42,
  kET_RESelection = 0x43,
  kET_REDistanceFromCameraBlendParticle = 0x44,
  kET_REDistanceFromCameraBlendSystem = 0x45,
  kET_REGPUAvailabilty = 0x46,
  kET_RERandomSign = 0x47,
  kET_REInitialRandomSign = 0x48,
  kET_REVisibilityQuery = 0x49,
  kET_REInverseExposure = 0x4a,
  kET_RETicksToSeconds = 0x4b,
  kET_REShutdownTimeRemaining = 0x4c,
  kET_REConditional = 0x4d,
  kET_REConditionalLessThan = 0x4e,
  kET_REConditionalEquals = 0x4f,
  kET_REConditionalRange = 0x50,
  kET_REDotProduct = 0x51,
  kET_REVectorComponentToReal = 0x52,
  kET_REVectorMagnitude = 0x53,
  kET_REGetColorComponent = 0x54,
  kET_REIntToReal = 0x55,
  kET_REOscillatingSweep = 0x56,
  kET_RETimeOscillatingSweep = 0x57,
  kET_REPerlinNoise1d = 0x58, // guess
  kET_REPerlinNoise2d = 0x59, // guess
  kET_REPerlinNoise3d = 0x5a, // CREPerlinNoise4d too
  kET_REPerlinNoiseOctave1d = 0x5c, // guess
  kET_REPerlinNoiseOctave2d = 0x5d, // guess
  kET_REPerlinNoiseOctave3d = 0x5e,
  kET_REPerlinNoiseOctave4d = 0x5f,
  kET_RESineWave = 0x60,
  kET_RECosineWave = 0x61,
  kET_BEExternalValue = 0x62,
  kET_REExternalValue = 0x63,
  kET_MPT_CREExternalValue = 0x64,
  kET_VEExternalValue = 0x65,
  kET_ERotationExternalValue = 0x66,
  kET_CEExternalValue = 0x67,
  kET_BEProxyValue = 0x68,
  kET_REProxyValue = 0x69,
  kET_VEProxyValue = 0x6a,
  kET_ERotationProxyValue = 0x6b,
  kET_CEProxyValue = 0x6c,
  kET_REGlobalValue = 0x6e,
  kET_BECharacterBool = 0x6f,
  kET_IEBoneIndex = 0x70,
  kET_VEBonePosition = 0x71, // CVEBoneScale too
  kET_EBoneRotation = 0x72,
  kET_IEAdditionalValue = 0x73,
  kET_REAdditionalValue = 0x74,
  kET_VEAdditionalValue = 0x75,
  kET_CEAdditionalValue = 0x76,
  kET_ERotationAdditionalValue = 0x77,
  kET_IEParentAdditionalValue = 0x79,
  kET_REParentAdditionalValue = 0x7a,
  kET_VEParentAdditionalValue = 0x7b,
  kET_CEParentAdditionalValue = 0x7c,
  kET_ERotationParentAdditionalValue = 0x7d,
  kET_IETopmostAdditionalValue = 0x7e,
  kET_RETopmostAdditionalValue = 0x7f,
  kET_VETopmostAdditionalValue = 0x80,
  kET_CETopmostAdditionalValue = 0x81,
  kET_VEFastConstant = 0x83,
  kET_VEConstant = 0x84,
  kET_VERealToVector = 0x87,
  kET_VEColorToVector = 0x88,
  kET_VEAdd = 0x89,
  kET_VESubtract = 0x8a,
  kET_VEMultiply = 0x8b,
  kET_VEAbsoluteValue = 0x8c,
  kET_VEScale = 0x8d,
  kET_VEReciprocal = 0x8e,
  kET_VENormalizeVector = 0x8f,
  kET_VECross = 0x90,
  kET_VEKeepInitial = 0x91,
  kET_VEInitialSwitch = 0x92,
  kET_VETimeChain = 0x93,
  kET_VERandomVector = 0x94,
  kET_VEKeyframeEmitter = 0x95,
  kET_VEKeyframeInput = 0x96,
  kET_VEKeyframeWholeSwoosh = 0x97,
  kET_VERotateVector = 0x98,
  kET_VEInvRotateVector = 0x99,
  kET_VECircle = 0x9a,
  kET_VECircleWithVariance = 0x9b,
  kET_VECircleCluster = 0x9c,
  kET_VELineWithVariance = 0x9d,
  kET_VEPulse = 0x9e,
  kET_VECone = 0x9f,
  kET_MPT_CVECone = 0xa0,
  kET_VEAngleCone = 0xa1, // CVEAngleCone_Deprecated too
  kET_MPT_CVEAngleCone = 0xa2,
  kET_VEAngleConeMinMax = 0xa3,
  kET_VEAngleConeMinMaxWithVariance = 0xa4,
  kET_VECameraPositionInWorldSpace = 0xa5,
  kET_VECameraPositionInSystemSpace = 0xa6,
  kET_VEConditional = 0xa7,
  kET_VEVelocityCalc = 0xa9,
  kET_VEOrderAfter = 0xaa,
  kET_VESelection = 0xab,
  kET_MPT_CVEConvertToXLeftYUpZForward = 0xac,
  kET_MPT_CVEConvertScaleToXLeftYUpZForward = 0xad,
  kET_VECurlNoise_Perlin3d = 0xae,
  kET_VECurlNoise_PerlinOctave3d = 0xaf,
  kET_VECurlNoise_Perlin2dSliceXY = 0xb0,
  kET_VECurlNoise_PerlinOctave2dSliceXY = 0xb1,
  kET_VECurlNoise_Perlin2dSliceXZ = 0xb2,
  kET_VECurlNoise_PerlinOctave2dSliceXZ = 0xb3,
  kET_VECurlNoise_Perlin2dSliceYZ = 0xb4,
  kET_VECurlNoise_PerlinOctave2dSliceYZ = 0xb5,
  kET_VEDominantLightDirectionInWorldSpace = 0xb6,
  kET_BEConstant = 0xb7,
  kET_BERealLessThan = 0xb8,
  kET_BERealEqual = 0xb9,
  kET_BENormalizeable = 0xba,
  kET_BEMirrored = 0xbb,
  kET_BENot = 0xbd,
  kET_ERotationConst = 0xbe,
  kET_ERotationKeepInitial = 0xbf,
  kET_ERotationInitialSwitch = 0xc0,
  kET_ERotationInverse = 0xc1,
  kET_ERotationAdd = 0xc2,
  kET_ERotationSub = 0xc3, // CERotationNegAdd, CERotationNegSub too
  kET_ERotationEuler = 0xc4,
  kET_ERotationEulerXYZ = 0xc5,
  kET_ERotationFromAxis = 0xc8,
  kET_ERotationConditional = 0xc9,
  kET_ERotationFromCamera = 0xca,
  kET_ERotationSelection = 0xcb,
  kET_MPT_CERotationConvertToXLeftYUpZForward = 0xcc,
  kET_CEFastConstant = 0xcd,
  kET_CEConstant = 0xcf,
  kET_CEConstant1 = 0xd0,
  kET_CEConstant2 = 0xd1,
  kET_CEConstant3 = 0xd2,
  kET_CEVectorAndRealToColor = 0xd3,
  kET_CEModifyAlphaOnly = 0xd4,
  kET_CEMultiply = 0xd5,
  kET_CEMultiply2x = 0xd6,
  kET_CEKeepInitial = 0xd7,
  kET_CEInitialSwitch = 0xd8,
  kET_CETimeChain = 0xd9,
  kET_CEPulse = 0xda,
  kET_CEPulse_SupportsRandomPeriod = 0xdb,
  kET_CEKeyframeEmitter = 0xdc,
  kET_CEKeyframeParticle = 0xdd,
  kET_CEKeyframeInput = 0xde,
  kET_CEKeyframeWholeSwoosh = 0xdf,
  kET_CEFade = 0xe0,
  kET_CEFadeEnd = 0xe1,
  kET_CEFadeLifetimeConstant = 0xe2,
  kET_CEGradient = 0xe3,
  kET_CESelection = 0xe4,
  kET_CEInverseExposure = 0xe5,
  kET_UVEConstant = 0xe6,
  kET_UVEAnimTexture = 0xe7,
  kET_UVETexturePalette = 0xe8,
  kET_UVETextureFlipBook = 0xe9,
  kET_UVEAnimFlipBookTexture = 0xea,
  kET_UVTransformAddtlVarAddr = 0xeb,
  kET_CustomMaterialUVTransformElement = 0xec,
  kET_EESimpleEmitter = 0xed,
  kET_VESphere = 0xee,
  kET_VESphereWithVariance = 0xef,
  kET_VEEllipsoid = 0xf0,
  kET_VEEllipsoidWithVariance = 0xf1,
  kET_VEAngleSphere = 0xf2, // CVEAngleSphere_Deprecated too
  kET_VEAngleSphereWithVariance = 0xf3,
  kET_VEPlane = 0xf4,
  kET_VEPlaneWithVariance = 0xf5,
  kET_EESelection = 0xf6,
  kET_SimpleMoverElement = 0xf7,
  kET_SplineMoverElement = 0xf8,
  kET_MVEFastConstant = 0xf9,
  kET_MVEConstant = 0xfa,
  kET_MVEGravity = 0xfb,
  kET_MVEWind = 0xfc,
  kET_MVEExplode = 0xfd,
  kET_MVETimeChain = 0xfe,
  kET_MVEPulse = 0xff,
  kET_MVEImplosion = 0x100,
  kET_MVELinearImplosion = 0x101,
  kET_MVEExponentialImplosion = 0x102,
  kET_MVESwirl = 0x103,
  kET_MVEBounce = 0x104,
  kET_MVESetPosition = 0x105,
  kET_MVESetPositionWithVelocity = 0x106, // nothing makes one; the gap in the numbers
  kET_MVESphereVolume = 0x107,
  kET_MVEBoxVolume = 0x108,
  kET_MVECurlNoise = 0x109,
  kET_GravityMoverModifierElement = 0x10a,
  kET_WindMoverModifierElement = 0x10b,
  kET_CircleMoverModifierElement = 0x10c,
  kET_CollisionMoverModifierElement = 0x10d,
  kET_SwirlMoverModifierElement = 0x10e,
  kET_IEDeath = 0x10f,
  kET_VEParticleSystemSpaceLocation_PART = 0x111,
  kET_VEParticleSystemSpaceLocation_SWSH = 0x112,
  kET_VEParticleVelocity_PART = 0x113,
  kET_VEParticleVelocity_SWSH = 0x114,
  kET_VENormalizedCompensatedVelocity = 0x115,
  kET_VEParticleWorldSpaceLocation = 0x116,
  kET_VEParticleEmitterSpaceLocation = 0x117,
  kET_VEParticleOldLocation = 0x118,
  kET_VEParticleLocationDelta = 0x119,
  kET_VESwooshDirection = 0x11a,
  kET_VESwooshSplineNodeOffset = 0x11c,
  kET_IEParticleCreationTime = 0x11d,
  kET_IEParticleDeathTime = 0x11e,
  kET_REParticleValue_Size_LineLength = 0x11f,
  kET_REParticleValue_SecondarySize = 0x120,
  kET_REParticleValue_Rotation_LineWidth = 0x121,
  kET_CEParticleColor = 0x122,
  kET_REParticleTime = 0x123, // guess
  kET_REParticleLifetime = 0x124,
  kET_VEInternalOrientationForward = 0x125,
  kET_VEInternalOrientationUp = 0x126,
  kET_VEInternalOrientationRight = 0x127,
  kET_IEEmitterTime = 0x12c,
  kET_IEGetParticleCountRecursiveGeneric = 0x12d,
  kET_IEGetTotalCreatedParticleCount = 0x12e,
  kET_REGetTotalCreatedParticleCount = 0x12f, // guess
  kET_ComplexKeepInitial = 0x130,
  kET_ComplexWaterProxy = 0x131,
  kET_ComplexRayCastProxy = 0x132,
  kET_ParticleLightDescription = 0x133,
  kET_AddVarSystem = 0x134,
  kET_GenDescription_SParticle = 0x137,
  kET_GenDescription_SSpritePrim = 0x139,
  kET_GenDescription_STransformedPrim = 0x13b,
  kET_GenDescription_SModelPrim = 0x13c,
  kET_VelocityModDescription = 0x13d,
  kET_GenDescription_SRender = 0x13e,
  kET_AnimatedThresholdingDescription = 0x13f,
  kET_ColorIndexingDescription = 0x140,
  kET_OpacityIndexingDescription = 0x141,
  kET_CustomMaterialDataDescription = 0x142,
  kET_GenDescription_SEmitter = 0x144,
  kET_GenDescription_SSystem = 0x145,
  kET_GenDescription_SChildSystems = 0x146,
  kET_ModelElementConstant = 0x14a,
  kET_ModelElementSelection = 0x14b,
  kET_ModelElementSelection2 = 0x14c, // CModelElementSelection2Wrapper too
  kET_ModelMeshElementSelection = 0x14d,
  kET_VectorFieldElement = 0x14e,
  kET_Max = 0x14f
};

// Where a variable is kept.
enum EVarContext {
  kVC_System = 0,
  kVC_External = 1,
  kVC_Particle = 2,
  kVC_Component = 3,
  kVC_SubParticle = 4,
  kVC_Max = 7
};

enum EVarContextTime : signed char {
  kVCT_System = 0,
  kVCT_Particle = 1,
  kVCT_Line = 2, // along a swoosh or an electric arc
  kVCT_Invalid = -1
};

// Where a variable is: its context, its number in the build context and, later, its place.
struct SAddVarAddress {
  SAddVarAddress();
  SAddVarAddress(EVarContext context, EValueType type, int id);

  bool MatchRef(const SAddVarAddress& other) const;

  static const SAddVarAddress& Invalid();

  inline bool IsPlaced() const { return mHasPlace && mHasId; }

  uint mPlace : 11; // in floats
  uint mId : 10;
  uint mType : 5;
  uint mContext : 3;
  uint mHasPlace : 1;
  uint mHasId : 1;
  uint x31_ : 1;
};
CHECK_SIZEOF(SAddVarAddress, 0x4);

// How far something is in its life.
class CVarContextTime {
public:
  void UpdateLifetimeTweenValues(int time);
  int GetAnimTime(bool loop, int start, int end) const;

  int mTime;
  int mLifetime; // 0x1000000: forever
  float mLifetimeReal;
  int mPercent; // whole
  float mFraction;
  float mPercentRemainder;
};
CHECK_SIZEOF(CVarContextTime, 0x18);

// How far along a swoosh a node is.
class CVarContextSwooshTime {
public:
  CVarContextSwooshTime();

  void UpdateSwooshNodeLifetimeTweenValues(int node);

  float mNodeCount;
  int mFirstNode;
  int mPercent; // whole
  float mPercentRemainder;
};
CHECK_SIZEOF(CVarContextSwooshTime, 0x10);

// All that an element can ask about: its system, the particle and their variables.
class CVarContext {
public:
  CVarContext(CParticleGen* system, float* vars, const CParticleExternalData* external,
              CRandom16& random);
  ~CVarContext();

  const IParticleChar* GetAnimContext() const;
  const CActorInfoProxy* GetActorInfoProxy() const;

  inline const float* GetVar(const SAddVarAddress& address) const {
    return &mVars[address.mContext][address.mPlace];
  }
  template < typename T >
  inline T& Var(const SAddVarAddress& address) const {
    return *reinterpret_cast< T* >(&mVars[address.mContext][address.mPlace]);
  }

  CParticleGen* mSystem;
  CRandom16* mRandom;
  float* mVars[5]; // by context
  const NParticle::CParticle* mParticle;
  const SModelParticleRenderData* mRenderData; // while a model's or a turned picture's is made
  CVarContext* mParent;
  CVarContextTime mTimes[3]; // by EVarContextTime
  CVarContextSwooshTime* mSwooshTime;
  bool xa0_;
};
CHECK_SIZEOF(CVarContext, 0xa8);
CHECK_OFFSETOF(CVarContext, mParticle, 0x38);
CHECK_OFFSETOF(CVarContext, mTimes, 0x50);
CHECK_OFFSETOF(CVarContext, mSwooshTime, 0x98);

} // namespace NEvaluator

// Whatever has the particles answers with these; any may be missing.
class CActorInfoProxy {
public:
  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(8), nullptr);
  }
  inline CActorInfoProxy()
  : mOwner(nullptr)
  , x8_(nullptr)
  , mGetSurfaceInfo(nullptr)
  , mGetMIDIBeatInfo(nullptr)
  , mGetWaterVolumeInfo(nullptr)
  , mGetStateManagerId(nullptr) {}
  // With only the last of the functions. The game inlines it.
  inline CActorInfoProxy(const void* owner, void* x8, int (*getStateManagerId)(const void* owner))
  : mOwner(owner)
  , x8_(x8)
  , mGetSurfaceInfo(nullptr)
  , mGetMIDIBeatInfo(nullptr)
  , mGetWaterVolumeInfo(nullptr)
  , mGetStateManagerId(getStateManagerId) {}

  bool GetSurfaceInfo(const CVector3f& position, CVector3f& point, CVector3f& normal, bool) const;
  bool GetMIDIBeatInfo(signed char channel, float& time, bool& before) const;
  bool GetWaterVolumeInfo(const CVector3f& position, CVector3f& surface, CColor4f16& color) const;
  int GetStateManagerId(const NEvaluator::CVarContext& ctx) const;
  inline void Clear_x8() { x8_ = nullptr; }
  // The name is a guess.
  inline void Set(const void* owner, void* x8,
                  bool (*getSurfaceInfo)(const void* owner, const CVector3f& position, CVector3f& point,
                                         CVector3f& normal, bool),
                  bool (*getMIDIBeatInfo)(const void* owner, signed char channel, float& time, bool& before),
                  bool (*getWaterVolumeInfo)(const void* owner, const CVector3f& position, CVector3f& surface,
                                             CColor4f16& color),
                  int (*getStateManagerId)(const void* owner)) {
    mOwner = owner;
    x8_ = x8;
    mGetSurfaceInfo = getSurfaceInfo;
    mGetMIDIBeatInfo = getMIDIBeatInfo;
    mGetWaterVolumeInfo = getWaterVolumeInfo;
    mGetStateManagerId = getStateManagerId;
  }

private:
  const void* mOwner; // the functions get it first
  void* x8_;
  bool (*mGetSurfaceInfo)(const void* owner, const CVector3f& position, CVector3f& point,
                          CVector3f& normal, bool);
  bool (*mGetMIDIBeatInfo)(const void* owner, signed char channel, float& time, bool& before);
  bool (*mGetWaterVolumeInfo)(const void* owner, const CVector3f& position, CVector3f& surface,
                              CColor4f16& color);
  int (*mGetStateManagerId)(const void* owner);
};
CHECK_SIZEOF(CActorInfoProxy, 0x30);
