#pragma once

#include "Kyoto/Terrain/CTerrainChannelBuffer.hpp"
#include "Kyoto/Terrain/NTerrainClutter.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTerrainClutterGenerator;
struct SClutterSetDistributionEntry;

// What grows around the camera: a square of tiles that is moved like the terrain's own. The names of the fields are
// guesses.
class CChannelBufferClutter : public CTerrainChannelBuffer {
public:
  enum ETileState { kTS_Empty, kTS_Filled };
  typedef rstl::vector< rstl::ncrc_ptr< NTerrainClutter::CClutterInstanceTile > > TTiles;
  typedef rstl::vector< NTerrainClutter::SModelInstanceCounts > TCounts;

  CChannelBufferClutter(CTerrainClutterGenerator& generator, const NTerrainFormat::STerrainChannelDescription& description,
                        int levelCount, uint tileDim, const CTerrainProjectMetaData& metaData,
                        const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& data);
  ~CChannelBufferClutter() override;
  // Only of the finest level.
  void CommitLoadRequest(const STerrainLoadRequest& request, const uchar* data) override;
  void UpdateRenderTexture(CGraphicsDeviceContext& context, uint level, CGraphicsTextureToken& texture) const override;
  void Update(const CVector2f& position, const rstl::vector< CToroidalPartition >& partitions,
              const CTerrainProjectMetaData& metaData, const CFrustumPlanes& frustum,
              CTerrainSceneNodeProxy& node) override;

  void UpdateToroidalData(const CVector2i& tile, const CTerrainProjectMetaData& metaData);
  rstl::memory_array< const SClutterSetDistributionEntry > GetLoadedTileEntries(int level, const CVector2i& tile) const;
  void SetRowState(int row, ETileState state);
  void SetColState(int col, ETileState state);
  int GetModelCount() const;
  int GetMaxModelInstances() const;
  int GetMaxTileCount() const;
  const TCounts& GetModelInstanceCounts() const;
  const TTiles& GetClutterInstanceTiles() const;
  void SetDensityScale(float scale);

private:
  // Here each tile is in one piece.
  inline uchar* GetClutterTile(int level, const CVector2i& tile) const {
    return mBuffers[level].get() + (mTileRowSize * tile.GetY() + mTileSize * tile.GetX());
  }

  CTerrainClutterGenerator& mGenerator;
  int mClutterTileDim;
  int mTileElemCount;
  TTiles mTiles;
  rstl::vector< ETileState > mTileStates;
  CVector2f mFirstTilePosition;
  CVector2i mCenterTile;
  // In the square.
  CVector2i mCenterLocalTile;
  CVector2i mFirstTile;
  CVector2i mFirstLocalTile;
  CVector2i mHalfDim;
  int mMaxInstances;
  int mSourceInstanceSize;
  int mRenderInstanceSize;
  bool mHasData;
  TCounts mModelCounts; // of the visible tiles
  float mDensityScale;
  bool mRegenerate;
};
CHECK_SIZEOF(CChannelBufferClutter, 0xd8);
