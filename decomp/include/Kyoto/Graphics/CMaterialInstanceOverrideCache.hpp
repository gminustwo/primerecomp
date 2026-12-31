#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMaterialCache;
class CVector3f;
class CVector4f;
class CVector4i;

namespace NMaterialInstance {
class CMaterialInstanceResource;
class CVariableDesc;
struct CVariableBindingKey;
struct CVariableData;
} // namespace NMaterialInstance

// The names of the fields are guesses.
struct SBindingOverrideEntry {
  inline SBindingOverrideEntry(const NMaterialInstance::CMaterialInstanceResource* material)
  : mMaterial(material), mData(nullptr) {}
  inline SBindingOverrideEntry(SBindingOverrideEntry&& other)
  : mMaterial(other.mMaterial), mData(static_cast< rstl::single_ptr< CMaterialInstanceData >&& >(other.mData)) {}

  const NMaterialInstance::CMaterialInstanceResource* mMaterial; // null when nothing of it can be changed
  rstl::single_ptr< CMaterialInstanceData > mData;
};
CHECK_SIZEOF(SBindingOverrideEntry, 0x10);

// A model's own copies of what can be changed in its materials, made when something is changed for the first time.
class CMaterialInstanceOverrideCache {
public:
  static CMaterialInstanceOverrideCache BuildFromMaterialCache(const CMaterialCache& materials);

  CMaterialInstanceOverrideCache(rstl::vector< SBindingOverrideEntry >&& entries);
  CMaterialInstanceOverrideCache(CMaterialInstanceOverrideCache&& other);
  ~CMaterialInstanceOverrideCache();
  CMaterialInstanceOverrideCache& operator=(CMaterialInstanceOverrideCache&& other);

  // False when no material has such a variable.
  bool Bind(const NMaterialInstance::CVariableData& data);
  bool Bind(const rstl::vector< NMaterialInstance::CVariableData >& data);
  bool BindFloat1(const NMaterialInstance::CVariableBindingKey& key, float value);
  bool BindFloat3(const NMaterialInstance::CVariableBindingKey& key, const CVector3f& value);
  bool BindFloat4(const NMaterialInstance::CVariableBindingKey& key, const CVector4f& value);
  bool BindInt1(const NMaterialInstance::CVariableBindingKey& key, int value);
  bool BindInt4(const NMaterialInstance::CVariableBindingKey& key, const CVector4i& value);

  bool HasOverrideData() const;
  const CMaterialInstanceData* GetMaterialInstanceData(uint material) const;

private:
  struct SBindInfo {
    SBindInfo(int entry, const NMaterialInstance::CVariableDesc* variable);

    int mEntry;
    const NMaterialInstance::CVariableDesc* mVariable;
  };

  rstl::optional_object< SBindInfo > FindBindingInfo(const NMaterialInstance::CVariableBindingKey& key, int first);
  void InitializeCache();

  rstl::vector< SBindingOverrideEntry > mEntries; // one for each material, or none
  bool mInitialized;

  template < typename TValue, typename TFunction >
  inline bool BindAll(const NMaterialInstance::CVariableBindingKey& key, const TValue& value, TFunction bind);
};
CHECK_SIZEOF(CMaterialInstanceOverrideCache, 0x18);
