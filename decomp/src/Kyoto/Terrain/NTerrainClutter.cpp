#include "Kyoto/Terrain/NTerrainClutter.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/NModConFormat.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

namespace NTerrainClutter {

int get_max_clutter_models_per_clutter_set() { return 4; }

int get_clutter_source_instance_size() { return sizeof(SClutterSourceInstance); }

// A matrix and one more number.
int get_clutter_render_instance_size() { return 0x44; }

void set_terrain_position(float x, float y, SClutterSourceInstance& instance) { instance.mPosition = CVector2f(x, y); }

void set_up_rotation(float rotation, SClutterSourceInstance& instance) { instance.mRotation = rotation; }

void set_conform_to_terrain(float conform, SClutterSourceInstance& instance) { instance.mConformToTerrain = conform; }

int compute_required_clutter_tile_dimension(float distance, float tileDistance) {
  return int(CMath::CeilingF(distance / CMath::FastMax(tileDistance, 1.0f)) + 1.0f) * 2;
}

int compute_max_instances(float distance, float tileDistance, int instancesPerTile) {
  const int tileDim = compute_required_clutter_tile_dimension(distance, tileDistance);
  return tileDim * instancesPerTile * tileDim;
}

SClutterModelDistribution::SClutterModelDistribution() {}

SClutterModelDistribution::SClutterModelDistribution(CInputStream& in) : mPositions(in) {}

void SClutterModelDistribution::PutTo(COutputStream& out) const { mPositions.PutTo(out); }

SClutterSetEntry::SClutterSetEntry(int model, float probability, float conformToTerrain)
: mModel(model), mProbability(probability), mConformToTerrain(conformToTerrain) {}

CTerrainClutterSet::CTerrainClutterSet(const rstl::vector< int >& models, const rstl::vector< float >& probabilities,
                                       const rstl::vector< float >& conformToTerrain) {
  const int count = models.size();
  mEntries.reserve(count);
  for (int i = 0; i < count; ++i) {
    mEntries.push_back(SClutterSetEntry(models[i], probabilities[i], conformToTerrain[i]));
  }
  rstl::sort(mEntries.begin(), mEntries.end(), [](const SClutterSetEntry& a, const SClutterSetEntry& b) {
    return a.mProbability > b.mProbability;
  });
  float sum = 0.0f;
  for (SClutterSetEntry& entry : mEntries) {
    sum += entry.mProbability;
    entry.mProbability = sum;
  }
}

const SClutterSetEntry& CTerrainClutterSet::SelectClutterEntry(float value) const {
  for (const SClutterSetEntry& entry : mEntries) {
    if (value < entry.mProbability) {
      return entry;
    }
  }
  return mEntries.back();
}

CTerrainClutterData::CTerrainClutterData(rstl::vector< CObjectId >&& models, rstl::vector< CTerrainClutterSet >&& sets,
                                         float distanceMax, float fadeRange, float fadeSinkDistance, float fadeScale)
: mModels(rstl::move(models))
, mSets(rstl::move(sets))
, mDistanceMax(distanceMax)
, mFadeRange(fadeRange)
, mFadeSinkDistance(fadeSinkDistance)
, mFadeScale(fadeScale) {}

const rstl::vector< CObjectId >& CTerrainClutterData::GetClutterModelIds() const { return mModels; }

const SClutterSetEntry& CTerrainClutterData::SelectClutterEntry(int set, CRandom16& random) const {
  return GetClutterSet(CMath::Clamp(0, set, mSets.size() - 1)).SelectClutterEntry(random.RangeF(0.0f, 1.0f));
}

int CTerrainClutterData::GetTotalModelCount() const { return mModels.size(); }

float CTerrainClutterData::GetClutterFadeRange() const { return mFadeRange; }

float CTerrainClutterData::GetClutterDistanceMax() const { return mDistanceMax; }

float CTerrainClutterData::GetClutterFadeSinkDistance() const { return mFadeSinkDistance; }

float CTerrainClutterData::GetClutterFadeScale() const { return mFadeScale; }

const CTerrainClutterSet& CTerrainClutterData::GetClutterSet(int set) const { return mSets[set]; }

CClutterInstanceTile::CClutterInstanceTile()
: mMaxInstances(0), mInstanceSize(0), mInstanceCount(0), mSize(0), mBounds(CAABox::skInvertedBox), mIsVisible(false) {}

CClutterInstanceTile::CClutterInstanceTile(int maxInstances, int instanceSize)
: mMaxInstances(maxInstances)
, mInstanceSize(instanceSize)
, mInstanceCount(0)
, mSize(0)
, mInstances(static_cast< uchar* >(__malloc_for_cache_line_private(uint(instanceSize * maxInstances))))
, mBounds(CAABox::skInvertedBox)
, mIsVisible(false) {
  mModelCounts.reserve(maxInstances);
}

void CClutterInstanceTile::Reset() {
  mModelCounts.clear();
  mBounds = CAABox::skInvertedBox;
  mInstanceCount = 0;
  mSize = 0;
  mIsVisible = false;
}

void CClutterInstanceTile::SetBounds(const CAABox& bounds) { mBounds = bounds; }

const CAABox& CClutterInstanceTile::GetBounds() const { return mBounds; }

void CClutterInstanceTile::SetIsVisible(bool visible) { mIsVisible = visible; }

bool CClutterInstanceTile::GetIsVisible() const { return mIsVisible; }

void CClutterInstanceTile::AppendModelCounts(rstl::vector< SModelInstanceCounts >& counts) const {
  const int count = mModelCounts.size();
  for (int i = 0; i < count; ++i) {
    const SModelInstanceCounts& own = mModelCounts.values()[i];
    SModelInstanceCounts& all = counts[mModelCounts.keys()[i]];
    all.mCount += own.mCount;
    all.mSize += own.mSize;
  }
}

void CClutterInstanceTile::AppendInstances(rstl::vector< int >& offsets, uchar* buffer, int& count) const {
  if (buffer == nullptr) {
    return;
  }
  const int models = mModelCounts.size();
  if (models == 0 || !mIsVisible) {
    return;
  }
  for (int i = 0; i < models; ++i) {
    const int model = mModelCounts.keys()[i];
    const SModelInstanceCounts& own = mModelCounts.values()[i];
    CBasics::FastMemCopy(buffer + offsets[model], mInstances.get() + own.mOffset, own.mSize);
    offsets[model] += own.mSize;
    count += own.mCount;
  }
}

void CClutterInstanceTile::AddModelSourceInstances(int model, int count, const uchar* instances) {
  mInstanceCount += count;
  const int size = count * get_clutter_source_instance_size();
  CBasics::FastMemCopy(mInstances.get() + mSize, instances, size);
  mModelCounts.insert_unsorted(model, SModelInstanceCounts(count, size, mSize));
  mSize += size;
}

} // namespace NTerrainClutter
