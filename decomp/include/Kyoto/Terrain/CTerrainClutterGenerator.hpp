#pragma once

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Terrain/CTerrainProjectMetaData.hpp"
#include "Kyoto/Terrain/NTerrainClutter.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CTerrainManager;
class CTransform4f;
class CVector2f;
class CVector4i;

// What grows around one element of the ground. The names of the fields are guesses.
struct SClutterSetDistributionEntry {
  uchar mSet;
  uchar mDensity;
};
CHECK_SIZEOF(SClutterSetDistributionEntry, 0x2);

// Scatters small models over a terrain's tiles, the same ones each time. The names of the fields are guesses.
class CTerrainClutterGenerator {
public:
  // Collects a tile's models by kind.
  class CTileModelInstanceAccumulator {
  public:
    CTileModelInstanceAccumulator(int modelCount, int maxInstances, int instanceSize);

    void Reset();
    void AddModelSourceInstance(int model, const CVector2f& position, float rotation, float conformToTerrain);
    void AddModelInstance(int model, const CTransform4f& xf);
    void InitializeClutterSourceInstanceTile(const CAABox& bounds,
                                             rstl::ncrc_ptr< NTerrainClutter::CClutterInstanceTile >& tile) const;

  private:
    inline void MarkUsed(int model) {
      if (!mUsed[ulong(long(model))]) {
        mUsed.set(ulong(long(model)), true);
        ++mUsedCount;
      }
    }

    rstl::vector< rstl::ncrc_ptr< uchar > > mInstances; // for each model
    int mModelCount;
    int mMaxInstances;
    int mInstanceSize;
    int mUsedCount;
    rstl::bit_vector< rstl::vector< uint > > mUsed;
    rstl::vector< int > mCounts;
  };

  CTerrainClutterGenerator(const CTerrainManager& manager);
  ~CTerrainClutterGenerator();

  void Initialize(const CTerrainProjectMetaData& metaData,
                  const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& data);
  int GetModelsPerTile() const;
  int GetModelCount() const;
  bool CanGenerateClutter() const;
  // The entries are those of a terrain tile; index has that tile and the part of it that is wanted.
  void GenerateClutterSourceInstances(int level, int tileElemDim,
                                      const rstl::memory_array< const SClutterSetDistributionEntry >& entries,
                                      const CVector4i& index,
                                      rstl::ncrc_ptr< NTerrainClutter::CClutterInstanceTile >& tile, float density);

private:
  rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData > mData;
  CTerrainProjectMetaData::TClutterDistributions mDistributions;
  CVector2i mMaxTileIndex;
  int mModelsPerSample;
  int mModelCount;
  int mSourceInstanceSize;
  int mRenderInstanceSize;
  int mTileSampleDim;
  int mModelsPerTile;
  float mElemDistance;
  float mTileDistance;
  float mSampleOffset;
  bool mCanGenerate;
  CRandom16 mRandom;
  const CTerrainManager& mManager;
  rstl::single_ptr< CTileModelInstanceAccumulator > mAccumulator;
};
CHECK_SIZEOF(CTerrainClutterGenerator, 0x160);
