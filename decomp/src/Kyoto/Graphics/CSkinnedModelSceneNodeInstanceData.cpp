#include "Kyoto/Graphics/CSkinnedModelSceneNodeInstanceData.hpp"

#include "Kyoto/Graphics/CInstanceBuffer.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CRenderSkinnedModel.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "rstl/reserve_by_doubling.hpp"

CSkinnedModelSceneNode::CSceneRenderInstanceData::CSceneRenderInstanceData(NRenderMemory::TAllocator& alloc)
: mNodes(NRenderMemory::TReferenceAllocator(alloc))
, mSkinning(NRenderMemory::TReferenceAllocator(alloc))
, mStartsDraw(NRenderMemory::TReferenceAllocator(alloc))
, mSkinningData(skUnknownMaterialId, TMaterialFlags(0x88), CSkinningMaterialDataInstances(EMaterialDataId(0x5d)))
, mFirstInstance(0)
, mDrawBegin(0)
, mDrawEnd(0)
, mSkinningBound(false)
, mModel(nullptr)
, mStates(0) {}

CSkinnedModelSceneNode::CSceneRenderInstanceData::~CSceneRenderInstanceData() {}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::AddInstance(const CSkinnedModelSceneNode* node) {
  rstl::reserve_by_doubling(mNodes, ulong(mNodes.size()) + 1, 1);
  mNodes.push_back(node);
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::SetVisibilityState(const CRenderSkinnedModel* model,
                                                                          uint states) {
  mModel = model;
  mStates = states;
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::MergeData(const ISceneRenderInstanceData& other) {
  const CSceneRenderInstanceData& from = static_cast< const CSceneRenderInstanceData& >(other);
  mNodes.insert_into(mNodes.end(), ulong(from.mNodes.size()), from.mNodes.begin());
  SetVisibilityState(from.mModel, from.mStates);
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::PrepareStreamSpace(const CSceneRenderInstancedParams& params,
                                                                          CInstanceBuffer& buffer) {
  buffer.AccumulateRequiredSpace(0, buffer.GetStride(0) * mNodes.size());
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::FinalizeStream(const CSceneRenderInstancedParams& params,
                                                                      CInstanceBuffer& buffer) {
  mFirstInstance = buffer.GetCurrentInstanceOffset(0);
  mVertexBuffer = buffer.GetInstanceBuffer();
  mSkinning.reserve(uint(mNodes.size()));
  mStartsDraw.reserve(ulong(mNodes.size()));

  NRenderInstanced::CSerializationHelper helper(nullptr, mNodes[0]->mInstanceDesc->mFunctions);
  helper.PrepareModelBufferForWrite(buffer, mNodes.size());
  uint bones = 0;
  for (int i = 0; i < mNodes.size(); ++i) {
    const CSkinnedModelSceneNode* node = mNodes[i];
    NRenderInstanced::SInstanceData* data =
        reinterpret_cast< NRenderInstanced::SInstanceData* >(helper.Info().BufferDataBytes(node->mTransformSlot));
    const CSkinningMaterialData* skinning = node->mRenderable.GetSkinningData();
    node->SerializeBaseInstancingData(*data, *skinning, bones);
    mSkinning.push_back(skinning);
    mStartsDraw.push_back(data->mFirstBone == 0);
    helper.SerializeForInstance(node->mInstanceDesc->mContexts, i);
    helper.IncrementBuffersForInstance();
  }
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::BeginDraw(CGraphicsDeviceContext& context) {
  mDrawBegin = 0;
  mDrawEnd = 0;
  SetupSkinningRangeData();
  BindCachedSkinningData(context);
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::SetupSkinningRangeData() {
  const int begin = mDrawBegin;
  mDrawEnd = begin;
  do {
    ++mDrawEnd;
  } while (mDrawEnd < mNodes.size() && !mStartsDraw[ulong(long(mDrawEnd))]);
  mSkinningData.Data().SetSkinningDataRange(mSkinning.data() + begin, mSkinning.data() + mDrawEnd);
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::BindCachedSkinningData(CGraphicsDeviceContext& context) {
  UnbindCachedSkinningData(context);
  TMaterialDataMask mask;
  mask.SetAll();
  CMaterialExec::BindCachedMaterialData(context, CMaterialInstance({&mSkinningData}), mask);
  mSkinningBound = true;
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::EndDraw(CGraphicsDeviceContext& context) {
  UnbindCachedSkinningData(context);
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::UnbindCachedSkinningData(CGraphicsDeviceContext& context) {
  if (mSkinningBound) {
    TMaterialDataMask mask;
    mask.SetAll();
    CMaterialExec::UnbindCachedMaterialData(context, CMaterialInstance({&mSkinningData}), mask);
    mSkinningBound = false;
  }
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::SetupInstanceMaterialData(CMaterialInstance& instance) {
  instance.Append(&mSkinningData);
}

void CSkinnedModelSceneNode::CSceneRenderInstanceData::SetupInstanceVertexData(SMaterialDrawInfo& info) {
  info.SetInstanceData(mVertexBuffer.get(), uint(mDrawEnd - mDrawBegin), mFirstInstance + mDrawBegin);
}

bool CSkinnedModelSceneNode::CSceneRenderInstanceData::SetupNextDraw(CGraphicsDeviceContext& context) {
  mDrawBegin = mDrawEnd;
  if (mDrawBegin >= mNodes.size()) {
    return false;
  }
  SetupSkinningRangeData();
  BindCachedSkinningData(context);
  return true;
}

uint CSkinnedModelSceneNode::CSceneRenderInstanceData::GetInstanceCount() const { return uint(mNodes.size()); }

bool CSkinnedModelSceneNode::CSceneRenderInstanceData::ShouldRenderMesh(uint mesh) const {
  return mModel->IsMeshVisible(ushort(mesh), mStates);
}
