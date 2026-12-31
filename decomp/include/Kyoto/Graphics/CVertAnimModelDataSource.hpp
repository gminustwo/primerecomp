#pragma once

#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Graphics/NVertAnimUtil.hpp"
#include "Kyoto/Materials/CMaterialScalarData.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The clips of a model whose corners are animated.
class CVertAnimModelDataSource : public CModelDataSource {
public:
  static constexpr uint skType = 0x41545256; // "VRTA"; the name is a guess

  explicit CVertAnimModelDataSource(rstl::vector< NVertAnimUtil::SClipRange >&& clips);
  explicit CVertAnimModelDataSource(CInputStream& in);
  ~CVertAnimModelDataSource() override;
  void PutTo(COutputStream& out) const override;
  CModelDataSourceInstance* BuildInstance() const override;

  const rstl::vector< NVertAnimUtil::SClipRange >& GetClipRanges() const;

private:
  rstl::vector< NVertAnimUtil::SClipRange > mClipRanges;
};
CHECK_SIZEOF(CVertAnimModelDataSource, 0x20);

class CVertAnimModelDataSourceInstance : public CModelDataSourceInstance {
public:
  CVertAnimModelDataSourceInstance();
  ~CVertAnimModelDataSourceInstance() override;
  TPasses GetUsedPasses() const override;
  void Build(CModelDataSourceManager& manager, const rstl::rc_ptr< CModelDataSource >& source,
             TMaterials& materials) override;
  void ResetToInitialState() override;
  void RegisterInstancingData(NRenderInstanced::CInstancingRegistration& registration) override;
  void ProcessCommand(const IModelDataSourceInstanceCommand& command) override;

  void SetVertAnimCoord(float coord); // from 0 to 1, over all clips
  void SerializeInstanceData(NRenderInstanced::CSerializationInfo& info) const;

private:
  rstl::rc_ptr< CModelDataSource > mSource;
  CMaterialScalarData mCoord;
  NRenderInstanced::SInstancingSlot mSlot;
};
CHECK_SIZEOF(CVertAnimModelDataSourceInstance, 0x40);
