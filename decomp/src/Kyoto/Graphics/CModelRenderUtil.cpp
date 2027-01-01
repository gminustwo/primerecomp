#include "Kyoto/Graphics/CModelRenderUtil.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"

void CModelRenderUtil::SetupPreRenderForContextFlags(CSceneRenderBins& bins, NMaterialInstance::TTraits traits) {
  if (traits.Has(NMaterialInstance::kT_1)) {
    bins.Flags().Set(NSceneRenderContext::kF_ReadsColor, true);
  }
  if (traits.Has(NMaterialInstance::kT_2)) {
    bins.Flags().Set(NSceneRenderContext::kF_ReadsDepth, true);
  }
}

static inline void bind_mesh_state(CGraphicsDeviceContext& context, ECompareFunction compare,
                                   EDepthWriteEnabled depthWrite, EBlendMode blendMode) {
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDTE_Enabled, compare, depthWrite));
  state.SetBlendMode(SBlendModeState(blendMode));
  context.BindState(state);
}

void CModelRenderUtil::BindOpaqueMeshState(CGraphicsDeviceContext& context, ECompareFunction compare,
                                           EDepthWriteEnabled depthWrite) {
  bind_mesh_state(context, compare, depthWrite, kBM_Opaque);
}

void CModelRenderUtil::BindTransparentMeshState(CGraphicsDeviceContext& context, ECompareFunction compare) {
  bind_mesh_state(context, compare, kDWE_Disabled, kBM_Alpha);
}

void CModelRenderUtil::BindAdditiveMeshState(CGraphicsDeviceContext& context, ECompareFunction compare) {
  bind_mesh_state(context, compare, kDWE_Disabled, kBM_Add);
}

void CModelRenderUtil::BindAdditiveAlphaMeshState(CGraphicsDeviceContext& context, ECompareFunction compare) {
  bind_mesh_state(context, compare, kDWE_Disabled, kBM_Additive);
}

void CModelRenderUtil::DisableColorWrite(CGraphicsDeviceContext& context) {
  CGraphicsState state;
  state.SetColorMask(SColorMaskState::NoColorWrite(0xff));
  context.BindState(state);
}

void CModelRenderUtil::EnableColorWrite(CGraphicsDeviceContext& context) {
  CGraphicsState state;
  state.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  context.BindState(state);
}
