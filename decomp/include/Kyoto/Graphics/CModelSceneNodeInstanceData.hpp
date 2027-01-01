#pragma once

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CModelSceneNode.hpp"
#include "Kyoto/Graphics/CSceneRenderInstanced.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The nodes with the same model that are drawn together, and data that somebody wrote beforehand. The names of the
// fields are guesses.
class CModelSceneNode::CSceneRenderInstanceData : public ISceneRenderInstanceData {
public:
  explicit CSceneRenderInstanceData(NRenderMemory::TAllocator& alloc);
  CSceneRenderInstanceData(NRenderMemory::TAllocator& alloc, uint bufferCount);
  ~CSceneRenderInstanceData() override;
  void MergeData(const ISceneRenderInstanceData& other) override;
  void PrepareStreamSpace(const CSceneRenderInstancedParams& params, CInstanceBuffer& buffer) override;
  void FinalizeStream(const CSceneRenderInstancedParams& params, CInstanceBuffer& buffer) override;
  void SetupInstanceVertexData(SMaterialDrawInfo& info) override;
  uint GetInstanceCount() const override;
  virtual void AddInstance(const CModelSceneNode* node, const CSceneRenderInstancedParams& params);

  void AddDataSegment(const NRenderInstanced::SDataSegment& segment);
  void PrepareStreamForInstances(CInstanceBuffer& buffer, const CSceneRenderInstancedParams& params);
  void PrepareStreamForDataSegments(CInstanceBuffer& buffer);
  void AppendInstances(CInstanceBuffer& buffer, const CSceneRenderInstancedParams& params);
  void AppendDataSegments(CInstanceBuffer& buffer);

protected:
  typedef rstl::growable_reserved_vector< const CModelSceneNode*, 32, NRenderMemory::TReferenceAllocator > TNodes;
  typedef rstl::growable_reserved_vector< NRenderInstanced::SDataSegment, 8, NRenderMemory::TReferenceAllocator >
      TSegments;

  TNodes mNodes;
  NRenderInstanced::TVertexBuffer mVertexBuffer;
  uint mFirstInstance;
  uint mInstanceCount;
  uint mBufferCount;
  rstl::reserved_vector< TSegments, 2 > mSegments; // for each buffer
};

// The same for models whose meshes have their own data for blending with the ground.
class CModelSceneNode::CSceneVertexBlendInstanceData : public CSceneRenderInstanceData {
public:
  explicit CSceneVertexBlendInstanceData(NRenderMemory::TAllocator& alloc);
  void PrepareStreamSpace(const CSceneRenderInstancedParams& params, CInstanceBuffer& buffer) override;
  void FinalizeStream(const CSceneRenderInstancedParams& params, CInstanceBuffer& buffer) override;
  void AddInstance(const CModelSceneNode* node, const CSceneRenderInstancedParams& params) override;

private:
  uint mMeshCount; // of all nodes together
};

template < typename T >
void CModelSceneNode::AddInstanceToBin(const CSceneRenderContext& renderContext, CSceneRenderInstanced& instanced,
                                       const CRenderModel& model, uchar lod) const {
  CSceneRenderInstancedParams::TBinFlags flags;
  flags.Set(CSceneRenderInstancedParams::kBF_FrontFaceClockwise, CMath::IsTransformMirrored(GetTransform()));
  const uchar group = mGroupId;
  if (const CBakedLightingManager* lighting = renderContext.mBakedLighting) {
    flags.Set(CSceneRenderInstancedParams::kBF_BakedLightingTexture, mHasAtlas);
    if (!mProbeHandle.IsInvalid()) {
      flags.Set(CSceneRenderInstancedParams::kBF_BakedLightingProbes, lighting->HasProbeData(group));
    }
    if (mUseProbeTexture) {
      flags.Set(CSceneRenderInstancedParams::kBF_BakedLightingProbeTexture,
                lighting->GetBakedLightingProbeTextureMtrl() != nullptr);
    }
  }
  const CSceneRenderInstancedParams params(&model, &mRenderable.GetModelDataStorage(), &*mInstanceDesc,
                                           &alloc_scene_render_instance_data< T >, group, lod, flags,
                                           mBakedLightingType);
  static_cast< T& >(instanced.ResolveInstanceData(params)).AddInstance(this, params);
}
