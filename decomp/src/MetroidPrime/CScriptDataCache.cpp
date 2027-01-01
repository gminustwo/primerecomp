#include "MetroidPrime/CScriptDataCache.hpp"

#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/NComponentLoader.hpp"
#include "rstl/algorithm.hpp"

CScriptDataCache::CScriptDataCache() : mPropertyCount(0) {}

CScriptDataCache::~CScriptDataCache() { Unload(); }

void CScriptDataCache::Unload() {
  for (int i = 0; i < mProperties.size(); ++i) {
    if (mProperties[i].get() != nullptr && !mProperties[i].owns()) {
      mProperties[i]->~SGOComponentProperties();
    }
  }
  mProperties.clear();
  for (int i = 0; i < mInstances.size(); ++i) {
    if (mInstances[i].get() != nullptr && !mInstances[i].owns()) {
      mInstances[i]->~SGOComponentInstanceData();
    }
  }
  mInstances.clear();
}

void CScriptDataCache::InitializeFromStream(CMemoryInStream& in, EUseArenaAllocator useArena) {
  mStrings = SScriptStringPoolCache(in);
  CScriptStringPoolBase::SkipStringPoolInStream(in);
  if (useArena == kUAA_Yes) {
    rstl::memory_description needed;
    CMemoryInStream ahead(in);
    const CFormDescriptor form(ahead);
    const CChunkDescriptor chunk(ahead);
    const uint properties = ahead.ReadUint32();
    mProperties.reserve(properties);
    mPropertyCount = properties;
    needed += rstl::memory_description::of< rstl::auto_ptr< SGOComponentProperties > >(properties);
    const uint instances = ahead.ReadUint32();
    mInstances.reserve(instances);
    needed += rstl::memory_description::of< rstl::auto_ptr< SGOComponentInstanceData > >(instances);
    const int components = ahead.ReadInt32();
    const ulong componentSize = sizeof(CGuid) + 2 * sizeof(uint);
    needed += rstl::memory_description(alignof(CGuid), components * componentSize);
    ahead.SkipAhead(components * componentSize);
    needed = NScriptLoader::ComputeSizeForComponentProperties(needed, ahead, properties);
    for (int i = 0; i < int(instances); ++i) {
      needed = SGOComponentInstanceData::ComputeSizeFromStream(needed, ahead);
    }
    if (needed.mSize != 0 && needed.mAlignment != 0) {
      mMemory = rstl::owned_memory_arena_allocator(needed);
    }
  }

  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  mProperties.reserve(in.ReadUint32());
  mInstances.reserve(in.ReadUint32());
  const int components = in.ReadInt32();
  mEditorIds.reserve(components);
  for (int i = 0; i < components; ++i) {
    mEditorIds.push_back(CGuid(in));
  }
  mPropertyIndices.reserve(components);
  for (int i = 0; i < components; ++i) {
    mPropertyIndices.push_back(in.ReadUint32());
  }
  mInstanceIndices.reserve(components);
  for (int i = 0; i < components; ++i) {
    mInstanceIndices.push_back(in.ReadUint32());
  }

  rstl::owned_memory_arena_allocator* const arena = mMemory.available() != 0 ? &mMemory : nullptr;
  CScriptLoadContext context(arena, &mStrings);
  for (int i = 0; i < mProperties.capacity(); ++i) {
    SGOComponentProperties* const properties = NScriptLoader::LoadComponentScriptData(in, context);
    mProperties.push_back(
        rstl::auto_ptr< SGOComponentProperties >(properties, arena == nullptr && properties != nullptr));
  }
  for (int i = 0; i < mInstances.capacity(); ++i) {
    if (mMemory.available() != 0) {
      SGOComponentInstanceData* data;
      mMemory.allocate(data, 1);
      new (data) SGOComponentInstanceData(in, mStrings, &mMemory);
      mInstances.push_back(rstl::auto_ptr< SGOComponentInstanceData >(data, false));
    } else {
      mInstances.push_back(
          rstl::auto_ptr< SGOComponentInstanceData >(NEW SGOComponentInstanceData(in, mStrings, nullptr)));
    }
  }
}

void CScriptDataCache::ReadLayerDataFromStream(CMemoryInStream& in) {
  const CFormDescriptor form(in);
  mLayerData.resize_uninitialized(form.GetSize());
  if (mLayerData.size() != 0) {
    in.Get(mLayerData.data(), long(mLayerData.size()), CInputStream::kRA_Advance);
  }
}

const SGOComponentProperties* CScriptDataCache::GetComponentPropertiesByIndex(const CGuid&, uint index) const {
  return int(index) < mProperties.size() ? mProperties[index].get() : nullptr;
}

SGOComponentProperties* CScriptDataCache::ComponentPropertiesByIndex(uint index) {
  return int(index) < mProperties.size() ? mProperties[index].get() : nullptr;
}

const SGOComponentProperties* CScriptDataCache::GetComponentPropertiesByEditorId(const CGuid& id) const {
  ulong index = 0;
  return TryGetIndexForEditorId(id, index) ? GetComponentPropertiesByIndex(id, mPropertyIndices[index]) : nullptr;
}

bool CScriptDataCache::TryGetIndexForEditorId(const CGuid& id, ulong& index) const {
  const rstl::vector< CGuid, allocator >::const_iterator at =
      rstl::binary_find(mEditorIds.begin(), mEditorIds.end(), id, rstl::less< CGuid >());
  if (at == mEditorIds.end()) {
    return false;
  }
  index = at - mEditorIds.begin();
  return true;
}

SGOComponentProperties* CScriptDataCache::ComponentPropertiesByEditorId(const CGuid& id) {
  ulong index = 0;
  return TryGetIndexForEditorId(id, index) ? ComponentPropertiesByIndex(mPropertyIndices[index]) : nullptr;
}

const SGOComponentInstanceData* CScriptDataCache::InstanceDataByIndex(uint index) const {
  return int(index) < mInstances.size() ? mInstances[index].get() : nullptr;
}

const SGOComponentInstanceData* CScriptDataCache::GetInstanceDataByEditorId(const CGuid& id) const {
  ulong index = 0;
  return TryGetIndexForEditorId(id, index) ? InstanceDataByIndex(mInstanceIndices[index]) : nullptr;
}

SGOComponentInstanceData* CScriptDataCache::InstanceDataByEditorId(const CGuid& id) {
  return const_cast< SGOComponentInstanceData* >(GetInstanceDataByEditorId(id));
}
