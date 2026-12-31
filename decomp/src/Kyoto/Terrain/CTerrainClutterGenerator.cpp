#include "Kyoto/Terrain/CTerrainClutterGenerator.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/NModConFormat.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Terrain/CTerrainManager.hpp"
#include "rstl/algorithm.hpp"

// One model as it is drawn.
struct SClutterRenderInstance {
  int x0_;
  float mColor[4]; // a guess
  float mTransform[12];
};
CHECK_SIZEOF(SClutterRenderInstance, 0x44);

CTerrainClutterGenerator::CTerrainClutterGenerator(const CTerrainManager& manager)
: mMaxTileIndex(0, 0)
, mModelsPerSample(0)
, mModelCount(0)
, mSourceInstanceSize(NTerrainClutter::get_clutter_source_instance_size())
, mRenderInstanceSize(NTerrainClutter::get_clutter_render_instance_size())
, mTileSampleDim(0)
, mModelsPerTile(0)
, mElemDistance(0.0f)
, mTileDistance(0.0f)
, mSampleOffset(0.0f)
, mCanGenerate(false)
, mRandom(83675)
, mManager(manager) {}

CTerrainClutterGenerator::~CTerrainClutterGenerator() {}

void CTerrainClutterGenerator::Initialize(const CTerrainProjectMetaData& metaData,
                                          const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& data) {
  if (!data) {
    return;
  }
  mData = data;
  mMaxTileIndex = metaData.GetMaxClutterTileIndex();
  mElemDistance = metaData.GetElemDistance(0);
  mDistributions = metaData.GetClutterDistributionTiles();
  mTileDistance = metaData.GetClutterCullResolution();
  mSampleOffset = metaData.GetElemDistance(0) * -0.5f;
  mModelCount = mData->GetTotalModelCount();
  mTileSampleDim = int(mTileDistance / mElemDistance);
  mModelsPerTile = mTileSampleDim * mTileSampleDim * metaData.GetClutterModelsPerSample();
  mModelsPerSample = mDistributions[0].mPositions.size();
  mAccumulator = rstl::single_ptr< CTileModelInstanceAccumulator >(
      NEW CTileModelInstanceAccumulator(mModelCount, mModelsPerTile, mSourceInstanceSize));
  mCanGenerate = mModelCount > 0 && !mDistributions.empty();
}

int CTerrainClutterGenerator::GetModelsPerTile() const { return mModelsPerTile; }

int CTerrainClutterGenerator::GetModelCount() const { return mModelCount; }

bool CTerrainClutterGenerator::CanGenerateClutter() const { return mCanGenerate; }

void CTerrainClutterGenerator::GenerateClutterSourceInstances(
    int level, int tileElemDim, const rstl::memory_array< const SClutterSetDistributionEntry >& entries,
    const CVector4i& index, rstl::ncrc_ptr< NTerrainClutter::CClutterInstanceTile >& tile, float density) {
  CAABox terrainBounds = CAABox::skInvertedBox;
  const CVector2i terrainTile(index.GetX(), index.GetY());
  CVector2f position = CVector2f::skZeroVector;
  tile->Reset();
  if (!mManager.GetTileTerrainBounds(level, terrainTile, terrainBounds)) {
    return;
  }
  const float minZ = terrainBounds.GetMinPoint().GetZ();
  const float maxZ = terrainBounds.GetMaxPoint().GetZ();
  CAABox2f area = CAABox2f::BuildInvertedBox();
  const CVector2f tilePosition = mManager.GetTileTerrainPosition(level, terrainTile);
  mAccumulator->Reset();
  const int tileX = index.GetZ();
  const int tileY = index.GetW();
  if (tileX < 0 || tileY < 0 || tileX >= mMaxTileIndex.GetX() || tileY >= mMaxTileIndex.GetY()) {
    return;
  }
  mRandom.SetSeed(uint(tileX + mMaxTileIndex.GetX() * tileY));
  const int maxCount = int(__builtin_floorf(float(mModelsPerSample) * density + 0.5f));
  const float baseX = tilePosition.GetX() + mTileDistance * float(tileX);
  const float baseY = tilePosition.GetY() + mTileDistance * float(tileY);
  const int first = (tileX + tileY * tileElemDim) * mTileSampleDim;
  for (int row = 0; row < mTileSampleDim; ++row) {
    const float y = baseY + mElemDistance * float(row);
    float x = baseX;
    for (int col = 0; col < mTileSampleDim; ++col, x += mElemDistance) {
      const SClutterSetDistributionEntry& entry = entries[long(first) + long(row) * long(tileElemDim) + long(col)];
      const int count = rstl::min_val(int(float(entry.mDensity) / 255.0f * float(mModelsPerSample)), maxCount);
      const NTerrainClutter::SClutterModelDistribution& distribution =
          mDistributions[mRandom.RangeI(0, mDistributions.size() - 1)];
      const int positionCount = distribution.mPositions.size();
      const int start = mRandom.RangeI(0, positionCount - 1);
      for (int i = 0; i < count; ++i) {
        const CVector2f& offset = distribution.mPositions[(start + i) % positionCount];
        position = CVector2f(x + offset.GetX(), y + offset.GetY());
        const NTerrainClutter::SClutterSetEntry& model = mData->SelectClutterEntry(entry.mSet, mRandom);
        area.AccumulateBounds(position);
        mAccumulator->AddModelSourceInstance(model.mModel, position, mRandom.RangeF(0.0f, 6.2831855f),
                                             model.mConformToTerrain);
      }
    }
  }
  area = CAABox2f(area.GetMinPoint().GetX() - mSampleOffset, area.GetMinPoint().GetY(), area.GetMaxPoint().GetX(),
                  area.GetMaxPoint().GetY());
  const CAABox bounds(CVector3f(area.GetMinPoint().GetX(), area.GetMinPoint().GetY(), minZ),
                      CVector3f(area.GetMaxPoint().GetX(), area.GetMaxPoint().GetY(), maxZ));
  mAccumulator->InitializeClutterSourceInstanceTile(bounds.MakePaddedAABox(CVector3f(0.2f, 0.2f, 0.2f)), tile);
}

void CTerrainClutterGenerator::CTileModelInstanceAccumulator::Reset() {
  mUsed.fill(false);
  for (int& count : mCounts) {
    count = 0;
  }
  mUsedCount = 0;
}

void CTerrainClutterGenerator::CTileModelInstanceAccumulator::AddModelSourceInstance(int model,
                                                                                     const CVector2f& position,
                                                                                     float rotation,
                                                                                     float conformToTerrain) {
  const int count = mCounts[model];
  uchar* const instances = mInstances[model].get();
  NTerrainClutter::SClutterSourceInstance& instance = *reinterpret_cast< NTerrainClutter::SClutterSourceInstance* >(
      instances + long(NTerrainClutter::get_clutter_source_instance_size()) * long(count));
  NTerrainClutter::set_terrain_position(position.GetX(), position.GetY(), instance);
  NTerrainClutter::set_up_rotation(rotation, instance);
  NTerrainClutter::set_conform_to_terrain(conformToTerrain, instance);
  ++mCounts[model];
  MarkUsed(model);
}

void CTerrainClutterGenerator::CTileModelInstanceAccumulator::InitializeClutterSourceInstanceTile(
    const CAABox& bounds, rstl::ncrc_ptr< NTerrainClutter::CClutterInstanceTile >& tile) const {
  if (mUsedCount == 0 || !tile) {
    return;
  }
  tile->SetBounds(bounds);
  for (int i = 0; i < mModelCount; ++i) {
    if (mUsed[ulong(i)]) {
      tile->AddModelSourceInstances(i, mCounts[i], mInstances[i].get());
    }
  }
}

CTerrainClutterGenerator::CTileModelInstanceAccumulator::CTileModelInstanceAccumulator(int modelCount,
                                                                                       int maxInstances,
                                                                                       int instanceSize)
: mModelCount(modelCount), mMaxInstances(maxInstances), mInstanceSize(instanceSize), mUsedCount(0) {
  mInstances.resize(mModelCount);
  mUsed.resize(ulong(long(mModelCount)), false);
  mCounts.resize(mModelCount);
  for (int i = 0; i < mModelCount; ++i) {
    mInstances[i] = rstl::ncrc_ptr< uchar >(static_cast< uchar* >(
        __malloc_for_cache_line_private(uint(mInstanceSize * maxInstances))));
  }
}

void CTerrainClutterGenerator::CTileModelInstanceAccumulator::AddModelInstance(int model, const CTransform4f& xf) {
  SClutterRenderInstance& instance =
      *reinterpret_cast< SClutterRenderInstance* >(mInstances[model].get() + mInstanceSize * mCounts[model]);
  instance.x0_ = 0;
  for (float& value : instance.mColor) {
    value = 1.0f;
  }
  __builtin_memcpy(instance.mTransform, &xf, sizeof(xf));
  ++mCounts[model];
  MarkUsed(model);
}

// The game has these two outside of their callers.
template rstl::reserved_vector< NTerrainClutter::SClutterModelDistribution, 16 >::reserved_vector(
    rstl::ERV_DefaultConstructAll);
template rstl::reserved_vector< NTerrainClutter::SClutterModelDistribution, 16 >&
rstl::reserved_vector< NTerrainClutter::SClutterModelDistribution, 16 >::operator=(
    const rstl::reserved_vector< NTerrainClutter::SClutterModelDistribution, 16 >&);
