#include "Kyoto/Graphics/CMaterialInstanceOverrideCache.hpp"

#include "Kyoto/Graphics/CMaterialCache.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

using NMaterialInstance::CVariableBindingKey;
using NMaterialInstance::CVariableData;

CMaterialInstanceOverrideCache CMaterialInstanceOverrideCache::BuildFromMaterialCache(const CMaterialCache& cache) {
  const CMaterialCache::TMaterials& materials = cache.GetMaterials();
  rstl::vector< SBindingOverrideEntry > entries;
  for (uint i = 0; i < materials.size(); ++i) {
    if (materials[i].HasVariables()) {
      entries.reserve(materials.size());
      for (uint j = 0; j < materials.size(); ++j) {
        entries.push_back(SBindingOverrideEntry(materials[j].HasVariables() ? &materials[j] : nullptr));
      }
      break;
    }
  }
  return CMaterialInstanceOverrideCache(static_cast< rstl::vector< SBindingOverrideEntry >&& >(entries));
}

CMaterialInstanceOverrideCache::CMaterialInstanceOverrideCache(rstl::vector< SBindingOverrideEntry >&& entries)
: mEntries(static_cast< rstl::vector< SBindingOverrideEntry >&& >(entries)), mInitialized(false) {}

CMaterialInstanceOverrideCache::~CMaterialInstanceOverrideCache() {}

CMaterialInstanceOverrideCache::CMaterialInstanceOverrideCache(CMaterialInstanceOverrideCache&& other)
: mEntries(static_cast< rstl::vector< SBindingOverrideEntry >&& >(other.mEntries))
, mInitialized(other.mInitialized) {}

CMaterialInstanceOverrideCache& CMaterialInstanceOverrideCache::operator=(CMaterialInstanceOverrideCache&& other) {
  mEntries = static_cast< rstl::vector< SBindingOverrideEntry >&& >(other.mEntries);
  mInitialized = other.mInitialized;
  return *this;
}

template < typename TValue, typename TFunction >
inline bool CMaterialInstanceOverrideCache::BindAll(const CVariableBindingKey& key, const TValue& value,
                                                    TFunction bind) {
  rstl::optional_object< SBindInfo > info = FindBindingInfo(key, 0);
  if (!info.valid()) {
    return false;
  }
  bool bound = true;
  while (info.valid()) {
    bound &= bind(*mEntries[info->mEntry].mData, *info->mVariable, value);
    info = FindBindingInfo(key, info->mEntry + 1);
  }
  return bound;
}

bool CMaterialInstanceOverrideCache::Bind(const CVariableData& data) {
  return BindAll(data.mKey, data, NMaterialInstance::bind_variable);
}

rstl::optional_object< CMaterialInstanceOverrideCache::SBindInfo >
CMaterialInstanceOverrideCache::FindBindingInfo(const CVariableBindingKey& key, int first) {
  if (!mInitialized) {
    InitializeCache();
  }
  const uint hash = key.GetMaterialSetHash();
  for (int i = first; i < mEntries.size(); ++i) {
    const NMaterialInstance::CMaterialInstanceResource* material = mEntries[i].mMaterial;
    if (material != nullptr && material->GetMaterialSetHash() == hash) {
      if (const NMaterialInstance::CVariableDesc* variable = material->GetVariableDesc(key.GetDataDef())) {
        return SBindInfo(i, variable);
      }
    }
  }
  return rstl::optional_object< SBindInfo >();
}

bool CMaterialInstanceOverrideCache::Bind(const rstl::vector< CVariableData >& data) {
  bool bound = true;
  for (const CVariableData& variable : data) {
    bound &= Bind(variable);
  }
  return bound;
}

bool CMaterialInstanceOverrideCache::BindFloat1(const CVariableBindingKey& key, float value) {
  return BindAll(key, value, NMaterialInstance::bind_variable_float1);
}

bool CMaterialInstanceOverrideCache::BindFloat3(const CVariableBindingKey& key, const CVector3f& value) {
  return BindAll(key, value, NMaterialInstance::bind_variable_float3);
}

bool CMaterialInstanceOverrideCache::BindFloat4(const CVariableBindingKey& key, const CVector4f& value) {
  return BindAll(key, value, NMaterialInstance::bind_variable_float4);
}

bool CMaterialInstanceOverrideCache::BindInt1(const CVariableBindingKey& key, int value) {
  return BindAll(key, value, NMaterialInstance::bind_variable_int1);
}

bool CMaterialInstanceOverrideCache::BindInt4(const CVariableBindingKey& key, const CVector4i& value) {
  return BindAll(key, value, NMaterialInstance::bind_variable_int4);
}

bool CMaterialInstanceOverrideCache::HasOverrideData() const {
  return mInitialized;
}

const CMaterialInstanceData* CMaterialInstanceOverrideCache::GetMaterialInstanceData(uint material) const {
  return material < mEntries.size() ? mEntries[material].mData.get() : nullptr;
}

CMaterialInstanceOverrideCache::SBindInfo::SBindInfo(int entry, const NMaterialInstance::CVariableDesc* variable)
: mEntry(entry), mVariable(variable) {}

void CMaterialInstanceOverrideCache::InitializeCache() {
  mInitialized = true;
  for (SBindingOverrideEntry& entry : mEntries) {
    if (entry.mMaterial != nullptr && entry.mMaterial->HasVariables()) {
      entry.mData = entry.mMaterial->CloneExternalVariables();
    }
  }
}
