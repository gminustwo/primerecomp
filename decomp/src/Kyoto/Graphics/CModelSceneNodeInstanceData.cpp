#include "Kyoto/Graphics/CModelSceneNodeInstanceData.hpp"

#include "Kyoto/Graphics/CInstanceBuffer.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"

CModelSceneNode::CSceneRenderInstanceData::CSceneRenderInstanceData(NRenderMemory::TAllocator& alloc)
: CSceneRenderInstanceData(alloc, 1) {}

CModelSceneNode::CSceneRenderInstanceData::CSceneRenderInstanceData(NRenderMemory::TAllocator& alloc,
                                                                    uint bufferCount)
: mNodes(NRenderMemory::TReferenceAllocator(alloc))
, mFirstInstance(0)
, mInstanceCount(0)
, mBufferCount(bufferCount)
, mSegments(bufferCount, TSegments(NRenderMemory::TReferenceAllocator(alloc))) {}

CModelSceneNode::CSceneRenderInstanceData::~CSceneRenderInstanceData() {}

void CModelSceneNode::CSceneRenderInstanceData::MergeData(const ISceneRenderInstanceData& other) {
  const CSceneRenderInstanceData& from = static_cast< const CSceneRenderInstanceData& >(other);
  mNodes.insert(mNodes.end(), from.mNodes.begin(), from.mNodes.end());
  for (int i = 0; i < mSegments.size(); ++i) {
    mSegments[i].insert(mSegments[i].end(), from.mSegments[i].begin(), from.mSegments[i].end());
  }
}

void CModelSceneNode::CSceneRenderInstanceData::AddInstance(const CModelSceneNode* node,
                                                            const CSceneRenderInstancedParams& params) {
  mNodes.reserve_by_double_for_push_back_if_overflowed();
  mNodes.push_back(node);
}

void CModelSceneNode::CSceneRenderInstanceData::AddDataSegment(const NRenderInstanced::SDataSegment& segment) {
  TSegments& segments = mSegments[segment.x18_];
  segments.reserve_by_double_for_push_back_if_overflowed();
  segments.push_back(segment);
}

void CModelSceneNode::CSceneRenderInstanceData::SetupInstanceVertexData(SMaterialDrawInfo& info) {
  info.mInstances = SVertexBufferBindDesc(mVertexBuffer.get());
  info.mInstanceCount = mInstanceCount;
  info.mFirstInstance = mFirstInstance;
}

void CModelSceneNode::CSceneRenderInstanceData::PrepareStreamSpace(const CSceneRenderInstancedParams& params,
                                                                   CInstanceBuffer& buffer) {
  PrepareStreamForInstances(buffer, params);
  PrepareStreamForDataSegments(buffer);
}

void CModelSceneNode::CSceneRenderInstanceData::PrepareStreamForInstances(CInstanceBuffer& buffer,
                                                                          const CSceneRenderInstancedParams& params) {
  buffer.AccumulateRequiredSpace(0, buffer.GetStride(0) * mNodes.size());
  if (buffer.GetBufferCount() > 1) {
    const uint meshCount = params.mModel->GetMeshes(params.mLod, kMG_Unsorted).size();
    buffer.AccumulateRequiredSpace(1, mNodes.size() * meshCount * buffer.GetStride(1));
  }
}

void CModelSceneNode::CSceneRenderInstanceData::PrepareStreamForDataSegments(CInstanceBuffer& buffer) {
  for (int i = 0; i < mSegments.size(); ++i) {
    uint size = 0;
    for (const NRenderInstanced::SDataSegment& segment : mSegments[i]) {
      size += segment.x14_;
    }
    buffer.AccumulateRequiredSpace(i, size);
  }
}

void CModelSceneNode::CSceneRenderInstanceData::FinalizeStream(const CSceneRenderInstancedParams& params,
                                                               CInstanceBuffer& buffer) {
  mFirstInstance = buffer.GetCurrentInstanceOffset(0);
  mVertexBuffer = buffer.GetInstanceBuffer();
  mInstanceCount = mNodes.size();
  AppendInstances(buffer, params);
  AppendDataSegments(buffer);
}

void CModelSceneNode::CSceneRenderInstanceData::AppendInstances(CInstanceBuffer& buffer,
                                                                const CSceneRenderInstancedParams& params) {
  if (mNodes.size() == 0) {
    return;
  }
  NRenderInstanced::CSerializationHelper helper(&params, mNodes[0]->mInstanceDesc->mFunctions);
  helper.PrepareModelBufferForWrite(buffer, mNodes.size());
  if (buffer.GetBufferCount() > 1) {
    helper.PrepareMeshBufferForWrite(buffer, mNodes.size(),
                                     params.mModel->GetMeshes(params.mLod, kMG_Unsorted).size());
  }
  for (int i = 0; i < mNodes.size(); ++i) {
    helper.SerializeForInstance(mNodes[i]->mInstanceDesc->mContexts, i);
    helper.IncrementBuffersForInstance();
  }
}

void CModelSceneNode::CSceneRenderInstanceData::AppendDataSegments(CInstanceBuffer& buffer) {
  if (mSegments.size() == 0) {
    return;
  }
  uint size = 0; // in the first buffer
  for (const TSegments& segments : mSegments) {
    for (const NRenderInstanced::SDataSegment& segment : segments) {
      buffer.AppendInstanceData(segment.x18_, segment.mData->Data() + segment.x10_, segment.x14_);
      if (segment.x18_ == 0) {
        size += segment.x14_;
      }
    }
  }
  mInstanceCount += size / buffer.GetStride(0);
}

uint CModelSceneNode::CSceneRenderInstanceData::GetInstanceCount() const { return mInstanceCount; }

CModelSceneNode::CSceneVertexBlendInstanceData::CSceneVertexBlendInstanceData(NRenderMemory::TAllocator& alloc)
: CSceneRenderInstanceData(alloc, 2), mMeshCount(0) {}

void CModelSceneNode::CSceneVertexBlendInstanceData::AddInstance(const CModelSceneNode* node,
                                                                 const CSceneRenderInstancedParams& params) {
  mNodes.push_back(node);
  mMeshCount += params.mModel->GetMeshes(params.mLod, kMG_Unsorted).size();
}

void CModelSceneNode::CSceneVertexBlendInstanceData::PrepareStreamSpace(const CSceneRenderInstancedParams& params,
                                                                        CInstanceBuffer& buffer) {
  PrepareStreamForDataSegments(buffer);
}

void CModelSceneNode::CSceneVertexBlendInstanceData::FinalizeStream(const CSceneRenderInstancedParams& params,
                                                                    CInstanceBuffer& buffer) {
  CSceneRenderInstanceData::FinalizeStream(params, buffer);
}
