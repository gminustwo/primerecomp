#include "Kyoto/Materials/FeatureBinding.hpp"

#include "Kyoto/Materials/CViewportMulticastDepthData.hpp"
#include "Kyoto/Math/CVector4i.hpp"

namespace NMaterialFeatures {

static constexpr uint kMaxCascades = 4;

CFeatureViewportMulticastDepth::CFeatureViewportMulticastDepth() {}

int CFeatureViewportMulticastDepth::SelectOption(const CMaterialInstance& material,
                                                 const TFeatureDataIds& dataIds,
                                                 const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

static inline void BindCascades(CShaderVariableBinder& binder, const CShaderVariable& var,
                                const CViewportMulticastDepthData::TVectors& vectors) {
  const uint count = vectors.size();
  BindItems(binder, var, vectors.data(), count < kMaxCascades ? count : kMaxCascades,
            sizeof(CVector4f));
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureViewportMulticastDepth) {
  if (option != kO_Cascaded) {
    return nullptr;
  }
  return MATERIAL_BIND {
    const auto* data =
        static_cast< const CViewportMulticastDepthData* >(material.GetComplexData(dataIds[0]));
    if (data == nullptr) {
      return false;
    }
    const CViewportMulticastDepthData::TVectors& scale = data->GetViewportScale();
    const CViewportMulticastDepthData::TVectors& translate = data->GetViewportTranslate();
    const uint count = scale.size();
    if (count < 1 || count > kMaxCascades || count != uint(translate.size())) {
      return false;
    }
    binder.Binder().BindVector4i(vars[kSI_CascadeCount], CVector4i(count, 0, 0, 0));
    BindCascades(binder.Binder(), vars[kSI_CascadeViewportScale], scale);
    BindCascades(binder.Binder(), vars[kSI_CascadeViewportTranslate], translate);
    return true;
  };
}

template class TFeatureDefinitionBase< CFeatureViewportMulticastDepth >;

} // namespace NMaterialFeatures
