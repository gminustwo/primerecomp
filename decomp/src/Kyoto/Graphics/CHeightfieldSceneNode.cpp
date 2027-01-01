#include "Kyoto/Graphics/CHeightfieldSceneNode.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CHeightfieldMaterialData.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialHeightfield.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"

CHeightfieldSceneNode::CHeightfieldSceneNode(TNodeId id, const CHeightfieldSceneNodeCreateData& createData,
                                             const rstl::ncrc_ptr< CHeightfieldSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mMaterialData(nullptr)
, mBounds(CAABox::skInvertedBox)
, mMetersPerSample(1.f)
, mElevationMin(0.f)
, mElevationRange(1.f)
, mTransform(createData.mMaterial.mTransform)
, mSampleCount(1024)
, mHeightMap(createData.mMaterial.mStore->GetObj(
      CObjectTag('TXTR', createData.mMaterial.mResourceId, createData.mMaterial.mRequesterId, nullptr)))
, mShouldDraw(false) {
  mMetersPerSample = createData.mMaterial.mMetersPerSample;
  mElevationMin = createData.mMaterial.mElevationMin;
  mElevationRange = createData.mMaterial.mElevationRange;
  mHeightMap.Lock();
  if (mHeightMap.TryToCache()) {
    mSampleCount = mHeightMap.GetLast()->GetWidth();
  }
  CMaterialInstanceDataBuilder builder;
  builder.EmplaceComplexData< CHeightfieldMaterialData >(NMaterialHeightfield::get_uniform_data_id())
      .AddTextureToken(NMaterialHeightfield::get_heightmap_id(), mHeightMap, STextureUsageInfo());
  mMaterial = builder.Finalize(NMaterialHeightfield::get_function_desc().mTypeId, TMaterialFlags());
  mMaterialData =
      static_cast< CHeightfieldMaterialData* >(mMaterial->ComplexData(NMaterialHeightfield::get_uniform_data_id()));
}

CHeightfieldSceneNode::~CHeightfieldSceneNode() {}

void CHeightfieldSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  const CHeightfieldSceneNodeData& data = static_cast< const CHeightfieldSceneNodeData& >(*mData);
  mCameraFrustum = data.mCameraFrustum;
  mTransform = data.mHeightfieldTransform;
  mMetersPerSample = data.mMetersPerSample;
  mElevationMin = data.mElevationMin;
  mElevationRange = data.mElevationRange;
  mShouldDraw = data.mShouldDraw;
  if (mShouldDraw && mGrid.first.get() == nullptr) {
    mGrid = NTerrainUtils::create_regular_grid(mSampleCount);
  }
}

void CHeightfieldSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, GetBounds())) {
    result.Add(this);
  }
}

void CHeightfieldSceneNode::Simulate(CScene& scene, float dt) {}

void CHeightfieldSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  const float size = mMetersPerSample * float(mSampleCount - 1u);
  const CAABox local(CVector3f(0.f, mElevationMin, 0.f), CVector3f(size, mElevationMin + mElevationRange, size));
  mBounds = local.GetTransformedAABox(GetTransform());
}

void CHeightfieldSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                          const CSceneRenderContext& renderContext,
                                                          CSceneRenderBins& bins) {
  if (!mShouldDraw) {
    return;
  }
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = true;
  mMaterialData->HeightfieldData().mDimensions = CHeightfieldMaterialData::MakeDimensionData(
      mMetersPerSample, float(mSampleCount), mElevationMin, mElevationRange);
  const CTransform4f& xf = GetTransform();
  mMaterialData->HeightfieldData().mUp = CVector4f(xf.Get(0, 1), xf.Get(1, 1), xf.Get(2, 1), 1.f);
  bins.Sort(kSRS_UnsortedConcurrent).AddSortEntry(SSceneRenderSortEntry(this, mBounds));
}

void CHeightfieldSceneNode::RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                          const CSceneRenderContext& renderContext,
                                                          const SSceneRenderSortEntry& entry) const {
  if (!mShouldDraw) {
    return;
  }
  const CGraphicsVertexBufferToken& vertices = *mGrid.first;
  const CGraphicsIndexBufferToken& indices = *mGrid.second;
  SMaterialDrawInfo info(EMaterialTechnique(4), renderContext.mPass, nullptr, 1, 0);
  context.TransformCache().BindModelToWorld(mTransform);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(mMaterial.get());
  const CMaterial* material = CMaterialExec::ApplyMaterial(context, instance, info);
  if (material == nullptr || !context.BindVertexBuffer(vertices) || !context.BindIndexBuffer(indices)) {
    return;
  }
  CGraphicsState state;
  state.SetFillMode(EFillMode(0));
  state.SetCullMode(kCM_None);
  state.SetDepthMode(SDepthModeState(kDM_Test));
  state.SetDepthBias(SDepthBiasState(0.f, -0.5f, 0.f));
  context.BindState(state);
  context.DrawIndexedPrimitives(kPrim_Triangles, 0, 0, indices.GetIndexCount());
  material->DetachMaterial(context, info);
  state.SetFillMode(kFM_Solid);
  state.SetCullMode(kCM_Back);
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  context.BindState(state);
}

void CHeightfieldSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                   CSceneRenderContext& renderContext,
                                                   const SSceneRenderSortEntry& entry) const {}

const CAABox& CHeightfieldSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CHeightfieldSceneNode::GetTransform() const { return mTransform; }
