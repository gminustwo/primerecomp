#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CRandom16;

// The small models that are scattered over terrain. The names of the fields are guesses.
namespace NTerrainClutter {

struct SClutterModelDistribution {
  SClutterModelDistribution();
  SClutterModelDistribution(CInputStream& in);

  void PutTo(COutputStream& out) const;

  rstl::vector< CVector2f > mPositions;
};
CHECK_SIZEOF(SClutterModelDistribution, 0x10);

// One model as the graphics card gets it.
struct SClutterSourceInstance {
  CVector2f mPosition;
  float mRotation;
  float mConformToTerrain;
};
CHECK_SIZEOF(SClutterSourceInstance, 0x10);

// Which part of a tile's instances is one model.
struct SModelInstanceCounts {
  inline SModelInstanceCounts() : mCount(0), mSize(0), mOffset(0) {}
  inline SModelInstanceCounts(int count, int size, int offset) : mCount(count), mSize(size), mOffset(offset) {}

  int mCount;
  int mSize; // in bytes, like the offset
  int mOffset;
};
CHECK_SIZEOF(SModelInstanceCounts, 0xc);

struct SClutterSetEntry {
  SClutterSetEntry(int model, float probability, float conformToTerrain);

  int mModel; // -1: nothing grows there
  float mProbability; // in a set, together with the entries before it
  float mConformToTerrain;
};
CHECK_SIZEOF(SClutterSetEntry, 0xc);

// Models that grow together, the most frequent first.
class CTerrainClutterSet {
public:
  CTerrainClutterSet(const rstl::vector< int >& models, const rstl::vector< float >& probabilities,
                     const rstl::vector< float >& conformToTerrain);

  // Between 0 and 1.
  const SClutterSetEntry& SelectClutterEntry(float value) const;

private:
  rstl::vector< SClutterSetEntry > mEntries;
};
CHECK_SIZEOF(CTerrainClutterSet, 0x10);

class CTerrainClutterData {
public:
  CTerrainClutterData(rstl::vector< CObjectId >&& models, rstl::vector< CTerrainClutterSet >&& sets, float distanceMax,
                      float fadeRange, float fadeSinkDistance, float fadeScale);

  const rstl::vector< CObjectId >& GetClutterModelIds() const;
  const SClutterSetEntry& SelectClutterEntry(int set, CRandom16& random) const;
  int GetTotalModelCount() const;
  float GetClutterFadeRange() const;
  float GetClutterDistanceMax() const;
  float GetClutterFadeSinkDistance() const;
  float GetClutterFadeScale() const;
  const CTerrainClutterSet& GetClutterSet(int set) const;

private:
  rstl::vector< CObjectId > mModels;
  rstl::vector< CTerrainClutterSet > mSets;
  float mDistanceMax;
  float mFadeRange;
  float mFadeSinkDistance;
  float mFadeScale;
};
CHECK_SIZEOF(CTerrainClutterData, 0x30);

// All that grows on one tile.
class CClutterInstanceTile {
public:
  CClutterInstanceTile();
  CClutterInstanceTile(int maxInstances, int instanceSize);

  void Reset();
  void SetBounds(const CAABox& bounds);
  const CAABox& GetBounds() const;
  void SetIsVisible(bool visible);
  bool GetIsVisible() const;
  // Adds them to the counts of each model.
  void AppendModelCounts(rstl::vector< SModelInstanceCounts >& counts) const;
  // Each model's instances go to its own place in the buffer.
  void AppendInstances(rstl::vector< int >& offsets, uchar* buffer, int& count) const;
  void AddModelSourceInstances(int model, int count, const uchar* instances);

private:
  int mMaxInstances;
  int mInstanceSize; // in bytes
  int mInstanceCount;
  int mSize;
  rstl::key_value_vector< int, SModelInstanceCounts > mModelCounts;
  rstl::ncrc_ptr< uchar > mInstances;
  CAABox mBounds;
  bool mIsVisible;
};
CHECK_SIZEOF(CClutterInstanceTile, 0x68);

int get_max_clutter_models_per_clutter_set();
int get_clutter_source_instance_size();
int get_clutter_render_instance_size();
void set_terrain_position(float x, float y, SClutterSourceInstance& instance);
void set_up_rotation(float rotation, SClutterSourceInstance& instance);
void set_conform_to_terrain(float conform, SClutterSourceInstance& instance);
int compute_required_clutter_tile_dimension(float distance, float tileDistance);
int compute_max_instances(float distance, float tileDistance, int instancesPerTile);

} // namespace NTerrainClutter
