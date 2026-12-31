#pragma once

#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// How some of a model's meshes move with the wind. The names of the fields are guesses.
struct SWindSet {
  SWindSet(const CVector3f& amplitude, const CVector3f& xc, float rate, float ownPart, float ownStrength);
  explicit SWindSet(CInputStream& in);
  void PutTo(COutputStream& out) const;
  static bool Compare(const SWindSet& a, const SWindSet& b);

  CVector3f mAmplitude;
  CVector3f xc_;
  float mRate;
  float mOwnPart; // 0 follows the scene's wind, 1 only the next
  float mOwnStrength;
};
CHECK_SIZEOF(SWindSet, 0x24);

class CWindModelDataSource : public CModelDataSource {
public:
  static const CFourCC skType; // "WIND"

  CWindModelDataSource(const rstl::vector< SWindSet >& sets, const rstl::vector< uchar >& meshes);
  explicit CWindModelDataSource(CInputStream& in);
  ~CWindModelDataSource() override;
  void PutTo(COutputStream& out) const override;
  CModelDataSourceInstance* BuildInstance() const override;

  // The names are guesses.
  inline const rstl::vector< SWindSet >& GetSets() const { return mSets; }
  inline const rstl::vector< uchar >& GetMeshes() const { return mMeshes; }

private:
  rstl::vector< SWindSet > mSets;
  rstl::vector< uchar > mMeshes; // which of the sets a mesh has, 0xff for none
};
CHECK_SIZEOF(CWindModelDataSource, 0x30);
