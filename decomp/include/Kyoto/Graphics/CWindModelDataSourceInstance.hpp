#pragma once

#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Graphics/CWindModelDataSourceManager.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SWindExternalData;

// Moves a model's vertices with the wind.
class CWindModelDataSourceInstance : public CModelDataSourceInstance {
public:
  static const SWindExternalData* spExternalData; // of the first node that is there
  static float* spGlobalTime;

  CWindModelDataSourceInstance();
  ~CWindModelDataSourceInstance() override;
  TPasses GetUsedPasses() const override;
  void Build(CModelDataSourceManager& manager, const rstl::rc_ptr< CModelDataSource >& source,
             TMaterials& materials) override;
  void ResetToInitialState() override;
  void Simulate(IModelDataSourceOwner& owner, float dt) override;

private:
  rstl::ncrc_ptr< CWindModelDataSourceManager > mManager;
  rstl::vector< uint > mHandles; // one for each of the source's sets
};
CHECK_SIZEOF(CWindModelDataSourceInstance, 0x30);
