#include "Kyoto/Materials/CMaterial.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CShaderMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialSharedBufferCache.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"

CMaterialParams::CMaterialParams(const CMaterialInstance& instance) : mInstance(&instance) {}

CMaterial::CMaterial(const CGuid& type)
: mType(type)
, mSharedBufferCache(rstl::make_ncrc_ptr< CMaterialSharedBufferCache >(
      CMaterialSharedBufferCache::kS_Material, CMaterialExec::GlobalSharedBufferCache())) {}

CMaterial::~CMaterial() {}

bool CMaterial::ExportInvalidMaterialPermutations(const CMaterialParams&,
                                                  NMaterialFormat::SMaterialIdentifier&) {
  return false;
}

bool CMaterial::ApplyIdentifiedMaterial(CGraphicsDeviceContext&, const CMaterialParams&,
                                        const NMaterialFormat::CMaterialIdentifierRuntime&,
                                        SMaterialDrawInfo&) const {
  return false;
}

bool CMaterial::ApplyRedirectedMaterial(CGraphicsDeviceContext& context,
                                        const CMaterialParams& params,
                                        const NMaterialFormat::CMaterialIdentifierRuntime&,
                                        SMaterialDrawInfo& info) const {
  return ApplyMaterial(context, params, info);
}

bool CMaterial::DetachMaterial(CGraphicsDeviceContext& context, SMaterialDrawInfo& info) const {
  if (info.mPreviousState.valid()) {
    context.BindExplicitState(*info.mPreviousState);
    info.mPreviousState.clear();
  }
  context.UnBindShaderInstance();
  return true;
}

bool CMaterial::BuildIdentifierFromLoadedMaterial(
    NMaterialFormat::SMaterialIdentifier& identifier) const {
  identifier.mMaterialId = skInvalidMaterialId;
  return true;
}

int CMaterial::AlterPermutationReferenceCounts(const NMaterialFormat::CMaterialIdentifierRuntime&,
                                               int, uint*,
                                               const rstl::optional_object< float, true >&) {
  return 0;
}

bool CMaterial::FlushUnusedPermutations() { return true; }

bool CMaterial::ApplyShader(CGraphicsDeviceContext& context, const CShaderIdentifier&,
                            CShader& shader, const CMaterialParams& params) const {
  return context.BindShader(shader) &&
         context.BindShaderInstance(shader, CShaderMaterial(params.GetInstance()));
}
