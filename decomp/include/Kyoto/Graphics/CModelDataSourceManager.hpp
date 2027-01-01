#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CWindModelDataSourceManager;

// What the model data sources of a scene share.
class CModelDataSourceManager {
public:
  CModelDataSourceManager();
  virtual ~CModelDataSourceManager();

  void ResetToInitialState();
  void Simulate(float dt);
  rstl::ncrc_ptr< CWindModelDataSourceManager >& WindManager();

private:
  rstl::ncrc_ptr< CWindModelDataSourceManager > mWindManager;
};
CHECK_SIZEOF(CModelDataSourceManager, 0x18);
