#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

class CTransform4f;

// Light from everywhere.
namespace NAmbientLighting {

// From one color below to another above. The colors' places are known, which is which isn't.
struct SGradientAmbientData {
  SGradientAmbientData();
  SGradientAmbientData(const CVector3f& up, const CColor4f& color0, const CColor4f& color1);
  SGradientAmbientData(const CVector3f& up, const CColor4f& color0, const CColor4f& color1,
                       float scale);

  static SGradientAmbientData White();
  static SGradientAmbientData Black();
  void AddFlatAmbient(const CColor4f& color);
  bool IsBlack() const;

  CVector3f mUp;
  CColor4f mColor0;
  CColor4f mColor1;
};
CHECK_SIZEOF(SGradientAmbientData, 0x2c);

// From one side.
struct SFillAmbientData {
  SFillAmbientData();
  SFillAmbientData(const CVector3f& direction, const CColor4f& color);

  static SFillAmbientData Black();

  CVector3f mDirection;
  CColor4f mColor;
};
CHECK_SIZEOF(SFillAmbientData, 0x1c);

struct SDirectionalAmbientSourcePOD {
  SDirectionalAmbientSourcePOD();
  SDirectionalAmbientSourcePOD(const SGradientAmbientData& gradient, const SFillAmbientData& fill);

  CVector3f mUp;
  float xc_; // always 0
  CColor4f mColor0;
  CColor4f mColor1;
  CVector3f mFillDirection;
  float x3c_; // always 0
  CColor4f mFillColor;
};
CHECK_SIZEOF(SDirectionalAmbientSourcePOD, 0x50);

struct SFlatAmbientSourcePOD {
  SFlatAmbientSourcePOD();
  SFlatAmbientSourcePOD(const CColor4f& color);

  CColor4f mColor;
};
CHECK_SIZEOF(SFlatAmbientSourcePOD, 0x10);

class CAmbientSource {
public:
  CAmbientSource();
  CAmbientSource(const CColor4f& color);
  CAmbientSource(const SGradientAmbientData& gradient, const SFillAmbientData& fill);

  static CAmbientSource Black();
  static CAmbientSource White();
  static CAmbientSource FullBright();

  void SetGradientAmbient(const SGradientAmbientData& gradient);
  void AddFlatAmbient(const CColor4f& color);
  void SetFill(const SFillAmbientData& fill);
  bool IsBlack() const;
  void Rotate(const CTransform4f& xf);

  const SFlatAmbientSourcePOD& GetFlatPodData() const;
  const SDirectionalAmbientSourcePOD& GetDirectionalPodData() const;
  SGradientAmbientData GetGradientData() const;

private:
  SFlatAmbientSourcePOD mFlat;
  SDirectionalAmbientSourcePOD mDirectional;
};
CHECK_SIZEOF(CAmbientSource, 0x60);

} // namespace NAmbientLighting
