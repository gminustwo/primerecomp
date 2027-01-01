#pragma once

#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"

class CTransform4f;

namespace NAxal {

// The names are guesses.
enum EVoiceSpatialParameter : int {
  kVSP_None,
  kVSP_Angle,
  kVSP_Azimuth,
  kVSP_Distance,
  kVSP_SourceAngle,
  kVSP_Parameter5,
  kVSP_Parameter6,
  kVSP_Parameter7,
};

// A curve over one of a voice's spatial parameters.
struct SVoiceEffectModulation {
  inline SVoiceEffectModulation() : mParameter(kVSP_None) {}
  inline SVoiceEffectModulation(EVoiceSpatialParameter parameter, const rstl::optional_object< CMayaSpline >& spline)
  : mParameter(parameter), mSpline(spline) {}
  inline SVoiceEffectModulation(const SVoiceEffectModulation& other) = default;
  inline SVoiceEffectModulation(SVoiceEffectModulation&& other) = default;
  inline SVoiceEffectModulation& operator=(const SVoiceEffectModulation& other) = default;
  inline SVoiceEffectModulation& operator=(SVoiceEffectModulation&& other) {
    mParameter = other.mParameter;
    if (other.mSpline.valid()) {
      mSpline.assign(rstl::move(*other.mSpline));
    } else {
      mSpline.clear();
    }
    return *this;
  }

  EVoiceSpatialParameter mParameter;
  rstl::optional_object< CMayaSpline > mSpline;
};
CHECK_SIZEOF(SVoiceEffectModulation, 0x40);

// Where a voice is as the listener hears it.
class CVoiceSpatialParameters {
public:
  inline CVoiceSpatialParameters()
  : mOffset(0.f, 0.f, 0.f)
  , mDistance(0.f)
  , mAzimuth(0.f)
  , mAngle(0.f)
  , mSourceAngle(0.f)
  , mObstruction(0.f)
  , mOcclusion(0.f)
  , mUserFactor(0.f) {}
  float GetParameter(EVoiceSpatialParameter parameter) const;
  float ResolveModulation(const SVoiceEffectModulation& modulation) const;
  // The source's own angle only counts for those that are louder to one side.
  void Calculate(const CTransform4f& listener, const CTransform4f& source, const CVector3f& scale,
                 bool directional);
  void CalculateNonSpatial(const CTransform4f& listener, const CTransform4f& source,
                           const CVector3f& scale);

  inline const CVector3f& GetOffset() const { return mOffset; }
  inline float GetDistance() const { return mDistance; }
  inline float GetObstruction() const { return mObstruction; }
  inline float GetOcclusion() const { return mOcclusion; }
  inline void SetObstruction(float value) { mObstruction = value; }
  inline void SetOcclusion(float value) { mOcclusion = value; }
  inline void SetUserFactor(float value) { mUserFactor = value; }

private:
  CVector3f mOffset; // from the listener to the source
  float mDistance;
  float mAzimuth;     // from -1 to 1 all the way around, 0 in front
  float mAngle;       // from 0 in front to 1 behind
  float mSourceAngle; // the same, but from the source to the listener
  float mObstruction;
  float mOcclusion;
  float mUserFactor;
};
CHECK_SIZEOF(CVoiceSpatialParameters, 0x28);

} // namespace NAxal
