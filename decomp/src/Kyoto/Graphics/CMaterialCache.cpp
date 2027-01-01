#include "Kyoto/Graphics/CMaterialCache.hpp"

CMaterialCache::CMaterialCache() : mReady(false) {}

CMaterialCache::CMaterialCache(TSharedData&& shared, TMaterials&& materials)
: mMaterials(rstl::move(materials)), mReady(false) {
  for (rstl::single_ptr< CMaterialInstanceData >& data : shared) {
    if (data.get() != nullptr && (!data->DataMask().IsEmpty() || data->GetFlags().GetBits() != 0)) {
      mShared.emplace_back(rstl::move(data));
    }
  }
}

CMaterialCache::~CMaterialCache() {}

CMaterialCache& CMaterialCache::operator=(CMaterialCache&& other) {
  mShared = rstl::move(other.mShared);
  mMaterials = rstl::move(other.mMaterials);
  mReady = other.mReady;
  mTraits = other.mTraits;
  return *this;
}

bool CMaterialCache::IsReady() const {
  for (const rstl::single_ptr< CMaterialInstanceData >& data : mShared) {
    if (!data->IsReady()) {
      return false;
    }
  }
  for (const NMaterialInstance::CMaterialInstanceResource& material : mMaterials) {
    if (!material.IsLoadedAndReady()) {
      return false;
    }
  }
  if (!mReady) {
    uchar traits = 0;
    for (const NMaterialInstance::CMaterialInstanceResource& material : mMaterials) {
      traits |= material.GetTraits().GetBits();
    }
    mTraits = NMaterialInstance::TTraits(traits);
    mReady = true;
  }
  return true;
}

bool CMaterialCache::AnyHasMtrlType(uint handle) const {
  for (const rstl::single_ptr< CMaterialInstanceData >& data : mShared) {
    if (uint(data->GetMaterialHandle()) == handle) {
      return true;
    }
  }
  for (const NMaterialInstance::CMaterialInstanceResource& material : mMaterials) {
    if (uint(material.GetData()->GetMaterialHandle()) == handle) {
      return true;
    }
  }
  return false;
}

bool CMaterialCache::AnyHasData(EMaterialDataId id) const {
  for (const rstl::single_ptr< CMaterialInstanceData >& data : mShared) {
    if (data->GetDataMask().Has(id)) {
      return true;
    }
  }
  for (const NMaterialInstance::CMaterialInstanceResource& material : mMaterials) {
    if (material.GetData()->GetDataMask().Has(id)) {
      return true;
    }
  }
  return false;
}

bool CMaterialCache::AnyHasFlag(EMaterialFlag flag) const {
  for (const rstl::single_ptr< CMaterialInstanceData >& data : mShared) {
    if (data->GetFlags().Has(flag)) {
      return true;
    }
  }
  for (const NMaterialInstance::CMaterialInstanceResource& material : mMaterials) {
    if (material.GetData()->GetFlags().Has(flag)) {
      return true;
    }
  }
  return false;
}

const NMaterialInstance::CVariableDesc*
CMaterialCache::GetMaterialExternalVariableDesc(const NMaterialInstance::CVariableBindingKey& key) const {
  for (const NMaterialInstance::CMaterialInstanceResource& material : mMaterials) {
    const NMaterialInstance::CVariableDesc* variable = material.GetVariableDesc(key);
    if (variable != nullptr) {
      return variable;
    }
  }
  return nullptr;
}
