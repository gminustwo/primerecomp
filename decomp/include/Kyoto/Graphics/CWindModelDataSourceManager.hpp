#pragma once

#include "Kyoto/Graphics/CWindModelDataSource.hpp"
#include "Kyoto/Graphics/SWindExternalData.hpp"
#include "Kyoto/Materials/CWindAnimMaterialData.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Moves everything that has wind in a scene. Models with the same set share it: the handle is its place here.
class CWindModelDataSourceManager {
public:
  CWindModelDataSourceManager();
  ~CWindModelDataSourceManager();
  void ResetToInitialState();
  uint RegisterWindSet(const SWindSet& set);
  void ReleaseWindSet(uint handle);
  const CWindAnimMaterialData* GetDataForHandle(uint handle) const;
  const CVector3f& GetBoundPaddingForHandle(uint handle) const;
  void Simulate(float dt);

private:
  // What the game asks of the wind, or a light breeze where it doesn't say anything.
  struct SWindSimVars {
    SWindSimVars();

    CVector3f mDirection;
    float mStrength;
    SWindExternalImpulseData mImpulses[2];
  };

  void SimulateSingle(const SWindSimVars& vars, float dt, uint handle);

  rstl::vector< int > mUsers;
  rstl::vector< rstl::single_ptr< CWindAnimMaterialData > > mData;
  rstl::vector< SWindSet > mSets;
  rstl::vector< CVector3f > mBoundPadding;
};
CHECK_SIZEOF(CWindModelDataSourceManager, 0x40);
