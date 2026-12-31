#pragma once

#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CBakedLightingContextSceneNode;
class CBakedLightingProbeTexture;
class CGraphicsDeviceContext;
class IBakedLightingProbeStorage;
class CSceneRenderBins;
class CTransform4f;
class CVector2i;

// Which of the manager's places a node has.
enum TBakedLightingContextSceneNodeHandle : uint {};

// The light that was worked out beforehand, for the groups of rooms that are there. The names of the fields are guesses.
class CBakedLightingManager {
public:
  CBakedLightingManager();
  ~CBakedLightingManager();

  bool HasAnyData() const;
  TBakedLightingContextSceneNodeHandle RegisterContextNode(CBakedLightingContextSceneNode& node);
  void UnRegisterContextNode(TBakedLightingContextSceneNodeHandle handle);
  bool IsProbeTextureInitialized() const;
  bool InitializeProbeTextureFromNode(const CBakedLightingContextSceneNode& node);
  bool InitializeProbeTextureFromValues(const CTransform4f& worldToProbes, const CAABox& bounds);
  bool InitializeProbeTexture();
  void Update(CGraphicsDeviceContext& context, const CTransform4f& camera, const rstl::optional_object< uchar >& group);
  void EvaluateProbesStorageBuffer(CGraphicsDeviceContext& context, const CSceneRenderBins& bins);
  void UpdateLightModulationColor();
  void SetModulationColorOverride(const rstl::optional_object< CColor4f >& color);

  rstl::memory_array< CBakedLightingContextSceneNode* const > GetContextNodePtrs() const;
  CBakedLightingProbeTexture* BakedLightingProbeTexture();
  const CBakedLightingProbeTexture* GetBakedLightingProbeTexture() const;
  const CMaterialInstanceData* GetBakedLightingProbeTextureMtrl() const;
  const CMaterialInstanceData* GetModulationColor() const;
  bool HasTextureData(uchar group) const;
  const CMaterialInstanceData* GetTextureData(uchar group) const;
  const CBakedLightingContextSceneNode* FindContextNodeByGroupId(uchar group) const;
  bool HasProbeData(uchar group) const;
  const IBakedLightingProbeStorage* GetProbeData(uchar group) const;
  CVector2i GetBakedLightmapTextureDimensions() const;
  // The name is a guess.
  inline const CMaterialInstanceData* GetProbeMaterialData() const { return mProbeMaterialData.get(); }

private:
  bool InitializeProbeTextureFromStoredNodes();

  CBakedLightingContextSceneNode* mPrimaryNode; // the first that covers a whole zone
  rstl::vector< CBakedLightingContextSceneNode*,
                rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > >
      mNodes; // null where one is gone
  rstl::ncrc_ptr< CGraphicsStorageBufferToken > mProbeBuffer;
  rstl::single_ptr< CMaterialInstanceData > mProbeMaterialData;
  rstl::single_ptr< CBakedLightingProbeTexture > mProbeTexture;
  rstl::single_ptr< CMaterialInstanceData > mModulationColor;
  rstl::optional_object< uchar > mGroup;
  rstl::optional_object< CColor4f > mModulationColorOverride;
  bool mStoredNodesRegistered;
};
CHECK_SIZEOF(CBakedLightingManager, 0x60);
