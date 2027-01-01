#include "MetroidPrime/NGameMaterialDataOverride.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDepthBiasOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialDataOverride.hpp"

// By the script's choice. All five are numbers of textures.
static const EMaterialDataId skTextureIds[] = {kMDI_DIFT, kMDI_NMAP, kMDI_SPCT, kMDI_ICAN, kMDI_REFS};

// Room is doubled here before the vector does it again itself.
static inline void add_texture(rstl::vector< SRenderMaterialTextureOverrideData >& textures, EMaterialDataId id,
                               const CObjectId& texture, uint texCoordIndex) {
  const ulong count = textures.size() + 1;
  if (count > ulong(textures.capacity())) {
    ulong room = textures.capacity() != 0 ? textures.capacity() * 2 : 1;
    while (room < count) {
      room *= 2;
    }
    textures.reserve(room);
  }
  textures.push_back(SRenderMaterialTextureOverrideData(id, texture, texCoordIndex));
}

void NGameMaterialDataOverride::make_render_material_override_data(
    const CGameObjectComponent&, SRenderMaterialOverrideData* result,
    const TSLdrVector< SLdrMaterialDataOverride >& overrides) {
  for (int i = 0; i < int(overrides.size()); ++i) {
    const SLdrMaterialDataOverride& item = overrides[i];
    if (item.mMaterialDataOverrideType == 0) {
      if (item.x0_ != gkInvalidAssetId) {
        add_texture(result->mTextures, skTextureIds[item.mMaterialDataOverrideTexture2DChoice], item.x0_, item.x38_);
      }
    } else if (item.mMaterialDataOverrideType == 1) {
      if (item.x20_ != gkInvalidAssetId) {
        add_texture(result->mTextures, kMDI_REFL, item.x20_, 0);
      }
    }
  }
}

namespace NGameDepthBiasOverrideData {
void make_depth_bias_override_data(const CGameObjectComponent&, SRenderDepthBiasOverrideData* result,
                                   const SLdrDepthBiasOverride& depthBias) {
  const float bias = AsReal(depthBias.x0_);
  if (__builtin_fabsf(bias) < 0.00001f) {
    result->x0_.clear();
  } else {
    result->x0_ = bias;
  }
}
} // namespace NGameDepthBiasOverrideData
