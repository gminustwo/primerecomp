#pragma once

#include "Kyoto/Graphics/CBakedLightingProbeBin.hpp"
#include "Kyoto/Graphics/CSceneRenderInstanced.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"
#include "Kyoto/Graphics/NHardwareOcclusion.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CModConSceneNode;
class CTransform4f;

namespace NSceneRenderContext {
// The names are guesses. The first ones are set for what is in the picture, the others by who draws it.
enum EFlag {
  kF_0,
  kF_ReadsDepth,
  kF_ReadsColor,
  kF_ReadsDepthFx,
  kF_RedrawDepthFx,
  kF_DelayedSorting,
  kF_DrawTransparent = 6, // see CModelRenderableDrawHelper::BuildSortedMeshClassMask
  kF_DrawAdditive,
  kF_Jobs, // draws with several threads
  kF_NoBloom = 10,
  kF_Count = 13
};
typedef rstl::enum_bit_field< EFlag, uint, kF_Count > TFlags;
} // namespace NSceneRenderContext

// When things are drawn. The names are guesses.
enum ESceneRenderSort { kSRS_Unsorted, kSRS_UnsortedConcurrent, kSRS_Sorted, kSRS_DelayedSorted, kSRS_DepthFxSorted, kSRS_Count };

// Everything that can be seen in a picture, by when and how it is drawn.
class CSceneRenderBins {
public:
  CSceneRenderBins(NRenderMemory::TAllocator& alloc, const CTransform4f& camera, NSceneRenderContext::TFlags flags);
  ~CSceneRenderBins();

  void AddDepthFxNodeData(const NDepthFx::SDepthFxData& data);
  void AddHardwareOcclusionQuery(const NHardwareOcclusion::SQueryInfo& query);
  rstl::memory_array< const NHardwareOcclusion::SQueryInfo > GetHardwareOcclusionQueries() const;
  void AddModConNode(CModConSceneNode* node);
  rstl::memory_array< CModConSceneNode* > ModConNodes();
  bool HasModConNodes() const;
  void AddLightProbeQuery(CBakedLightingProbeHandle* handle, uchar group, const CVector3f& position);
  rstl::memory_array< const CBakedLightingProbeBin > GetBakedLightProbeBinsByGroup() const;
  void Merge(const CSceneRenderBins& other);

  // The names are guesses.
  inline NSceneRenderContext::TFlags GetFlags() const { return mFlags; }
  inline NSceneRenderContext::TFlags& Flags() { return mFlags; }
  inline CSceneRenderSort& Sort(ESceneRenderSort sort) { return mSorts[sort]; }
  inline const CSceneRenderSort& GetSort(ESceneRenderSort sort) const { return mSorts[sort]; }
  inline CSceneRenderInstanced& Instanced() { return mInstanced; }
  inline const CSceneRenderInstanced& GetInstanced() const { return mInstanced; }
  inline const rstl::vector< NDepthFx::SDepthFxData, NRenderMemory::TReferenceAllocator >& GetDepthFx() const {
    return mDepthFx;
  }

private:
  NRenderMemory::TAllocator* mAllocator;
  NSceneRenderContext::TFlags mFlags;
  rstl::reserved_vector< CSceneRenderSort, kSRS_Count > mSorts;
  CSceneRenderInstanced mInstanced;
  rstl::vector< NDepthFx::SDepthFxData, NRenderMemory::TReferenceAllocator > mDepthFx;
  rstl::vector< CModConSceneNode*, NRenderMemory::TReferenceAllocator > mModConNodes;
  rstl::vector< NHardwareOcclusion::SQueryInfo, NRenderMemory::TReferenceAllocator > mOcclusionQueries;
  rstl::reserved_vector< CBakedLightingProbeBin, 32 > mProbeBins; // by group of rooms
};
CHECK_SIZEOF(CSceneRenderBins, 0x820);
