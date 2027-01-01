#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "types.h"

// How a light fades with the distance. The names say what the curves do.
enum ELightDistanceAttn : signed char { kLDA_None, kLDA_Linear, kLDA_Quadratic, kLDA_Smooth };

struct SLightDistanceAttenuation {
  SLightDistanceAttenuation(ELightDistanceAttn type, float start, float end,
                            const CVector4f& coefficients, const CVector2f& scaleBias);

  static SLightDistanceAttenuation FromValues(ELightDistanceAttn type, float start, float end);
  static SLightDistanceAttenuation None();
  static float ComputeAttenuationForDistance(const SLightDistanceAttenuation& attenuation,
                                             float distance);
  static bool IsTrivial(const SLightDistanceAttenuation& attenuation);

  ELightDistanceAttn mType;
  float mStart;
  float mEnd;
  CVector4f mCoefficients; // of a cubic, the highest first, of how far between start and end
  CVector2f mScaleBias;    // from the distance to that
};
CHECK_SIZEOF(SLightDistanceAttenuation, 0x24);

// How a spot light fades from its inner cone to its outer one.
struct SLightAngleAttenuation {
  SLightAngleAttenuation(const CVector2f& scaleBias, const CAbsAngle& inner,
                         const CAbsAngle& outer);

  static SLightAngleAttenuation FromValues(const CAbsAngle& inner, const CAbsAngle& outer);
  static SLightAngleAttenuation Constant(float value, const CAbsAngle& inner,
                                         const CAbsAngle& outer);
  static SLightAngleAttenuation None();
  static float ComputeAttenuationForAngleCos(const SLightAngleAttenuation& attenuation,
                                             float angleCos);
  static bool IsTrivial(const SLightAngleAttenuation& attenuation);

  CVector2f mScaleBias; // from the angle's cosine to the light left
  CAbsAngle mInner;
  CAbsAngle mOuter;
};
CHECK_SIZEOF(SLightAngleAttenuation, 0x10);

struct SLightColors {
  explicit SLightColors(const CColor4f& color);

  static SLightColors Black();
  static void Lerp(SLightColors& out, const SLightColors& a, const SLightColors& b, float t);

  CColor4f mColor;
};
CHECK_SIZEOF(SLightColors, 0x10);

struct SLightIntensity {
  inline explicit SLightIntensity(float value) : mValue(value) {}

  static SLightIntensity Default();

  float mValue;
};

enum ELightType : uchar {
  kLT_Ambient,
  kLT_Point,
  kLT_Directional,
  kLT_Spot,
  kLT_Invalid = 0xff
};

class CLight {
public:
  CLight(ELightType type, const SLightColors& colors, const CVector3f& position,
         const CVector3f& direction, const SLightIntensity& intensity,
         const SLightDistanceAttenuation& distanceAttn, const SLightAngleAttenuation& angleAttn);

  static CLight CreateAmbientLight(const CColor4f& color, const SLightIntensity& intensity);
  static CLight CreatePointLight(const SLightColors& colors, const CVector3f& position,
                                 const SLightIntensity& intensity,
                                 const SLightDistanceAttenuation& distanceAttn);
  static CLight CreateDirectionalLight(const SLightColors& colors,
                                       const SLightIntensity& intensity,
                                       const CVector3f& direction);
  static CLight CreateSpotLight(const SLightColors& colors, const CVector3f& position,
                                const CVector3f& direction, const SLightIntensity& intensity,
                                const SLightDistanceAttenuation& distanceAttn,
                                const SLightAngleAttenuation& angleAttn);
  static CLight CreateCustom(ELightType type, const SLightColors& colors,
                             const CVector3f& position, const CVector3f& direction,
                             const SLightIntensity& intensity,
                             const SLightDistanceAttenuation& distanceAttn,
                             const SLightAngleAttenuation& angleAttn);
  static CLight CreateInvalidLight();
  static CLight CreateBlackAmbientLight();
  // A point light so far away that its light falls straight.
  static CLight CreatePointLightToEmulateDirectional(const CLight& light);

  // The name is a guess.
  inline void SetPosition(const CVector3f& position) {
    mPosition = position;
    RebuildInfluencePrimitives();
  }
  void SetDirection(const CVector3f& direction);
  void SetColors(const SLightColors& colors);
  void SetLightIntensity(const SLightIntensity& intensity);
  void SetDistanceAttn(const SLightDistanceAttenuation& attenuation);
  void SetAngleAttn(const SLightAngleAttenuation& attenuation);

  float GetDistanceAttnAtPoint(const CVector3f& point) const;
  float GetAngleAttnAtPoint(const CVector3f& point) const;
  float GetAttnAtPoint(const CVector3f& point) const;
  float GetAttnAtSphere(const CVector3f& center, float radius) const; // where it is brightest
  float GetInfluenceRadius() const;
  bool IsPositional() const;
  bool IsDirectional() const;
  inline void Set74(float value) { x74_ = value; }

  inline ELightType GetType() const { return mType; }
  inline const SLightColors& GetColors() const { return mColors; }
  inline const CColor4f& GetScaledColor() const { return mScaledColor; }
  inline const CVector3f& GetPosition() const { return mPosition; }
  inline const CVector3f& GetDirection() const { return mDirection; }
  inline const SLightDistanceAttenuation& GetDistanceAttn() const { return mDistanceAttn; }
  inline const SLightAngleAttenuation& GetAngleAttn() const { return mAngleAttn; }
  inline float Get74() const { return x74_; }
  // The names are guesses.
  inline const SLightIntensity& GetIntensity() const { return mIntensity; }
  inline const CAABox& GetInfluenceBounds() const { return mInfluenceBounds; }
  inline const CSphere& GetInfluenceSphere() const { return mInfluenceSphere; }

private:
  void RebuildInfluencePrimitives();

  ELightType mType;
  SLightColors mColors;
  CColor4f mScaledColor; // times the intensity
  CVector3f mPosition;
  CVector3f mDirection;
  SLightIntensity mIntensity;
  SLightDistanceAttenuation mDistanceAttn;
  SLightAngleAttenuation mAngleAttn;
  float x74_;
  CAABox mInfluenceBounds;
  CSphere mInfluenceSphere;
  bool mDistanceAttnTrivial : 1;
  bool mAngleAttnTrivial : 1;
};
CHECK_SIZEOF(CLight, 0xa4);
