#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCappedCylinder.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

// Where in the world effects are heard, and what they are set to.
namespace NAxal {

// Which kind of effect one is. The names are guesses.
enum EEffectType : int {
  kET_None = -1,
  kET_Reverb,
  kET_ReverbI3DL2,
  kET_Delay,
  kET_Filter,
  kET_Compressor,
  kET_ReverbField,
  kET_SoundLevelMeter,
  kET_Limiter,
  kET_InterAuralCrosstalk,
};

// What computes an effect. The names are guesses.
enum EEffectProcessor : int {
  kEP_None = -1,
  kEP_Any,
  kEP_DSP,
  kEP_CPU,
};

// Along which axis of a shape the curves of an effect go. The names are guesses.
enum EAudioEffectSplineType : int {
  kAEST_AlongLeft,
  kAEST_AlongDown,
  kAEST_AlongUp,
};

// From which side of a shape a voice effect fades in. The names are guesses.
enum EBoundsSplineType : int {
  kBST_Up,
  kBST_Down,
  kBST_Left,
  kBST_Right,
};

// How much each channel takes from an effect. The names are guesses.
struct SChannelContribution {
  enum ENoInit { kNI_NoInit };

  inline explicit SChannelContribution(ENoInit) {}
  inline SChannelContribution(float front, float back, float center, float lowFrequency)
  : mFront(front), mBack(back), mCenter(center), mLowFrequency(lowFrequency) {}
  inline SChannelContribution() : mFront(1.f), mBack(1.f), mCenter(1.f), mLowFrequency(0.f) {}

  float mFront;
  float mBack;
  float mCenter;
  float mLowFrequency;
};
CHECK_SIZEOF(SChannelContribution, 0x10);

struct SAcousticShape {
  enum EType {
    kT_None,
    kT_AABox,
    kT_OBBox,
    kT_Sphere,
    kT_CappedCylinder,
    kT_Capsule,
  };

  SAcousticShape();
  explicit SAcousticShape(const COBBox& box);
  SAcousticShape(const CAABox& box, const CTransform4f& xf);
  SAcousticShape(const CSphere& sphere, const CTransform4f& xf);
  explicit SAcousticShape(const CCappedCylinder& cylinder);
  explicit SAcousticShape(const CCapsule& capsule);
  inline SAcousticShape(const SAcousticShape& other) = default;
  inline SAcousticShape& operator=(const SAcousticShape& other) = default;

  bool IsPointInside(const CVector3f& point) const;
  // From 0 at the edge to 1 at the fade distance behind it.
  float GetPenetration(const CVector3f& point, const CVector3f& fadeDistance) const;
  // The same for each axis of the shape.
  CVector3f NormalizedDistanceInside(const CVector3f& point, const CVector3f& fadeDistance) const;
  // How far along the shape's forward axis a point is, from 0 to 1.
  float GetProgression(const CVector3f& point) const;

  inline const CVector3f& GetExtents() const { return mBox.GetSize(); }

  EType mType;
  COBBox mBox; // around whichever shape it is
  union {
    CAABox mAABox;
    CSphere mSphere;
    CCappedCylinder mCylinder;
    CCapsule mCapsule;
  };
};
CHECK_SIZEOF(SAcousticShape, 0x60);

struct SBoundsFadeSpline {
  inline SBoundsFadeSpline(EBoundsSplineType type, const CMayaSpline& spline)
  : mType(type), mSpline(spline) {}
  inline SBoundsFadeSpline(const SBoundsFadeSpline& other) = default;
  inline SBoundsFadeSpline(SBoundsFadeSpline&& other) = default;
  inline SBoundsFadeSpline& operator=(const SBoundsFadeSpline& other) = default;
  inline SBoundsFadeSpline& operator=(SBoundsFadeSpline&& other) = default;

  EBoundsSplineType mType;
  CMayaSpline mSpline;
};
CHECK_SIZEOF(SBoundsFadeSpline, 0x40);

struct SAcousticBounds {
  // The names are guesses.
  enum EMode {
    kM_Shapes,
    kM_Everywhere,
  };
  enum EVoiceMode {
    kVM_Ignore,
    kVM_Fade,
  };

  inline SAcousticBounds() : mMode(EMode(-1)), mVoiceMode(EVoiceMode(-1)) {}
  inline SAcousticBounds(EMode mode, const CVector3f& fadeDistance)
  : mMode(mode), mVoiceMode(kVM_Ignore), mFadeDistance(fadeDistance) {}
  explicit inline SAcousticBounds(const CVector3f& fadeDistance)
  : mMode(kM_Shapes), mVoiceMode(kVM_Fade), mFadeDistance(fadeDistance) {}
  explicit inline SAcousticBounds(const SBoundsFadeSpline& fadeSpline)
  : mMode(kM_Shapes), mVoiceMode(kVM_Fade), mFadeSpline(fadeSpline) {}
  SAcousticBounds(const SAcousticBounds& other) = default;
  SAcousticBounds(SAcousticBounds&& other) = default;
  inline SAcousticBounds& operator=(SAcousticBounds&& other) {
    mMode = other.mMode;
    mVoiceMode = other.mVoiceMode;
    mCollisionShapes = rstl::move(other.mCollisionShapes);
    mUsageShapes = rstl::move(other.mUsageShapes);
    mFadeDistance = other.mFadeDistance;
    if (other.mFadeSpline.valid()) {
      mFadeSpline.assign(rstl::move(*other.mFadeSpline));
    } else {
      mFadeSpline.clear();
    }
    return *this;
  }

  void AddCollisionShape(const SAcousticShape& shape);
  void AddCollisionShapes(const rstl::vector< SAcousticShape >& shapes);
  void AddUsageShape(const SAcousticShape& shape);
  void AddUsageShapes(const rstl::vector< SAcousticShape >& shapes);
  const SAcousticShape* FindCollisionShape(const CVector3f& point) const;
  const SAcousticShape* FindUsageShape(const CVector3f& point) const;
  float GetFadeForPosition(const CVector3f& point) const;

  EMode mMode;
  EVoiceMode mVoiceMode; // whether the place of the voice counts too
  rstl::vector< SAcousticShape > mCollisionShapes;
  rstl::vector< SAcousticShape > mUsageShapes;
  rstl::optional_object< CVector3f > mFadeDistance;
  rstl::optional_object< SBoundsFadeSpline > mFadeSpline;
};
CHECK_SIZEOF(SAcousticBounds, 0x80);
CHECK_OFFSETOF(SAcousticBounds, mFadeSpline, 0x38);

// Most numbers of an effect can follow a curve instead: over what depends on the effect.
struct SDelayProperties {
  SDelayProperties() = default;
  inline SDelayProperties(float time, float feedback, float lowPass, float spread, float inGain, float wetGain,
                          const CMayaSpline& timeSpline, const CMayaSpline& feedbackSpline,
                          const CMayaSpline& lowPassSpline, const CMayaSpline& spreadSpline)
  : mTime(time)
  , mFeedback(feedback)
  , mLowPass(lowPass)
  , mSpread(spread)
  , mInGain(inGain)
  , mWetGain(wetGain)
  , mTimeSpline(timeSpline)
  , mFeedbackSpline(feedbackSpline)
  , mLowPassSpline(lowPassSpline)
  , mSpreadSpline(spreadSpline) {}
  SDelayProperties(const SDelayProperties&) = default;
  SDelayProperties(SDelayProperties&& other);
  SDelayProperties& operator=(const SDelayProperties&) = default;
  SDelayProperties& operator=(SDelayProperties&&) = default;

  float mTime; // in milliseconds
  float mFeedback;
  float mLowPass;
  float mSpread;
  float mInGain; // the gains are in dB
  float mWetGain;
  CMayaSpline mTimeSpline;
  CMayaSpline mFeedbackSpline;
  CMayaSpline mLowPassSpline;
  CMayaSpline mSpreadSpline;
};
CHECK_SIZEOF(SDelayProperties, 0xf8);

// Both as the console's reverb has them.
enum EReverbEarlyMode : int {
  kREM_SmallRoom,
  kREM_LargeRoom,
  kREM_Hall,
  kREM_Cavern,
  kREM_None,
};
enum EReverbLateMode : int {
  kRLM_Default = -1, // goes with the early mode
  kRLM_Room,
  kRLM_Hall,
  kRLM_MetalPlate,
  kRLM_Cathedral,
  kRLM_MaximumDelay,
  kRLM_Default2,
};

struct SReverbProperties {
  EReverbEarlyMode mEarlyMode;
  EReverbLateMode mLateMode;
  float mPreDelay;
  CMayaSpline mPreDelaySpline;
  float mDecayTime;
  CMayaSpline mDecayTimeSpline;
  float mHFDecayRatio;
  CMayaSpline mHFDecayRatioSpline;
  float mColoration;
  CMayaSpline mColorationSpline;
  float mEarlyGain;
  CMayaSpline mEarlyGainSpline;
  float mLateGain;
  CMayaSpline mLateGainSpline;
};
CHECK_SIZEOF(SReverbProperties, 0x188);

// The ranges are those of the I3DL2 guidelines.
struct SReverbI3DL2Properties {
  SReverbI3DL2Properties();
  inline SReverbI3DL2Properties(float room, const CMayaSpline& roomSpline, float roomHF, const CMayaSpline&
                                roomHFSpline, float decayTime, const CMayaSpline& decayTimeSpline, float decayHFRatio,
                                const CMayaSpline& decayHFRatioSpline, float reflections, const CMayaSpline&
                                reflectionsSpline, float reflectionsDelay, const CMayaSpline& reflectionsDelaySpline,
                                float reverb, const CMayaSpline& reverbSpline, float reverbDelay, const CMayaSpline&
                                reverbDelaySpline, float diffusion, const CMayaSpline& diffusionSpline, float density,
                                const CMayaSpline& densitySpline, float hFReference, const CMayaSpline&
                                hFReferenceSpline)
  : mRoom(room)
  , mRoomSpline(roomSpline)
  , mRoomHF(roomHF)
  , mRoomHFSpline(roomHFSpline)
  , mDecayTime(decayTime)
  , mDecayTimeSpline(decayTimeSpline)
  , mDecayHFRatio(decayHFRatio)
  , mDecayHFRatioSpline(decayHFRatioSpline)
  , mReflections(reflections)
  , mReflectionsSpline(reflectionsSpline)
  , mReflectionsDelay(reflectionsDelay)
  , mReflectionsDelaySpline(reflectionsDelaySpline)
  , mReverb(reverb)
  , mReverbSpline(reverbSpline)
  , mReverbDelay(reverbDelay)
  , mReverbDelaySpline(reverbDelaySpline)
  , mDiffusion(diffusion)
  , mDiffusionSpline(diffusionSpline)
  , mDensity(density)
  , mDensitySpline(densitySpline)
  , mHFReference(hFReference)
  , mHFReferenceSpline(hFReferenceSpline) {}

  void ClampValues();

  float mRoom = -1000.f;
  CMayaSpline mRoomSpline;
  float mRoomHF = 0.f;
  CMayaSpline mRoomHFSpline;
  float mDecayTime = 1.49f;
  CMayaSpline mDecayTimeSpline;
  float mDecayHFRatio = 0.83f;
  CMayaSpline mDecayHFRatioSpline;
  float mReflections = -2602.f;
  CMayaSpline mReflectionsSpline;
  float mReflectionsDelay = 0.007f;
  CMayaSpline mReflectionsDelaySpline;
  float mReverb = 200.f;
  CMayaSpline mReverbSpline;
  float mReverbDelay = 0.011f;
  CMayaSpline mReverbDelaySpline;
  float mDiffusion = 100.f;
  CMayaSpline mDiffusionSpline;
  float mDensity = 100.f;
  CMayaSpline mDensitySpline;
  float mHFReference = 5000.f;
  CMayaSpline mHFReferenceSpline;
};
CHECK_SIZEOF(SReverbI3DL2Properties, 0x2c0);

// Two settings that can be chosen while the game runs. The names are guesses.
enum ECompressorPreset : int {
  kCP_First,
  kCP_Second,
  kCP_Off,
};

struct SCompressorProperties {
  inline SCompressorProperties()
  : mActive(false), mThreshold(0.f), mRatio(0.f), mAttack(0.f), mRelease(0.f), mInputGain(1.f), mOutputGain(0.f) {}
  inline SCompressorProperties(bool active, float threshold, const CMayaSpline& thresholdSpline, float ratio,
                               const CMayaSpline& ratioSpline, float attack, const CMayaSpline& attackSpline,
                               float release, const CMayaSpline& releaseSpline, float inputGain, float outputGain)
  : mActive(active)
  , mThreshold(threshold)
  , mThresholdSpline(thresholdSpline)
  , mRatio(ratio)
  , mRatioSpline(ratioSpline)
  , mAttack(attack)
  , mAttackSpline(attackSpline)
  , mRelease(release)
  , mReleaseSpline(releaseSpline)
  , mInputGain(inputGain)
  , mOutputGain(outputGain) {}
  SCompressorProperties(const SCompressorProperties&) = default;
  SCompressorProperties(SCompressorProperties&& other);
  SCompressorProperties& operator=(const SCompressorProperties&) = default;
  SCompressorProperties& operator=(SCompressorProperties&&) = default;

  bool mActive; // the name is a guess
  float mThreshold; // in dB
  CMayaSpline mThresholdSpline;
  float mRatio;
  CMayaSpline mRatioSpline;
  float mAttack; // in milliseconds
  CMayaSpline mAttackSpline;
  float mRelease;
  CMayaSpline mReleaseSpline;
  float mInputGain;
  float mOutputGain; // in dB, on top of what makes up for the compression
};
CHECK_SIZEOF(SCompressorProperties, 0x108);

struct SFilterEffectProperties {
  SFilterSettings mFilter;
  float mMix;
};
CHECK_SIZEOF(SFilterEffectProperties, 0x14);

// The nodes of a reverb field are set in the audio manager.
struct SReverbFieldProperties {};

struct SSoundLevelMeterEffectProperties {
  int mMode; // 0 for the average, else the peak
};
CHECK_SIZEOF(SSoundLevelMeterEffectProperties, 0x4);

struct SLimiterProperties {
  float mAttack; // in milliseconds
  float mRelease;
  float mThreshold; // in dB
};
CHECK_SIZEOF(SLimiterProperties, 0xc);

struct SAcousticEffectsProperties {
  inline SAcousticEffectsProperties(EEffectType type, const SDelayProperties& delay,
                                    const SReverbProperties& reverb,
                                    const SReverbI3DL2Properties& reverbI3DL2,
                                    const SCompressorProperties& compressor,
                                    const SFilterEffectProperties& filter,
                                    const SSoundLevelMeterEffectProperties& soundLevelMeter,
                                    const SLimiterProperties& limiter)
  : mType(type)
  , mDelay(delay)
  , mReverb(reverb)
  , mReverbI3DL2(reverbI3DL2)
  , mCompressor(compressor)
  , mFilter(filter)
  , mSoundLevelMeter(soundLevelMeter)
  , mLimiter(limiter)
  , x678_(-96.f)
  , x67c_(true) {}

  EEffectType mType;
  SDelayProperties mDelay;
  SReverbProperties mReverb;
  SReverbI3DL2Properties mReverbI3DL2;
  SCompressorProperties mCompressor;
  SFilterEffectProperties mFilter;
  SReverbFieldProperties mReverbField;
  SSoundLevelMeterEffectProperties mSoundLevelMeter;
  SLimiterProperties mLimiter;
  float x678_; // in dB
  bool x67c_;
};
CHECK_SIZEOF(SAcousticEffectsProperties, 0x680);
CHECK_OFFSETOF(SAcousticEffectsProperties, mReverbField, 0x664);

} // namespace NAxal
