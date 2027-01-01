#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"

using NModelFormat::EMeshClass;

CModelRenderableDrawHelper::CModelRenderableDrawHelper(CGraphicsDeviceContext& context,
                                                       const CModelRenderableDrawContext& drawContext)
: CModelRenderableDrawHelper(context, *drawContext.mRenderContext, &drawContext.mInstance,
                             ECompareFunction(drawContext.mState->x4_),
                             drawContext.mState->mOverrides & CModelRenderState::kOM_NoDepthWrite ? kDWE_Disabled
                                                                                                 : kDWE_Enabled,
                             drawContext.mNoDepthFx, drawContext.mKeepGfxState,
                             drawContext.mBounds.valid() ? &*drawContext.mBounds : nullptr) {}

CModelRenderableDrawHelper::CModelRenderableDrawHelper(CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       const CMaterialInstance* instance, ECompareFunction compare,
                                                       EDepthWriteEnabled depthWrite, bool noDepthFx,
                                                       bool keepGfxState, const CAABox* bounds)
: mContext(context)
, mRenderContext(renderContext)
, mSortedMeshClasses(BuildSortedMeshClassMask(renderContext))
, mCullMode(context.GetBoundState().GetCullMode())
, mCompare(compare)
, mDepthWrite(depthWrite)
, mBounds(bounds)
, mLinkState(mInstance.GetState())
, mMeshClass(NModelFormat::kMC_Invalid)
, mTwoSided(false)
, mVertexBlend(false)
, mNoDepthFx(noDepthFx)
, mKeepGfxState(keepGfxState) {
  mInstance.Append(instance);
  mLinkState = mInstance.GetState();
}

ushort CModelRenderableDrawHelper::BuildSortedMeshClassMask(const CSceneRenderContext& renderContext) {
  const NSceneRenderContext::TFlags flags = renderContext.mBins.GetFlags();
  uint mask = 1 << NModelFormat::kMC_Opaque | 1 << NModelFormat::kMC_Masked | 1 << NModelFormat::kMC_Additive;
  if (flags.Has(NSceneRenderContext::kF_DrawTransparent)) {
    mask |= 1 << NModelFormat::kMC_Transparent;
  }
  if (!flags.Has(NSceneRenderContext::kF_DrawAdditive)) {
    mask &= ~(1 << NModelFormat::kMC_Additive);
  }
  return mask;
}

CModelRenderableDrawHelper::~CModelRenderableDrawHelper() {
  CGraphicsState state;
  state.SetCullMode(ECullMode(mCullMode));
  mContext.BindState(state);
}

EMeshClass CModelRenderableDrawHelper::GetForcedAlphaMeshClassEquivalent(EMeshClass meshClass) {
  return meshClass == NModelFormat::kMC_Additive ? NModelFormat::kMC_Additive : NModelFormat::kMC_Transparent;
}

void CModelRenderableDrawHelper::SetupStateForMesh_Unsorted(const CRenderModel& model, ushort mesh,
                                                            bool allowVertexBlend) {
  SetupStateForMesh_Unsorted(model.GetMeshClass(mesh), model.IsMeshTwoSided(mesh),
                             model.GetMeshes()[mesh].GetFlags().GetBits() & uint(allowVertexBlend) & 1);
}

void CModelRenderableDrawHelper::SetupStateForMesh_Unsorted(EMeshClass meshClass, bool twoSided, bool vertexBlend) {
  if (mMeshClass != meshClass || mVertexBlend != vertexBlend) {
    mMeshClass = meshClass;
    mVertexBlend = vertexBlend;
    mInstance.RestoreState(mLinkState);
    SetupGfxStateForUnsortedMeshClass(meshClass);
    SetupMtrlLinksForUnsortedMeshClass(meshClass, vertexBlend);
  }
  if (mTwoSided != twoSided) {
    mTwoSided = twoSided;
    SetupTwoSidedState(twoSided);
  }
}

void CModelRenderableDrawHelper::SetupGfxStateForUnsortedMeshClass(EMeshClass meshClass) {
  if (mKeepGfxState) {
    return;
  }
  if (meshClass == NModelFormat::kMC_Opaque || meshClass == NModelFormat::kMC_Masked) {
    CModelRenderUtil::BindOpaqueMeshState(mContext, mCompare, mDepthWrite);
  }
}

void CModelRenderableDrawHelper::SetupMtrlLinksForUnsortedMeshClass(EMeshClass meshClass, bool vertexBlend) {
  if (meshClass == NModelFormat::kMC_Masked && vertexBlend) {
    TMaterialFlags flags;
    flags.Set(kMF_MF1E, true);
    static const CMaterialInstanceData_Query sVertexBlendQuery(skUnknownMaterialId, flags);
    mInstance.Append(&sVertexBlendQuery);
  }
}

void CModelRenderableDrawHelper::SetupTwoSidedState(bool twoSided) {
  CGraphicsState state;
  state.SetCullMode(GetCullMode(twoSided));
  mContext.BindState(state);
}

void CModelRenderableDrawHelper::SetupStateForMesh_Sorted(EMeshClass meshClass, bool twoSided, const CAABox& bounds) {
  if (mMeshClass != meshClass) {
    mMeshClass = meshClass;
    mInstance.RestoreState(mLinkState);
    SetupGfxStateForSortedMeshClass(meshClass);
    SetupMtrlLinksForSortedMeshClass(meshClass);
    SetupDepthFXForSortedMeshClass(meshClass, bounds);
  }
  if (mTwoSided != twoSided) {
    mTwoSided = twoSided;
    SetupTwoSidedState(twoSided);
  }
}

void CModelRenderableDrawHelper::SetupGfxStateForSortedMeshClass(EMeshClass meshClass) {
  if (mKeepGfxState) {
    return;
  }
  switch (meshClass) {
  case NModelFormat::kMC_Additive:
    CModelRenderUtil::BindAdditiveAlphaMeshState(mContext, mCompare);
    break;
  case NModelFormat::kMC_Transparent:
    CModelRenderUtil::BindTransparentMeshState(mContext, mCompare);
    break;
  default:
    break;
  }
}

void CModelRenderableDrawHelper::SetupMtrlLinksForSortedMeshClass(EMeshClass) {}

void CModelRenderableDrawHelper::SetupDepthFXForSortedMeshClass(EMeshClass meshClass, const CAABox& bounds) {
  SetupDepthFXForSortedMeshClass(meshClass, bounds, mInstance);
}

void CModelRenderableDrawHelper::SetupStateForMesh_ForcedSorted(EMeshClass meshClass, bool twoSided,
                                                                const CAABox& bounds) {
  SetupStateForMesh_Sorted(GetForcedAlphaMeshClassEquivalent(meshClass), twoSided, bounds);
}

void CModelRenderableDrawHelper::SetupDepthFXForSortedMeshClass(EMeshClass meshClass, const CAABox& bounds,
                                                                CMaterialInstance& instance) {
  if (mNoDepthFx) {
    return;
  }
  switch (meshClass) {
  case NModelFormat::kMC_Additive:
    NDepthFx::inject_volumetric_depth_fx_data_additive(mRenderContext, mBounds != nullptr ? *mBounds : bounds,
                                                       instance);
    NDepthFx::inject_analytic_depth_fx_data_additive(mRenderContext, instance);
    break;
  case NModelFormat::kMC_Transparent:
    NDepthFx::inject_volumetric_depth_fx_data(mRenderContext, mBounds != nullptr ? *mBounds : bounds, instance);
    NDepthFx::inject_analytic_depth_fx_data(mRenderContext, instance);
    break;
  default:
    break;
  }
}

void CModelRenderableDrawHelper::SetupDepthWrite(EDepthWriteEnabled depthWrite) {
  mDepthWrite = depthWrite;
}
