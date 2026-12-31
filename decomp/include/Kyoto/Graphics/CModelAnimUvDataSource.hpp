#pragma once

#include "Kyoto/Animation/CEvalSystem.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Materials/CAnimatedUVMaterialData.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/vector.hpp"

// How the UVs of a model's meshes move. The names of the fields are guesses.
struct SModelAnimatedUVData {
  enum EFlag { kF_SimpleTransU, kF_Last }; // it only moves along U: then the model can be instanced
  typedef rstl::enum_bit_field< EFlag, uchar, kF_Last > TFlags;

  SModelAnimatedUVData();
  explicit SModelAnimatedUVData(CInputStream& in);
  SModelAnimatedUVData(const SModelAnimatedUVData& other);
  void PutTo(COutputStream& out) const;

  rstl::rc_ptr< CEvalSystem > mSystem;
  rstl::vector< CEvalId > mEvals;
  rstl::vector< CVector4i > mTransforms; // for each its three evaluators, then something unknown
  rstl::vector< uchar > mMeshes; // which of the transforms a mesh has, 0xff for none
  TFlags mFlags;
};
CHECK_SIZEOF(SModelAnimatedUVData, 0x48);

class CModelAnimUvDataSource : public CModelDataSource {
public:
  static const CFourCC skType; // "ANUV"

  explicit CModelAnimUvDataSource(const SModelAnimatedUVData& data);
  explicit CModelAnimUvDataSource(CInputStream& in);
  ~CModelAnimUvDataSource() override;
  void PutTo(COutputStream& out) const override;
  CModelDataSourceInstance* BuildInstance() const override;

  inline const SModelAnimatedUVData& GetData() const { return mData; }

private:
  SModelAnimatedUVData mData;
};
CHECK_SIZEOF(CModelAnimUvDataSource, 0x58);

class CModelAnimUvDataSourceInstance : public CModelDataSourceInstance {
public:
  CModelAnimUvDataSourceInstance();
  ~CModelAnimUvDataSourceInstance() override;
  TPasses GetUsedPasses() const override;
  TTraits GetUsedTraits() const override;
  void Build(CModelDataSourceManager& manager, const rstl::rc_ptr< CModelDataSource >& source,
             TMaterials& materials) override;
  void ResetToInitialState() override;
  void RegisterInstancingData(NRenderInstanced::CInstancingRegistration& registration) override;
  void ProcessCommand(const IModelDataSourceInstanceCommand& command) override;
  void Simulate(IModelDataSourceOwner& owner, float dt) override;

  bool AllowInstancing() const;
  bool SetAnimUvTime(float time);
  bool SetAnimUvRate(float rate);
  bool SetAnimUvPhase(float phase);
  void ProcessEvalTransforms();
  float GetSimpleUTranslation() const;
  static void BuildAnimatedUvTransform(CEvalDataContext* context, const rstl::vector< CEvalId >& evals, int which,
                                       SAnimUvTransform& transform);
  void SerializeInstanceData(NRenderInstanced::CSerializationInfo& info) const;

private:
  inline const SModelAnimatedUVData& GetData() const {
    return static_cast< const CModelAnimUvDataSource& >(*mSource).GetData();
  }

  rstl::rc_ptr< CModelDataSource > mSource;
  CEvalSystemInst mSystem;
  rstl::growable_reserved_vector< CAnimatedUVMaterialData, 4,
                                  rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > >
      mUvs; // one for each of the transforms
  float mRate;
  NRenderInstanced::SInstancingSlot mSlot;
};
CHECK_SIZEOF(CModelAnimUvDataSourceInstance, 0x270);
