#pragma once

#include "types.h"

class CColor4f;

// What the developers could change while the game ran; the game has them as constants. Only those that somebody uses:
// add more as needed.
namespace NRenderDebugDefaults {
enum EHdrContentFormat { kHCF_0, kHCF_1 };
enum EClusteredCullMethod { kCCM_Raster }; // the value's name is a guess
enum EClusteredSliceChoice : int { kCSC_8, kCSC_16, kCSC_32 }; // how many slices; the names are guesses
enum EVariableRateShadingContent : int { kVRC_Off, kVRC_All, kVRC_Transparent }; // the names are guesses

extern const int skDepthPrePass; // 1: on
extern const bool skEnableFXAA;
extern const bool skEnableFXAAInHandheld;
extern const bool skDirectionalLightingEnabled;
extern const bool skTiledLightingEnabled;
extern const bool skClusteredLightingEnabled;
extern const EClusteredSliceChoice skClusteredSliceChoice;
extern const float skClusterMaxDepth;
extern const uint skClusterPixelsPerTile;
extern const bool skTonemap_DebugView;
extern const bool skTonemap_AllowColorGrading;
extern const uint skBloom_DebugLevel; // how many of the smallest sizes are left out
extern const bool skBloom_BlendUpscale;
extern const bool skEnableScreenSpaceLightShaftsDebug;
extern const float skGPUAvailabilityMinTimeMS;
extern const float skAshPlasmaFlameWidth;
extern const float skAshPlasmaFlameSpeed;
extern const float skAshPlasmaBloom;
extern const CColor4f skAshPlasmaBaseColor;
extern const float skAshPowerBombFlameWidth;
extern const float skAshPowerBombFlameSpeed;
extern const float skAshPowerBombBloom;
extern const CColor4f skAshPowerBombBaseColor;
extern const bool skEnableMultiThreadedPreRendering;
extern const bool skEnableMultiThreadedRendering;
extern const bool skAmbientLightingEnabled;
extern const EClusteredCullMethod skClusteredCullMethod;
extern const bool skAllowCustomInstance;
extern const int skBloom_Type; // 0 or 2: the filter in steps, 1: a quarter, then an eighth of the size with a wide blur
extern const bool skAllowThermalVisor;
extern const bool skMultithreadedPortalQuery;
extern const bool skMultithreadedCasterQuery;
extern const bool skUseNearPlanePortalQueries;
extern const int skShaderComplexity_NVN_TexMin;
extern const int skShaderComplexity_NVN_TexMax;
extern const int skShaderComplexity_NVN_InstructionMin;
extern const int skShaderComplexity_NVN_InstructionMax;
extern const bool skNoOcclusionObjectOptimization;
extern const bool skShadowMap_Directional_AllowViewportMulticast;
extern const float skFaceReflectionLightingIntensity;
extern const float skHelmetLightingIntensity;
extern bool skInReflectionProbeCapture;
extern const bool skEnableBakedLighting;
extern const bool skBakedLightingOverrideModulation;
extern const float skBakedLightingOverrideModulationIntensity;
extern const int skBakedLightingOverrideModulationColorR; // of 255
extern const int skBakedLightingOverrideModulationColorG;
extern const int skBakedLightingOverrideModulationColorB;
extern const bool skAllowReflectionProbes;
extern const bool skAllowReflectionProbeBlend;
extern const float skShotDecalBoxHeight;
extern const float skShotDecalPlaneNormalThreshold; // in degrees
extern const bool skShotDecalAllowTrace;
extern const float skShotDecalTraceBackupAmt;
extern const bool skAllowRenderDecals;
extern const float skDecalAttenuation;
extern const float skShadowDecalExpansionFactor;
extern const float skShadowDecalPlaneNormalThreshold; // in degrees
extern const float skShadowDecalHeightFadeDistance;
extern const float skXRayColorR0;
extern const float skXRayColorG0;
extern const float skXRayColorB0;
extern const float skXRayBaseColorAmount;
extern const float skXRayVignetteR;
extern const float skXRayVignetteG;
extern const float skXRayVignetteB;
extern const float skXRayVignetteA;
extern const float skXRayColorR05;
extern const float skXRayColorG05;
extern const float skXRayColorB05;
extern const float skXRayColorMidPoint;
extern const float skXRayColorR1;
extern const float skXRayColorG1;
extern const float skXRayColorB1;
extern const float skXRayDepthLow;
extern const float skXRayDepthHigh;
extern const float skXRayDepthAmount;
extern const float skXRayVignetteExponent;
extern const float skXRayVignetteWidth;
extern const float skXRayNoiseOpacity;
extern const float skXRayNoiseSpeed;
extern const float skXRayBlurCoeff;
extern const float skXRayResolution;
extern const float skXRayBackgroundRangeCompress;
extern const float skXRayBackgroundGamma;
extern const float skXRayUIConst;
extern const float skXRayShadowMod;
extern const float skXRayViewportScaleX;
extern const float skXRayViewportScaleY;
extern const int skXRayBlurTaps;
extern const float skXRayModelAlpha;
extern const float skXRayModelBright;
extern const float skXRayModelContrast;
extern const float skXRayModelDistanceNear;
extern const float skXRayModelDistanceFar;
extern const float skXRayModelAlphaNear;
extern const float skXRayModelAlphaFar;
extern const bool skInterferenceEnable;
extern const float skInterferenceBlockSizeFull; // while the console is in its dock
extern const float skInterferenceBlockSizeHeld;
extern const float skInterferenceSaturate;
extern const float skInterferenceFadeSpeedBars;
extern const float skInterferenceFadeSpeedClouds;
extern const EHdrContentFormat skHdrContentFormat;
extern const bool skEnableDeferredRenderer;
extern const bool skAllowSAO;
extern const bool skAllowSAOInHandheld;
extern const bool skDynamicResolutionAllowed;
extern const float skDynamicResolutionScalingUpRate;
extern const float skDynamicResolutionScalingDownRate;
extern const float skDynamicResolutionMinimumScale;
extern const float skDynamicResolutionMaximumScale;
extern const float skDynamicResolutionThresholdOverrideValue;
extern const float skDynamicResolutionIdleTimeAtSafeResolution;
extern const float skGPUAvailabilityMaxTimeMS;
extern const bool skEnableChromaticAberration;
extern const float skChromaticAbberationIntensity;
extern const float skChromaticAbberationFadeStart;
extern const float skChromaticAbberationFadeWidth;
extern const float skChromaticAbberationFadeMin;
extern const float skTonemap_ParamTransitionUpTime;
extern const float skTonemap_ParamTransitionDownTime;
extern const uchar skTonemap_MidgraySrgb;
extern const float skBacklightTop;
extern const float skBacklightBack;
extern const float skInterferenceScanlineWidth;
extern const float skInterferenceScanlineSpacing;
extern const float skInterferenceBarsOpacity;
extern const float skInterferenceCloudsOpacity;
extern const float skInterferenceFlipbookBarsFreq;
extern const uint skInterferenceFlipbookBarsRows;
extern const uint skInterferenceFlipbookBarsCols;
extern const uint skInterferenceFlipbookBarsTotal;
extern const float skInterferenceFlipbookCloudsFreq;
extern const uint skInterferenceFlipbookCloudsRows;
extern const uint skInterferenceFlipbookCloudsCols;
extern const uint skInterferenceFlipbookCloudsTotal;
extern const bool skEnabledMixedResolutionTransparency;
extern const int skFrameBufferCaptureSize; // 1: half
extern const bool skFrameBufferCaptureGenMipMaps;
extern const float skPlayerDeathVTime;
extern const float skPlayerDeathCircleMin;
extern const float skPlayerDeathHTime;
extern const float skPlayerDeathGlowBand;
extern const float skPlayerDeathGlowFalloff;
extern const float skPlayerDeathTimeCurve;
extern const float skPlayerDeathTestAlpha;
extern const float skFreezeShellSize;
extern const float skFreezeNoiseFrequency;
extern const float skFreezeIcicleLength;
extern const float skFreezeShellTime;
extern const float skFreezeIcicleTime;
extern const bool skEnableDepthClamp;
extern const bool skEnableScreenSpaceLightShafts;
extern const float skBacklightBack;
extern const float skBacklightTop;
extern EVariableRateShadingContent skVariableShadingRateContent;
extern const uint skLevelOfDetailMinForHandheld;
extern const uint skShadowMap_Pow2ResolutionReductionInHandheld;
extern const float skTerrainSplatBlendDelta;
} // namespace NRenderDebugDefaults
