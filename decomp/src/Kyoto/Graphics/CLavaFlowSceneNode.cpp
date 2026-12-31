#include "Kyoto/Graphics/CLavaFlowSceneNode.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/Materials/NMaterialLavaFlow.hpp"

CLavaFlowSceneNode::CLavaFlowSceneNode(CScene& scene, TNodeId id, const CLavaFlowSceneNodeCreateData& createData,
                                       const rstl::ncrc_ptr< CLavaFlowSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mModel(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mAreaId)
, mBounds(CAABox::skInvertedBox)
, mTime(0.f)
, mPeriod(CMath::FastMax(0.001f, createData.mPeriod))
, x150_(createData.x7c_)
, x154_(createData.x78_)
, x158_(FastReciprocalF(CMath::NeonMax(createData.x80_, 0.001f)))
, mMaterialReady(false) {
  SetupMaterialData(createData);
  UpdateModelReadiness(scene);
  UpdateMaterialReadiness();
}

void CLavaFlowSceneNode::SetupMaterialData(const CLavaFlowSceneNodeCreateData& createData) {
  if (mMaterial.get() != nullptr) {
    return;
  }
  typedef TCachedToken< CGraphicsTextureToken > TTexture;
  const TTexture pattern(createData.mStore->GetObj(
      NTextureFormat::build_texture_tag(createData.mPatternMap, createData.mAreaId)));
  const TTexture flow(createData.mStore->GetObj(
      NTextureFormat::build_texture_tag(createData.mFlowMap, createData.mAreaId)));
  const TTexture gradient(createData.mStore->GetObj(
      NTextureFormat::build_texture_tag(createData.mGradientMap, createData.mAreaId)));
  const TTexture temperature(createData.mStore->GetObj(
      NTextureFormat::build_texture_tag(createData.mTemperatureMap, createData.mAreaId)));
  const STextureUsageInfo gradientUsage(0, ETextureFilter(1), ETextureWrap(0), ETextureWrap(0), ETextureWrap(0),
                                        kTB_None);
  const CColor4f params0(createData.mPeriod, createData.x74_, 0.f, 1.f);
  const CColor4f params2(createData.x84_, 0.f, 0.f, 0.f);
  CMaterialInstanceDataBuilder builder;
  builder.AddColor(NMaterialLavaFlow::get_params0_id(), params0)
      .AddColor(NMaterialLavaFlow::get_params2_id(), params2)
      .AddTextureToken(NMaterialLavaFlow::get_pattern_map_id(), pattern, STextureUsageInfo())
      .AddTextureToken(NMaterialLavaFlow::get_flow_map_id(), flow, STextureUsageInfo())
      .AddTextureToken(NMaterialLavaFlow::get_gradient_map_id(), gradient, gradientUsage)
      .AddTextureToken(NMaterialLavaFlow::get_temperature_map_id(), temperature, STextureUsageInfo());
  mMaterial = builder.Finalize(NMaterialLavaFlow::get_function_desc().mTypeId, TMaterialFlags());
}

void CLavaFlowSceneNode::UpdateModelReadiness(CScene& scene) { mModel.UpdateModelReadiness(scene, nullptr); }

void CLavaFlowSceneNode::UpdateMaterialReadiness() {
  if (!mMaterialReady) {
    mMaterialReady = mMaterial->IsReady();
  }
}

CLavaFlowSceneNode::~CLavaFlowSceneNode() {}

void CLavaFlowSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  const CLavaFlowSceneNodeData& data = static_cast< const CLavaFlowSceneNodeData& >(*mData);
  mModel.SetTransform(data.mTransform);
  if (CColor4f* const params = mMaterial->Color(NMaterialLavaFlow::get_params0_id())) {
    params->SetBlue(data.mGradientMin);
    params->SetAlpha(data.mGradientMax);
  }
}

void CLavaFlowSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  const float time = mTime + dt;
  mTime = time - mPeriod * float(int(time * FastReciprocalF(mPeriod)));
}

void CLavaFlowSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  UpdateModelReadiness(scene);
  UpdateMaterialReadiness();
  if (mModel.IsReady()) {
    mBounds = mModel.GetBounds();
  }
}

void CLavaFlowSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mBounds);
  if (x31_2_) {
    bins.Sort(kSRS_UnsortedConcurrent).AddSortEntry(SSceneRenderSortEntry(this, 0, 0.f, mBounds));
  }
}

void CLavaFlowSceneNode::RenderUnsortedEntryConcurrent(const CScene&, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       const SSceneRenderSortEntry&) const {
  if (!mModel.IsReady() || !mMaterialReady) {
    return;
  }
  CModelRenderUtil::BindOpaqueMeshState(context, kCF_Greater, kDWE_Enabled);
  CMaterialInstance instance;
  instance.Append(mMaterial.get());
  const TMaterialInstanceData_TypedSingle< CMaterialColorData > params(
      skUnknownMaterialId, TMaterialFlags(), NMaterialLavaFlow::get_params1_id(),
      CColor4f(mTime, x150_, x154_, x158_));
  instance.Append(&params);
  const CModelRenderState state;
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &state, nullptr, nullptr, 1, 0);
  mModel.RenderAllNoState(context, drawContext, 0);
}

const CAABox& CLavaFlowSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CLavaFlowSceneNode::GetTransform() const { return mModel.GetTransform(); }
