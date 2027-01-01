#pragma once

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector4f.hpp"

class CSimpleShadowMaterialData : public CMaterialData {
public:
  CSimpleShadowMaterialData(EMaterialDataId id);

  const CVector4f& GetVertexClipBounds() const;
  void SetVertexClipBounds(const CVector4f& bounds);
  const CVector4f& GetTexcoordClipBounds() const;
  void SetTexcoordClipBounds(const CVector4f& bounds);

private:
  CVector4f mVertexClipBounds; // the lowest first
  CVector4f mTexcoordClipBounds;
};
CHECK_SIZEOF(CSimpleShadowMaterialData, 0x30);

// A plain shadow thrown onto what is below. It fades and grows with the distance.
class CProjectedSimpleShadowMaterialData : public CMaterialData {
public:
  CProjectedSimpleShadowMaterialData(EMaterialDataId id);

  const CAABox& GetShadowBounds() const;
  void SetShadowBounds(const CAABox& bounds);
  float GetOpacityMax() const;
  void SetOpacityMax(float opacity);
  const SLightDistanceAttenuation& GetOpacityAttenuation() const;
  void SetOpacityAttenuation(const SLightDistanceAttenuation& attenuation);
  float GetSizeScaleMin() const;
  void SetSizeScaleMin(float scale);
  const SLightDistanceAttenuation& GetSizeScaleAttenuation() const;
  void SetSizeScaleAttenuation(const SLightDistanceAttenuation& attenuation);

private:
  CAABox mShadowBounds;
  float mOpacityMax;
  SLightDistanceAttenuation mOpacityAttenuation;
  float mSizeScaleMin;
  SLightDistanceAttenuation mSizeScaleAttenuation;
};
CHECK_SIZEOF(CProjectedSimpleShadowMaterialData, 0x78);
