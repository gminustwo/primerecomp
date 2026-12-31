#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CSkinningMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureSkinAnim::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  return SelectYesIf(HasData(material, id) && is_complex_material_data_id(id), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureSkinAnim) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CBaseSkinningMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const CShaderVariable& var = vars[kSI_BoneData];
      if (data->IsInstanced()) {
        const auto* instances = static_cast< const CSkinningMaterialDataInstances* >(data);
        const CSkinningMaterialData* const* end = instances->GetSkinningDataEnd();
        const CSkinningMaterialData* const* it = instances->GetSkinningDataBegin();
        for (uint first = 0; it != end; ++it) {
          const uint count = (*it)->GetBoneCount();
          if (count != 0) {
            binder.Binder().BindMem32(var, first * sizeof(CTransform4f), (*it)->GetBones(),
                                      count * sizeof(CTransform4f));
          }
          first += count;
        }
      } else {
        const auto* skin = static_cast< const CSkinningMaterialData* >(data);
        const uint count = skin->GetBoneCount();
        if (count != 0) {
          binder.Binder().BindMem32(var, 0, skin->GetBones(), count * sizeof(CTransform4f));
        }
      }
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureSkinAnim >;

} // namespace NMaterialFeatures
