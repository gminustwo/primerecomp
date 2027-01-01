#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CDecalMaterialDataCache.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// CDecalMaterialDataCache for the marks of shots: only those of the same object share their material too. The names of
// the fields are guesses.
class CDecalMaterialDataCacheMPT {
public:
  typedef CDecalMaterialDataCache::TBuildFn TBuildFn;

  CDecalMaterialDataCacheMPT();
  ~CDecalMaterialDataCacheMPT();

  // The number of the material, -1 when there is none.
  uint AddDataReference(TBuildFn build, uint storeId, const CObjectId& id, const SDecalMaterialTextures& textures);
  void RemoveDataReference(uint material);
  bool HandleIsValid(uint material) const;

  inline CMaterialInstanceData* GetData(uint material) const { return mData.data()[material].get(); } // a guess

private:
  rstl::vector< SDecalMaterialTextures > mTextures;
  rstl::vector< rstl::single_ptr< CMaterialInstanceData > > mData;
  rstl::vector< uint > mReferences; // 0 for a place that is free
  rstl::vector< CObjectId > mIds;
};
CHECK_SIZEOF(CDecalMaterialDataCacheMPT, 0x40);
