#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CStorageBufferMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureStorageBuffer::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  return SelectYesIf(HasData(material, dataIds[0]), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureStorageBuffer) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const CShaderVariable& var = vars[kSI_Value];
      const auto* data = static_cast< const CStorageBufferMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr || data->GetBuffer() == nullptr) {
        return false;
      }
      binder.Binder().BindStorageBuffer(var, *data->GetBuffer());
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureStorageBuffer >;

// Here because it is one of them: only the name differs.
CFourCC CFeatureBakedLightingProbeBuffer::GetFeatureType() const {
  return TType::Get();
}

} // namespace NMaterialFeatures
