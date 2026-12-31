#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/IBakedLightingProbeStorage.hpp"
#include "Kyoto/Graphics/NLightProbe.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Which probe of a grid. The names of the fields here are guesses.
class CBakedLightingUniformProbeGridIndex {
public:
  CBakedLightingUniformProbeGridIndex(short x, short y, short z);
  explicit CBakedLightingUniformProbeGridIndex(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CBakedLightingUniformProbeGridIndex ComputeFromClosestPosition(const CVector3f& invSpacing,
                                                                        const CVector3f& position);
  static CBakedLightingUniformProbeGridIndex ComputeFromMinPosition(const CVector3f& invSpacing,
                                                                    const CVector3f& position);
  static CBakedLightingUniformProbeGridIndex ComputeFromIndex(const CVector3i& index);

  CVector3f AsCVector3f(const CVector3f& spacing) const;

  inline short GetX() const { return mX; }
  inline short GetY() const { return mY; }
  inline short GetZ() const { return mZ; }

private:
  short mX;
  short mY;
  short mZ;
};
CHECK_SIZEOF(CBakedLightingUniformProbeGridIndex, 0x6);

// A grid of probes: how far apart they are, and its first and last one.
class CBakedLightingUniformProbeGridMetadata {
public:
  CBakedLightingUniformProbeGridMetadata(const CVector3f& spacing,
                                         const CBakedLightingUniformProbeGridIndex& min,
                                         const CBakedLightingUniformProbeGridIndex& max);

  CAABox GetGridBounds() const; // half a step more than the probes on each side
  CVector3i GetIdxDimensions() const;

private:
  CVector3f mSpacing;
  CVector3f mInvSpacing;
  CBakedLightingUniformProbeGridIndex mMin;
  CBakedLightingUniformProbeGridIndex mMax;
};
CHECK_SIZEOF(CBakedLightingUniformProbeGridMetadata, 0x24);

// A tile of one of the textures all rooms share, and the texture that has its texels.
struct SBakedLightingProbeLayerPhysicalTile {
  SBakedLightingProbeLayerPhysicalTile();
  SBakedLightingProbeLayerPhysicalTile(const CVector3i& tile,
                                       NLightProbe::EProbeNonlinearGPUTextureLayer layer,
                                       const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
  ~SBakedLightingProbeLayerPhysicalTile();

  CVector3i mTile;
  NLightProbe::EProbeNonlinearGPUTextureLayer mLayer; // -1 when there is none
  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
};
CHECK_SIZEOF(SBakedLightingProbeLayerPhysicalTile, 0x20);

// What is loaded from a file of probes.
class CBakedLightingUniformProbeStorageData {
public:
  CBakedLightingUniformProbeStorageData(
      const CBakedLightingUniformProbeGridMetadata& metadata,
      rstl::vector< SBakedLightingProbeLayerPhysicalTile >&& tiles);
  ~CBakedLightingUniformProbeStorageData();

  // The names are guesses.
  inline const CBakedLightingUniformProbeGridMetadata& GetMetadata() const { return mMetadata; }
  inline const rstl::vector< SBakedLightingProbeLayerPhysicalTile >& GetTiles() const { return mTiles; }

private:
  CBakedLightingUniformProbeGridMetadata mMetadata;
  rstl::vector< SBakedLightingProbeLayerPhysicalTile > mTiles;
};
CHECK_SIZEOF(CBakedLightingUniformProbeStorageData, 0x38);

class CBakedLightingUniformProbeStorage : public IBakedLightingProbeStorage {
public:
  explicit CBakedLightingUniformProbeStorage(TLockedToken< CBakedLightingUniformProbeStorageData >&& data);
  ~CBakedLightingUniformProbeStorage() override;
  void SetTransform(const CTransform4f& xf) override;
  bool HasData() const override;
  CAABox GetLightProbeWorldBounds() const override; // where the grid is without the transform, in fact
  const CTransform4f& GetWorldToStorageTransform() const override;
  const CTransform4f& GetStorageToWorldTransform() const override;

  rstl::memory_array< const SBakedLightingProbeLayerPhysicalTile > GetProbeLayerPhysicalTiles() const;

private:
  TLockedToken< CBakedLightingUniformProbeStorageData > mData;
  CTransform4f mStorageToWorld;
  CTransform4f mWorldToStorage;
};
CHECK_SIZEOF(CBakedLightingUniformProbeStorage, 0x80);
