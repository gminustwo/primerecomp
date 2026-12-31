#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The textures that a decal is drawn with. The names of the fields are guesses.
struct SDecalMaterialTextures {
  SDecalMaterialTextures(const CObjectTag& albedo, const CObjectTag& normal, const CObjectTag& x60,
                         const CObjectTag& x90, const CObjectTag& xc0);

  bool operator==(const SDecalMaterialTextures& other) const;
  static SDecalMaterialTextures Invalid();

  CObjectTag mAlbedo;
  CObjectTag mNormal;
  CObjectTag x60_;
  CObjectTag x90_;
  CObjectTag xc0_;
};
CHECK_SIZEOF(SDecalMaterialTextures, 0xf0);

// Decals with the same textures share their material. The names of the fields are guesses.
class CDecalMaterialDataCache {
public:
  typedef rstl::single_ptr< CMaterialInstanceData > (*TBuildFn)(int storeId, const SDecalMaterialTextures& textures);

  CDecalMaterialDataCache();
  ~CDecalMaterialDataCache();

  // The number of the material, -1 when there is none.
  uint AddDataReference(TBuildFn build, uint storeId, const SDecalMaterialTextures& textures);
  void RemoveDataReference(uint material);

  inline CMaterialInstanceData* GetData(uint material) const { return mData[material].get(); } // the name is a guess

private:
  rstl::vector< SDecalMaterialTextures > mTextures;
  rstl::vector< rstl::single_ptr< CMaterialInstanceData > > mData;
  rstl::vector< uint > mReferences; // 0 for a place that is free
};
CHECK_SIZEOF(CDecalMaterialDataCache, 0x30);
