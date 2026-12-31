#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CBakedLightingUniformProbeStorage.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABox3i.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "rstl/array.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBakedLightingContextSceneNode;
class CGraphicsDeviceContext;

// The light of all probes in six sparse textures. Each loaded group of rooms brings tiles; where two have the same
// tile, the one with the higher priority or the one that is asked for is mapped. The names of the fields are guesses.
class CBakedLightingProbeTexture {
public:
  typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TNodeId;
  enum { kLayers = 6 };

  // Where the tiles of a layer's texture are.
  struct SLayerVirtualTextureStats {
    SLayerVirtualTextureStats();
    SLayerVirtualTextureStats(const CAABox3i& texels, ETextureFormat format, const SSparseTextureTileLayout& tile);

    SVirtualTextureMappingRequest BuildVirtualTextureMappingRequest(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                                    const CVector3i& tile) const;
    SVirtualTextureMappingRequest BuildVirtualTextureUnmappingRequest(const CVector3i& tile) const;

    CAABox3i mTiles;
    ulong mTileBytes;
    ulong mTilesPerRow;
    ulong mTilesPerSlice;
  };

  // A tile that a node has.
  struct SLayerPhysicalTileEntry {
    SLayerPhysicalTileEntry();
    SLayerPhysicalTileEntry(const SBakedLightingProbeLayerPhysicalTile& tile, const TNodeId& node, int priority,
                            uchar group);

    SBakedLightingProbeLayerPhysicalTile mTile;
    TNodeId mNode;
    int mPriority;
    uchar mGroup;
    bool mMapped;
  };

  CBakedLightingProbeTexture();
  CBakedLightingProbeTexture(CBakedLightingProbeTexture&& other);
  CBakedLightingProbeTexture& operator=(CBakedLightingProbeTexture&& other);
  ~CBakedLightingProbeTexture();

  // The scale is how many texels there are for each unit.
  bool Initialize(const CTransform4f& worldToProbes, const CAABox& bounds, float scale);
  bool Destroy();
  void Update(CGraphicsDeviceContext& context, const CTransform4f& camera, const rstl::optional_object< uchar >& group);
  void OnRegisterContextNode(const CBakedLightingContextSceneNode& node);
  void OnUnRegisterContextNode(const CBakedLightingContextSceneNode& node);

  bool IsInitialized() const;
  bool HasValidData() const;
  const CTransform4f& GetWorldToTextureSpace() const;
  const rstl::ncrc_ptr< CGraphicsTextureToken >& GetProbeAmbientTexture() const;
  rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > > GetProbeTexturePtrs() const;
  const CMaterialInstanceData* GetBakedProbeTexMaterial() const;

private:
  typedef rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > TAlloc;
  typedef rstl::key_value_vector< ulong, SLayerPhysicalTileEntry, rstl::less< ulong >, TAlloc > TTiles;
  typedef rstl::array< rstl::ncrc_ptr< CGraphicsTextureToken >, kLayers > TTextures;
  typedef rstl::array< rstl::vector< SVirtualTextureMappingRequest, TAlloc >, kLayers > TRequests;

  // Maps tiles on another thread.
  class CVirtualTextureMappingJob final : public NJobSystem::CJob {
  public:
    CVirtualTextureMappingJob();
    ~CVirtualTextureMappingJob() override;
    NJobSystem::EJobResult PerformJob() override;

    TTextures* mTextures;
    TRequests* mRequests;
  };
  CHECK_SIZEOF(CVirtualTextureMappingJob, 0x50);

  static ulong BuildTileKey(const CVector3i& tile);
  void EnsureGroupIdTilesActive(uchar group);
  void ApplyVirtualTextureMappingRequests(CGraphicsDeviceContext& context);
  void UpdateBakedProbeTexMaterial(const CTransform4f& camera);
  void AddVirtualTextureMappingRequest(SLayerPhysicalTileEntry& entry);
  void AddVirtualTextureUnmappingRequest(SLayerPhysicalTileEntry& entry);
  void AddVirtualTextureReplaceMappingRequest(SLayerPhysicalTileEntry& entry, SLayerPhysicalTileEntry& old);

  CTransform4f mWorldToProbes;
  CTransform4f mWorldToTexels;
  CTransform4f mTexelsToWorld;
  CTransform4f mTexelsToTexture;
  CTransform4f mWorldToTexture;
  rstl::array< TTiles, kLayers > mTiles;
  TTextures mTextures;
  rstl::array< SLayerVirtualTextureStats, kLayers > mStats;
  rstl::array< TRequests, 2 > mRequests; // one is filled while the job works on the other
  uint mCurrentRequests;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  CAABox mBounds;
  float mScale;
  rstl::optional_object< uchar > mGroup;
  rstl::single_ptr< CVirtualTextureMappingJob > mJob;
  bool mInitialized;
};
CHECK_SIZEOF(CBakedLightingProbeTexture::SLayerVirtualTextureStats, 0x30);
CHECK_SIZEOF(CBakedLightingProbeTexture::SLayerPhysicalTileEntry, 0x30);
CHECK_SIZEOF(CBakedLightingProbeTexture, 0x460);
