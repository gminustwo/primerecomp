#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// The names of the fields are guesses. Unlike the other nodes' it has no table of virtual functions of its own, so what
// the others derive from is a member here.
class CShadowDecalSceneNodeCreateData {
public:
  CShadowDecalSceneNodeCreateData(const CContextSceneNodeCreateData& base,
                                  const rstl::optional_object< CObjectTag >& blobMaterial, int storeId, uint resolution);

  // The names are guesses.
  inline const CContextSceneNodeCreateData& GetBase() const { return mBase; }
  inline const rstl::optional_object< CObjectTag >& GetBlobMaterial() const { return mBlobMaterial; }
  inline int GetStoreId() const { return mStoreId; }
  inline uint GetResolution() const { return mResolution; }

private:
  CContextSceneNodeCreateData mBase;
  rstl::optional_object< CObjectTag > mBlobMaterial;
  int mStoreId;
  uint mResolution;
};
CHECK_SIZEOF(CShadowDecalSceneNodeCreateData, 0x48);
