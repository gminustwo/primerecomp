#include "Kyoto/Materials/NMaterialDataView_Model.hpp"

namespace NMaterialDataView_Model {

namespace {

// Drawn in place of a model's own material. The name is a guess.
class CDataViewMaterial : public TMaterial_Featured< CMaterial_Featured::kPL_Forever > {
public:
  inline CDataViewMaterial(const NMaterialArchive::SMaterialImportDesc& desc) : TMaterial_Featured(desc) {}

  bool ApplyRedirectedMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                               const NMaterialFormat::CMaterialIdentifierRuntime&,
                               SMaterialDrawInfo& info) const override {
    return CMaterial_Featured::ApplyMaterial(context, params, info);
  }
};

} // namespace

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x7405a780, 0x310a, 0x4b1a, 0x80, 0x27, 0xc8, 0x3f, 0x5f, 0x55, 0x75, 0x89);
  static const SFeaturedMaterialFunctionDesc< CDataViewMaterial > skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_scalar_view_data_id() { return kMDI_RCH0; }
EMaterialDataId get_color_view_data_id() { return kMDI_CCH0; }
EMaterialDataId get_texture_view_data_id() { return kMDI_TCH2; }
EMaterialDataId get_texture_layered_data_id() { return kMDI_XCH0; }
EMaterialDataId get_texel_density_texture_data_id() { return kMDI_TCH3; }
EMaterialDataId get_texture_view_mode_data_id() { return kMDI_ICH1; }
EMaterialDataId get_output_mode_data_id() { return kMDI_ICH2; }

} // namespace NMaterialDataView_Model
