#pragma once

#include "Kyoto/Math/CAABox3i.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Terrain/CToroidalPartition.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFrustumPlanes;
class CGraphicsDeviceContext;
class CGraphicsTextureToken;
class CTerrainSceneNodeProxy;
struct STerrainLoadRequest;

// One kind of a terrain's data around the camera, a square for each level. The names of the fields are guesses.
class CTerrainChannelBuffer {
public:
  CTerrainChannelBuffer(const NTerrainFormat::STerrainChannelDescription& description, int levelCount, uint tileDim);
  virtual ~CTerrainChannelBuffer();
  // Copies a tile that was read to its place.
  virtual void CommitLoadRequest(const STerrainLoadRequest& request, const uchar* data);
  virtual void UpdateRenderTexture(CGraphicsDeviceContext& context, uint level, CGraphicsTextureToken& texture) const;
  virtual void Update(const CVector2f& position, const rstl::vector< CToroidalPartition >& partitions,
                      const CTerrainProjectMetaData& metaData, const CFrustumPlanes& frustum,
                      CTerrainSceneNodeProxy& node);

  uchar* GetBuffer(int level);

  inline int GetLevelCount() const { return mLevelCount; }
  inline int GetTileElemDim() const { return mTileElemDim; }
  inline int GetElemDim() const { return mElemDim; }

protected:
  inline uchar* GetTile(int level, const CVector2i& tile) const {
    return mBuffers[level].get() + (mTileRowSize * tile.GetY() + mTilePitch * tile.GetX());
  }

  int mLevelCount;
  int mTileElemDim;
  uint mTileDim;
  int mElemDim;
  // In bytes: a row of elements in a tile, a row in the square, a row of tiles, a tile.
  int mTilePitch;
  int mPitch;
  int mTileRowSize;
  int mTileSize;
  rstl::vector< CAABox3i > mRegions; // for each level
  NTerrainFormat::ETerrainChannelID mID;
  rstl::vector< rstl::single_ptr< uchar > > mBuffers;
};
CHECK_SIZEOF(CTerrainChannelBuffer, 0x50);

typedef rstl::reserved_vector< rstl::ncrc_ptr< CTerrainChannelBuffer >, 5 > TTerrainChannelBuffers;

// How high the terrain is; where there is none, very low.
class CChannelBufferElevation : public CTerrainChannelBuffer {
public:
  CChannelBufferElevation(const NTerrainFormat::STerrainChannelDescription& description, int levelCount, uint tileDim,
                          const CTerrainProjectMetaData& metaData);
  ~CChannelBufferElevation() override;
  void CommitLoadRequest(const STerrainLoadRequest& request, const uchar* data) override;

private:
  float mEmptyElevation;
  rstl::ncrc_ptr< uchar > mEmptyTile;
};
CHECK_SIZEOF(CChannelBufferElevation, 0x68);
