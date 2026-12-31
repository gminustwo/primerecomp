#pragma once

#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CSceneRenderInstanced.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNode.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "Kyoto/Materials/CSkinningMaterialData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NRenderInstanced {
// What each copy of a model with bones has in the vertex buffer. The names of the fields are guesses.
struct SInstanceData {
  uchar mFirstBone; // among those of all copies that are drawn at once
  uchar mGBufferFlags;
  CColor4f mColor;
  CTransform4f mTransform;
};
CHECK_SIZEOF(SInstanceData, 0x44);
} // namespace NRenderInstanced

// The nodes with the same model that are drawn together. The shaders have room for so many bones: when there are more,
// it takes several draws. The names of the fields are guesses.
class CSkinnedModelSceneNode::CSceneRenderInstanceData : public ISceneRenderInstanceData {
public:
  explicit CSceneRenderInstanceData(NRenderMemory::TAllocator& alloc);
  ~CSceneRenderInstanceData() override;
  void MergeData(const ISceneRenderInstanceData& other) override;
  void PrepareStreamSpace(const CSceneRenderInstancedParams& params, CInstanceBuffer& buffer) override;
  void FinalizeStream(const CSceneRenderInstancedParams& params, CInstanceBuffer& buffer) override;
  void BeginDraw(CGraphicsDeviceContext& context) override;
  void EndDraw(CGraphicsDeviceContext& context) override;
  void SetupInstanceMaterialData(CMaterialInstance& instance) override;
  void SetupInstanceVertexData(SMaterialDrawInfo& info) override;
  uint GetInstanceCount() const override;
  bool SetupNextDraw(CGraphicsDeviceContext& context) override;
  bool ShouldRenderMesh(uint mesh) const override;

  void AddInstance(const CSkinnedModelSceneNode* node);
  void SetVisibilityState(const CRenderSkinnedModel* model, uint states);

private:
  void SetupSkinningRangeData();
  void BindCachedSkinningData(CGraphicsDeviceContext& context);
  void UnbindCachedSkinningData(CGraphicsDeviceContext& context);

  rstl::vector< const CSkinnedModelSceneNode*, NRenderMemory::TReferenceAllocator > mNodes;
  rstl::vector< const CSkinningMaterialData*, NRenderMemory::TReferenceAllocator > mSkinning; // of each node
  rstl::bit_vector< rstl::vector< uint, NRenderMemory::TReferenceAllocator > > mStartsDraw;   // the same
  TMaterialInstanceData_TypedSingle< CSkinningMaterialDataInstances > mSkinningData;
  NRenderInstanced::TVertexBuffer mVertexBuffer;
  uint mFirstInstance;
  int mDrawBegin; // the nodes of the current draw
  int mDrawEnd;
  bool mSkinningBound;
  const CRenderSkinnedModel* mModel; // only when some of its meshes aren't always drawn
  uint mStates;
};
CHECK_SIZEOF(CSkinnedModelSceneNode::CSceneRenderInstanceData, 0xd0);
