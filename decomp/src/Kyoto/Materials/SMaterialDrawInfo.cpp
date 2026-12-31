#include "Kyoto/Materials/SMaterialDrawInfo.hpp"

SMaterialDrawInfo::SMaterialDrawInfo()
: mTechnique(kMT_Invalid)
, mPass(kMP_Invalid)
, mInstanceCount(1)
, mFirstInstance(0)
, mFirstIndex(0)
, mIndexCount(0)
, mFirstVertex(0) {}

SMaterialDrawInfo::SMaterialDrawInfo(EMaterialTechnique technique, EMaterialPass pass,
                                     const CGraphicsVertexBufferToken* instances,
                                     uint instanceCount, uint firstInstance)
: mTechnique(technique)
, mPass(pass)
, mInstances(instances)
, mInstanceCount(instanceCount)
, mFirstInstance(firstInstance)
, mFirstIndex(0)
, mIndexCount(0)
, mFirstVertex(0) {}

SMaterialDrawInfo::SMaterialDrawInfo(EMaterialTechnique technique, EMaterialPass pass,
                                     const SVertexBufferBindDesc& instances, uint instanceCount,
                                     uint firstInstance)
: mTechnique(technique)
, mPass(pass)
, mInstances(instances)
, mInstanceCount(instanceCount)
, mFirstInstance(firstInstance)
, mFirstIndex(0)
, mIndexCount(0)
, mFirstVertex(0) {}

void SMaterialDrawInfo::SetIndexData(int firstIndex, int indexCount) {
  mFirstIndex = firstIndex;
  mIndexCount = indexCount;
}

void SMaterialDrawInfo::SetVertexData(int firstVertex) { mFirstVertex = firstVertex; }

void SMaterialDrawInfo::SetInstanceData(const CGraphicsVertexBufferToken* instances,
                                        uint instanceCount, uint firstInstance) {
  mInstances = SVertexBufferBindDesc(instances);
  mInstanceCount = instanceCount;
  mFirstInstance = firstInstance;
}

bool SMaterialDrawInfo::IsInstanced() const { return mInstanceCount > 1 || HasInstanceBuffer(); }

bool SMaterialDrawInfo::HasInstanceBuffer() const {
  return mInstances.mBuffer != nullptr || mInstances.mVertexBuffer != nullptr;
}
