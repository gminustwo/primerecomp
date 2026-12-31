#include "Kyoto/Materials/FeatureBinding.hpp"


namespace NMaterialFeatures {

int CFeatureTexture::SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                                  const uint& available) const {
  static constexpr uint kTypeOptions = 0x7fc;
  const EMaterialDataId id = dataIds[0];
  if (!HasData(material, id) || !is_texture_material_data_id(id)) {
    return SelectNone(available);
  }
  if ((available & kTypeOptions) != 0) {
    if (const CMaterialTextureData* data = material.GetTextureData(id)) {
      int option = kO_Any;
      switch (data->GetTexture()->GetType()) {
      case kTT_1D:
        option = kO_1D;
        break;
      case kTT_2D:
        option = kO_2D;
        break;
      case kTT_3D:
        option = kO_3D;
        break;
      case kTT_Cube:
        option = kO_Cube;
        break;
      case kTT_1DArray:
        option = kO_1D_Array;
        break;
      case kTT_2DArray:
        option = kO_2D_Array;
        break;
      case kTT_2DMultiSample:
        option = kO_2D_MSAA;
        break;
      case kTT_2DMultiSampleArray:
        option = kO_2D_MSAA_Array;
        break;
      case kTT_CubeArray:
        option = kO_Cube_Array;
        break;
      }
      if (IsAvailable(available, option)) {
        return option;
      }
    }
  }
  return IsAvailable(available, kO_Any) ? kO_Any : SelectNone(available);
}

enum ETextureParts {
  kTP_Texture = 1,
  kTP_BindlessTexture = 2,
  kTP_TexCoordIndex = 4,
  kTP_SizeParams = 8,
};

static inline bool BindTextureParts(CShaderVariableBinder& binder, const CMaterialInstance& material,
                                    const TFeatureDataIds& dataIds,
                                    const rstl::memory_array< const CShaderVariable >& vars,
                                    uint parts) {
  const CMaterialTextureData* data = material.GetTextureData(dataIds[0]);
  if (data == nullptr) {
    return false;
  }
  bool result = true;
  if (parts & kTP_Texture) {
    result &= BindTextureData(binder, vars[CFeatureTexture::kSI_Texture], data);
  }
  if (parts & kTP_BindlessTexture) {
    result &= BindTextureDataBindless(binder, vars[CFeatureTexture::kSI_Texture], data);
  }
  if (parts & kTP_TexCoordIndex) {
    binder.BindInt32(vars[CFeatureTexture::kSI_TexCoordIndex], data->GetTexCoordIndex());
  }
  if (parts & kTP_SizeParams) {
    result &= BindTextureSizeParams(binder, vars[CFeatureTexture::kSI_TextureSizeParams], data);
  }
  return result;
}

// One function for each choice of what to bind.
#define BIND_TEXTURE_PARTS(Parts)                                                                  \
  MATERIAL_BIND { return BindTextureParts(binder.Binder(), material, dataIds, vars, Parts); }

MATERIAL_FEATURE_BIND_FUNC(CFeatureTexture) {
  static constexpr uint kBindless = 1 << kBF_AsBindless;
  static constexpr uint kMulti = 1 << kBF_AsMultiTexCoord;
  static constexpr uint kSize = 1 << kBF_BindTextureSizeParams;
  static constexpr uint kIgnore = 1 << kBF_IgnoreTexture;
  if (option < kO_Any || option > kO_Cube_Array) {
    return nullptr;
  }
  if (bindingFlags & kIgnore) {
    switch (bindingFlags & ~(kIgnore | kBindless)) {
    case kMulti:
      return BIND_TEXTURE_PARTS(kTP_TexCoordIndex);
    case kSize:
      return BIND_TEXTURE_PARTS(kTP_SizeParams);
    case kMulti | kSize:
      return BIND_TEXTURE_PARTS(kTP_TexCoordIndex | kTP_SizeParams);
    default:
      return nullptr;
    }
  }
  if (bindingFlags & kBindless) {
    switch (bindingFlags & ~kBindless) {
    case kMulti:
      return BIND_TEXTURE_PARTS(kTP_BindlessTexture | kTP_TexCoordIndex);
    case kSize:
      return BIND_TEXTURE_PARTS(kTP_BindlessTexture | kTP_SizeParams);
    case kMulti | kSize:
      return BIND_TEXTURE_PARTS(kTP_BindlessTexture | kTP_TexCoordIndex | kTP_SizeParams);
    default:
      return BIND_TEXTURE_PARTS(kTP_BindlessTexture);
    }
  }
  switch (bindingFlags) {
  case kMulti:
    return BIND_TEXTURE_PARTS(kTP_Texture | kTP_TexCoordIndex);
  case kSize:
    return BIND_TEXTURE_PARTS(kTP_Texture | kTP_SizeParams);
  case kMulti | kSize:
    return BIND_TEXTURE_PARTS(kTP_Texture | kTP_TexCoordIndex | kTP_SizeParams);
  default:
    return BIND_TEXTURE_PARTS(kTP_Texture);
  }
}

template class TFeatureDefinitionBase< CFeatureTexture >;

} // namespace NMaterialFeatures
