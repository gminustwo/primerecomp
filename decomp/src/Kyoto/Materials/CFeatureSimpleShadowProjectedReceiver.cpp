#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CSimpleShadowMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureSimpleShadowProjectedReceiver::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  return SelectYesIf(HasData(material, dataIds[0]), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureSimpleShadowProjectedReceiver) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CProjectedSimpleShadowMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const CAABox& bounds = data->GetShadowBounds();
      const float opacityMax = data->GetOpacityMax();
      const SLightDistanceAttenuation& opacity = data->GetOpacityAttenuation();
      const float sizeMin = data->GetSizeScaleMin();
      const SLightDistanceAttenuation& size = data->GetSizeScaleAttenuation();
      const CVector3f opacityRange(opacity.mScaleBias.GetX(), opacity.mScaleBias.GetY(), opacityMax);
      const CVector3f sizeRange(size.mScaleBias.GetX(), size.mScaleBias.GetY(), sizeMin);
      binder.Binder().BindVector3f(vars[kSI_ShadowBoundsMin], bounds.GetMinPoint());
      binder.Binder().BindVector3f(vars[kSI_ShadowBoundsMax], bounds.GetMaxPoint());
      binder.Binder().BindVector3f(vars[kSI_OpacityRangeParams], opacityRange);
      binder.Binder().BindVector4f(vars[kSI_OpacityAttenuationParams], opacity.mCoefficients);
      binder.Binder().BindVector3f(vars[kSI_SizeScaleRangeParams], sizeRange);
      binder.Binder().BindVector4f(vars[kSI_SizeScaleAttenuationParams], size.mCoefficients);
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureSimpleShadowProjectedReceiver >;

} // namespace NMaterialFeatures
