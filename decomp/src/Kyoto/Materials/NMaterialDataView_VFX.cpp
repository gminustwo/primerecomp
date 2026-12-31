#include "Kyoto/Materials/NMaterialDataView_VFX.hpp"

#include "Kyoto/Materials/NMaterialParticle.hpp"
#include "rstl/vector.hpp"

namespace NMaterialDataView_VFX {

namespace {

// Drawn in place of an effect's own material. The name is a guess.
class CDataViewMaterial : public TMaterial_Featured< CMaterial_Featured::kPL_Forever > {
public:
  inline CDataViewMaterial(const NMaterialArchive::SMaterialImportDesc& desc) : TMaterial_Featured(desc) {
    mTypes.reserve(4);
    mTypes.push_back(NMaterialParticle::get_swoosh_function_desc().mTypeId);
    mTypes.push_back(NMaterialParticle::get_sprite_function_desc().mTypeId);
    mTypes.push_back(NMaterialParticle::get_vecsprite_function_desc().mTypeId);
    mTypes.push_back(NMaterialParticle::get_quad_function_desc().mTypeId);
  }

  bool ApplyRedirectedMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                               const NMaterialFormat::CMaterialIdentifierRuntime&,
                               SMaterialDrawInfo& info) const override {
    return CMaterial_Featured::ApplyMaterial(context, params, info);
  }

private:
  rstl::vector< CGuid > mTypes; // the materials it stands in for
};

} // namespace

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xbacb054a, 0x0a60, 0x4f94, 0xa8, 0x83, 0xe8, 0x7b, 0x71, 0x92, 0x0c, 0x1a);
  static const SFeaturedMaterialFunctionDesc< CDataViewMaterial > skDesc(skTypeId);
  return skDesc;
}

} // namespace NMaterialDataView_VFX
