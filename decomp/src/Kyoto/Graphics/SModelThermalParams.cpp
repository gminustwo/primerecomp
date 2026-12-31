#include "Kyoto/Graphics/SModelThermalParams.hpp"

#include "Kyoto/Math/CMath.hpp"

SModelThermalParams::SModelThermalParams(float heat, float bias, EThermalMaterial material,
                                         const rstl::optional_object< CVector4f >& x)
: mHeat(heat), mBias(bias), mMaterial(material), xc_(x) {}

SModelThermalParams SModelThermalParams::DefaultOriginal() {
  return SModelThermalParams(1.f, 0.f, kTM_Original, rstl::optional_object< CVector4f >());
}

SModelThermalParams SModelThermalParams::DefaultOverride() {
  return SModelThermalParams(1.f, 0.f, kTM_Override, rstl::optional_object< CVector4f >());
}

SModelThermalParams SModelThermalParams::OverrideWithThermalHeat(float alpha, float heat) {
  return SModelThermalParams(CMath::NeonMin(heat, 1.f) * alpha, CMath::NeonMax(heat - 1.f, -0.1f), kTM_Override,
                             rstl::optional_object< CVector4f >());
}
