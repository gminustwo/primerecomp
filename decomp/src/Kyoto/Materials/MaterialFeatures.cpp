#include "Kyoto/Materials/MaterialFeatures.hpp"

#include "Kyoto/Materials/FeatureBinding.hpp"
#include "Kyoto/Materials/GraphicsTokenMocks.hpp"
#include "rstl/new.hpp"

namespace NMaterialFeatures {

int NFeatureEnumFlag::select_option(uint mask, const CMaterialInstance& material,
                                    const TFeatureDataIds& dataIds, const uint& available) {
  const int* value = material.GetInt(dataIds[0]);
  return SelectYesIf(value != nullptr && (uint(*value) & mask) != 0, available);
}

int NFeatureEnumOption::select_option(const CMaterialInstance& material,
                                      const TFeatureDataIds& dataIds, const uint& available) {
  const int* value = material.GetInt(dataIds[0]);
  // 32 gets through, though available has no bit for it.
  if (value == nullptr || uint(*value) > 32 || !IsAvailable(available, uint(*value))) {
    return -1;
  }
  return *value;
}

int NFeatureMaterialFlag::select_option(EMaterialFlag flag, const CMaterialInstance& material,
                                        const TFeatureDataIds& dataIds, const uint& available) {
  return SelectYesIf(material.GetFlags().Has(flag), available);
}

bool is_int_material_data_id(EMaterialDataId id) { return id >= kMDI_SHID && id <= kMDI_ICH2; }

bool is_int4_material_data_id(EMaterialDataId id) { return id >= kMDI_AUVI && id <= kMDI_ECH0; }

bool is_float_material_data_id(EMaterialDataId id) { return id >= kMDI_OPCS && id <= kMDI_RCH2; }

bool is_float4_material_data_id(EMaterialDataId id) { return id >= kMDI_DIFC && id <= kMDI_HOTP; }

bool is_float4x4_material_data_id(EMaterialDataId id) {
  return id >= kMDI_PXFM && id <= kMDI_MCH0;
}

bool is_texture_material_data_id(EMaterialDataId id) { return id >= kMDI_CBUF && id <= kMDI_TCH5; }

bool is_complex_material_data_id(EMaterialDataId id) { return id >= kMDI_BCRL && id <= kMDI_XCH1; }

bool is_texture_layered_material_data_id(EMaterialDataId id) {
  return id >= kMDI_BCRL && id <= kMDI_NRML;
}

bool is_debug_material_data_id(EMaterialDataId id) { return id == kMDI_Debug; }

rstl::ncrc_ptr< CGraphicsTextureToken > build_mock_texture(ETextureType type) {
  EMultiSample multiSample = kMS_1;
  uint depth = 1;
  switch (type) {
  case kTT_Cube:
  case kTT_CubeArray:
    depth = 6;
    break;
  case kTT_2DMultiSample:
  case kTT_2DMultiSampleArray:
    multiSample = kMS_2;
    break;
  default:
    break;
  }
  return rstl::ncrc_ptr< CGraphicsTextureToken >(NEW NMaterialUtil::CGraphicsTextureToken_Mock(
      type, ETextureFormat(12), multiSample, 1, 1, depth, 1));
}

rstl::ncrc_ptr< CGraphicsTextureSampler > build_mock_sampler() {
  return rstl::ncrc_ptr< CGraphicsTextureSampler >(NEW CGraphicsTextureSampler());
}

rstl::ncrc_ptr< CGraphicsStorageBufferToken > build_mock_storage_buffer() {
  return rstl::ncrc_ptr< CGraphicsStorageBufferToken >(
      NEW NMaterialUtil::CGraphicsStorageBufferToken_Mock());
}

} // namespace NMaterialFeatures
