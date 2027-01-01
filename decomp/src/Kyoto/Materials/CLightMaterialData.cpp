#include "Kyoto/Materials/CLightMaterialData.hpp"

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

CLightMaterialData::SCachedLight CLightMaterialData::SCachedLight::BlackPointLight() {
  return SCachedLight(CVector3f(0.0f, 0.0f, 0.0f), CVector3f(0.0f, 0.0f, 0.0f),
                      CVector3f(0.0f, 0.0f, 0.0f), CVector4f(1.0f, 1.0f, 1.0f, 1.0f),
                      CVector2f(1.0f, 0.0f), CVector2f(1.0f, 0.0f), 0.0f);
}

void CLightMaterialData::SCachedLight::Initialize(const CTransform4f& xf, const CLight& light,
                                                  SCachedLight& out) {
  const CVector3f position = xf * light.GetPosition();
  const CVector3f direction = -xf.Rotate(light.GetDirection());
  const CColor4f& color = light.GetScaledColor();
  ::new (static_cast< void* >(&out))
      SCachedLight(CVector3f(color.GetRed(), color.GetGreen(), color.GetBlue()), position,
                   direction, light.GetDistanceAttn().mCoefficients, light.GetDistanceAttn().mScaleBias,
                   light.GetAngleAttn().mScaleBias, light.Get74());
}

CLightMaterialData::SCachedLight::SCachedLight(const CVector3f& color, const CVector3f& position,
                                               const CVector3f& direction,
                                               const CVector4f& distanceCoefficients,
                                               const CVector2f& distanceScaleBias,
                                               const CVector2f& angleScaleBias, float xc)
: mColor(color, xc)
, mPosition(position, angleScaleBias.GetX())
, mDirection(direction, angleScaleBias.GetY())
, mDistanceScaleBias(distanceScaleBias)
, x38_(0.0f, 0.0f)
, mDistanceCoefficients(distanceCoefficients) {}

CLightMaterialData::CLightMaterialData(EMaterialDataId id, uint maxLights)
: CMaterialData(id, kMDT_CPLX), mLightCount(0), mMaxLightCount(maxLights) {
  Resize(maxLights);
}

void CLightMaterialData::Resize(uint count) {
  mTypes.resize(count);
  mLights.resize(count);
}

CLightMaterialData::~CLightMaterialData() {}

void CLightMaterialData::Reset() {
  mLightCount = 0;
  mOverflowLight = CSHProbe< CVector3f, 9 >();
}

void CLightMaterialData::SetMaxLightCount(ushort count) {
  mMaxLightCount = count;
  Resize(count);
}

void CLightMaterialData::AddBlackLight() {
  mTypes[mLightCount] = kLT_Point;
  mLights[mLightCount] = SCachedLight::BlackPointLight();
  ++mLightCount;
}

void CLightMaterialData::AddLight(const CLightSceneNode* node, const CLight& light,
                                  const CTransform4f& xf) {
  if (light.GetType() != kLT_Ambient) {
    mTypes[mLightCount] = light.GetType();
    SCachedLight::Initialize(xf, light, mLights[mLightCount]);
    ++mLightCount;
  }
}

void CLightMaterialData::AddOverflowLight(const CVector3f& direction, const CColor4f& color,
                                          const CTransform4f& xf) {
  const CVector3f toLight = xf.Rotate(-direction);
  mOverflowLight.Project(toLight, CVector3f(color.GetRed(), color.GetGreen(), color.GetBlue()));
}

// The harmonics' own factors, times 1, 2/3 and 1/4: what a surface gets of light that comes from
// all around it.
void CLightMaterialData::EndOverflowLights() {
  static constexpr float kBand0 = 0.28209478f;
  static constexpr float kBand1 = 0.325735f;
  static constexpr float kBand2 = 0.2731371f;
  static constexpr float kBand2Z = 0.07884789f;
  static constexpr float kBand2XY = 0.13656855f;
  mOverflowLight[0] = mOverflowLight[0] * kBand0;
  mOverflowLight[1] = mOverflowLight[1] * kBand1;
  mOverflowLight[2] = mOverflowLight[2] * kBand1;
  mOverflowLight[3] = mOverflowLight[3] * kBand1;
  mOverflowLight[4] = mOverflowLight[4] * kBand2;
  mOverflowLight[5] = mOverflowLight[5] * kBand2;
  mOverflowLight[6] = mOverflowLight[6] * kBand2Z;
  mOverflowLight[7] = mOverflowLight[7] * kBand2;
  mOverflowLight[8] = mOverflowLight[8] * kBand2XY;
}
