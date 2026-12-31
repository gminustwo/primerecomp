#pragma once

#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Materials/CAnimatedUVMaterialData.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Which of a character's numbers move the UVs of its model. The names of the fields are guesses.
struct SSkinnedModelAnimatedUVData {
  enum EFlag { kF_OffsetU, kF_OffsetV, kF_ScaleU, kF_ScaleV, kF_Rotation, kF_Last }; // the names are guesses
  typedef rstl::enum_bit_field< EFlag, uchar, kF_Last > TFlags;

  SSkinnedModelAnimatedUVData();
  explicit SSkinnedModelAnimatedUVData(CInputStream& in);
  SSkinnedModelAnimatedUVData(const SSkinnedModelAnimatedUVData& other);
  void PutTo(COutputStream& out) const;
  static int AttributeCount(const TFlags& flags);

  rstl::vector< uchar > mAnimatedMeshes; // whether each mesh has any
  rstl::vector< TFlags > mFlags;         // three for each of those
  rstl::vector< uchar > mIndices;        // of the character's number, for each flag that is set
  int mAnimatedMeshCount;
};
CHECK_SIZEOF(SSkinnedModelAnimatedUVData, 0x38);

class CSkinnedModelAnimUvDataSource : public CModelDataSource {
public:
  static const CFourCC skType; // "SAUV"

  explicit CSkinnedModelAnimUvDataSource(const SSkinnedModelAnimatedUVData& data);
  explicit CSkinnedModelAnimUvDataSource(CInputStream& in);
  ~CSkinnedModelAnimUvDataSource() override;
  void PutTo(COutputStream& out) const override;
  CModelDataSourceInstance* BuildInstance() const override;

  inline const SSkinnedModelAnimatedUVData& GetData() const { return mData; }

private:
  SSkinnedModelAnimatedUVData mData;
};
CHECK_SIZEOF(CSkinnedModelAnimUvDataSource, 0x48);

class CSkinnedModelAnimUvDataSourceInstance : public CModelDataSourceInstance {
public:
  CSkinnedModelAnimUvDataSourceInstance();
  ~CSkinnedModelAnimUvDataSourceInstance() override;
  TPasses GetUsedPasses() const override;
  TTraits GetUsedTraits() const override;
  void Build(CModelDataSourceManager& manager, const rstl::rc_ptr< CModelDataSource >& source,
             TMaterials& materials) override;
  void ResetToInitialState() override;
  void Simulate(IModelDataSourceOwner& owner, float dt) override;

  void ProcessTransforms();
  void SetAnimRenderData(const CAnimRenderDataRef& data);
  void BuildAnimatedUvTransform(const SSkinnedModelAnimatedUVData::TFlags& flags, uint& index,
                                const rstl::vector< uchar >& indices, SAnimUvTransform& transform);

private:
  inline const SSkinnedModelAnimatedUVData& GetData() const {
    return static_cast< const CSkinnedModelAnimUvDataSource& >(*mSource).GetData();
  }

  rstl::rc_ptr< CModelDataSource > mSource;
  rstl::growable_reserved_vector< CAnimatedUVMaterialData, 4,
                                  rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > >
      mUvs; // one for each mesh that has any
  int x228_;
  CAnimRenderDataRef mAnimData;
};
CHECK_SIZEOF(CSkinnedModelAnimUvDataSourceInstance, 0x238);
