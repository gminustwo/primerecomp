#pragma once

#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The materials of a model.
class CMaterialCache {
public:
  typedef rstl::reserved_vector< rstl::single_ptr< CMaterialInstanceData >, 2 > TSharedData;
  typedef rstl::vector< NMaterialInstance::CMaterialInstanceResource > TMaterials;

  CMaterialCache();
  // Shared data without a flag and without a piece of data is left out.
  CMaterialCache(TSharedData&& shared, TMaterials&& materials);
  ~CMaterialCache();
  CMaterialCache& operator=(CMaterialCache&& other);

  bool IsReady() const;
  bool AnyHasMtrlType(uint handle) const;
  bool AnyHasData(EMaterialDataId id) const;
  bool AnyHasFlag(EMaterialFlag flag) const;
  // Null when no material has it.
  const NMaterialInstance::CVariableDesc*
  GetMaterialExternalVariableDesc(const NMaterialInstance::CVariableBindingKey& key) const;

  // The names are guesses.
  inline const TSharedData& GetSharedData() const { return mShared; }
  inline const TMaterials& GetMaterials() const { return mMaterials; }
  inline NMaterialInstance::TTraits GetTraits() const { return mTraits; } // of all together, once it is ready

private:
  TSharedData mShared; // what all of the materials have
  TMaterials mMaterials;
  mutable bool mReady;
  mutable NMaterialInstance::TTraits mTraits;
};
CHECK_SIZEOF(CMaterialCache, 0x30);
