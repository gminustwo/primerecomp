#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/CLightMaterialData.hpp"
namespace NMaterialFeatures {

int CFeatureOverflowLight::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                             const uint& available) const {
  return SelectYesIf(HasData(material, dataIds[0]), available);
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureOverflowLight) {
  if (option == kO_Yes) {
    return MATERIAL_BIND {
      const auto* data = static_cast< const CLightMaterialData* >(material.GetComplexData(dataIds[0]));
      if (data == nullptr) {
        return false;
      }
      const CSHProbe< CVector3f, 9 >& c = data->GetOverflowLight();
      binder.Binder().BindVector4f(
          vars[kSI_OverflowCoeff_X_Y_Z_C_R],
          CVector4f(c[3].GetX(), c[1].GetX(), c[2].GetX(), c[0].GetX() - c[6].GetX()));
      binder.Binder().BindVector4f(
          vars[kSI_OverflowCoeff_X_Y_Z_C_G],
          CVector4f(c[3].GetY(), c[1].GetY(), c[2].GetY(), c[0].GetY() - c[6].GetY()));
      binder.Binder().BindVector4f(
          vars[kSI_OverflowCoeff_X_Y_Z_C_B],
          CVector4f(c[3].GetZ(), c[1].GetZ(), c[2].GetZ(), c[0].GetZ() - c[6].GetZ()));
      binder.Binder().BindVector4f(
          vars[kSI_OverflowCoeff_XY_XZ_YZ_Z2_R],
          CVector4f(c[4].GetX(), c[7].GetX(), c[5].GetX(), c[6].GetX() * 3.0f));
      binder.Binder().BindVector4f(
          vars[kSI_OverflowCoeff_XY_XZ_YZ_Z2_G],
          CVector4f(c[4].GetY(), c[7].GetY(), c[5].GetY(), c[6].GetY() * 3.0f));
      binder.Binder().BindVector4f(
          vars[kSI_OverflowCoeff_XY_XZ_YZ_Z2_B],
          CVector4f(c[4].GetZ(), c[7].GetZ(), c[5].GetZ(), c[6].GetZ() * 3.0f));
      binder.Binder().BindVector3f(vars[kSI_OverflowCoeff_X2Y2_RGB], c[8]);
      return true;
    };
  }
  return nullptr;
}

template class TFeatureDefinitionBase< CFeatureOverflowLight >;

} // namespace NMaterialFeatures
