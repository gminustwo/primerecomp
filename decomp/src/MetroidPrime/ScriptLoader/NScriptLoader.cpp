#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

#include "MetroidPrime/ScriptLoader/SComplexPropertyLoadEntry.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnumEntry.hpp"
#include "rstl/algorithm.hpp"

namespace {

struct SEntryLess {
  inline bool operator()(const NScriptLoader::SComplexPropertyLoadEntry& entry, uint type) const {
    return entry.mType < type;
  }
  inline bool operator()(uint type, const NScriptLoader::SComplexPropertyLoadEntry& entry) const {
    return type < entry.mType;
  }
  inline bool operator()(const SLdrEnumEntry& entry, uint id) const { return entry.mId < id; }
  inline bool operator()(uint id, const SLdrEnumEntry& entry) const { return id < entry.mId; }
};

} // namespace

template void rstl::sort< NScriptLoader::SComplexPropertyLoadEntry* >(
    NScriptLoader::SComplexPropertyLoadEntry* first, NScriptLoader::SComplexPropertyLoadEntry* last);

NScriptLoader::SLoadEntryLUT& NScriptLoader::GetLoadEntryLUT() {
  static SLoadEntryLUT lut;
  return lut;
}

bool NScriptLoader::AddComplexPropertyLoadEntry(const SComplexPropertyLoadEntry& entry) {
  SLoadEntryLUT& lut = GetLoadEntryLUT();
  lut.mEntries[lut.mCount] = entry;
  ++lut.mCount;
  lut.mSorted = false;
  return true;
}

const NScriptLoader::SComplexPropertyLoadEntry*
NScriptLoader::get_typedef_interface_loader(ETypedefInterfaceType type) {
  SLoadEntryLUT& lut = GetLoadEntryLUT();
  SComplexPropertyLoadEntry* const last = lut.mEntries + lut.mCount;
  if (!lut.mSorted && workaround_deadcode_clangissue()) {
    rstl::sort(lut.mEntries, last);
    lut.mSorted = true;
  }
  const SComplexPropertyLoadEntry* const first = lut.mEntries;
  const SComplexPropertyLoadEntry* const end = last;
  const SComplexPropertyLoadEntry* entry = rstl::binary_find(first, end, uint(type), SEntryLess());
  if (entry != end) {
    return entry;
  }
  if (lut.mExtended != nullptr) {
    const SComplexPropertyLoadEntry* const extended = lut.mExtended;
    const SComplexPropertyLoadEntry* const extendedEnd = extended + lut.mExtendedCount;
    entry = rstl::binary_find(extended, extendedEnd, uint(type), SEntryLess());
    if (entry != extendedEnd) {
      return entry;
    }
  }
  return nullptr;
}

rstl::ncrc_ptr< STypedefInterfaceProperties >
NScriptLoader::LoadTypedefInterfaceSLdrFromCRC32(CInputStream& in, uint type, CScriptLoadContext& context) {
  const ushort size = in.ReadUint16();
  const SComplexPropertyLoadEntry* entry = get_typedef_interface_loader(ETypedefInterfaceType(type));
  rstl::ncrc_ptr< STypedefInterfaceProperties > properties;
  if (entry != nullptr && entry->mConstruct != nullptr) {
    properties = entry->mConstruct(context.GetArena());
    properties->Load(in, context);
  } else {
    in.SkipAhead(size);
  }
  return properties;
}

rstl::ncrc_ptr< STypedefInterfaceProperties >
NScriptLoader::LoadTypedefInterfaceSLdr(CInputStream& in, CScriptLoadContext& context) {
  const uint type = in.ReadUint32();
  if (type != 0) {
    rstl::ncrc_ptr< STypedefInterfaceProperties > properties =
        LoadTypedefInterfaceSLdrFromCRC32(in, type, context);
    return rstl::ncrc_ptr< STypedefInterfaceProperties >(rstl::move(properties)); // not in place: the game moves it
  }
  return rstl::ncrc_ptr< STypedefInterfaceProperties >();
}

rstl::memory_description
NScriptLoader::CalculateAllocatedMemoryForTypedefInterfaceSLdrFromCRC32(CInputStream& in, uint type) {
  const ushort length = in.ReadUint16();
  const ulong end = in.GetReadPosition() + length;
  const SComplexPropertyLoadEntry* entry = get_typedef_interface_loader(ETypedefInterfaceType(type));
  rstl::memory_description size;
  if (entry != nullptr && entry->mSize != nullptr) {
    size += entry->mSize(in);
    if (end > in.GetReadPosition()) {
      in.SkipAhead(end - in.GetReadPosition());
    }
  } else {
    in.SkipAhead(length);
  }
  return size;
}

rstl::memory_description NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(CInputStream& in) {
  const uint type = in.ReadUint32();
  rstl::memory_description size;
  if (type != 0) {
    size += CalculateAllocatedMemoryForTypedefInterfaceSLdrFromCRC32(in, type);
  }
  return size;
}

void NScriptLoader::RegisterExtendedComplexPropertyLoadList(SComplexPropertyLoadEntry* entries, int count) {
  SLoadEntryLUT& lut = GetLoadEntryLUT();
  lut.mExtended = entries;
  lut.mExtendedCount = count;
}

void NScriptLoader::UnregisterExtendedComplexPropertyLoadList(SComplexPropertyLoadEntry* entries) {
  SLoadEntryLUT& lut = GetLoadEntryLUT();
  if (lut.mExtended == entries) {
    lut.mExtended = nullptr;
    lut.mExtendedCount = 0;
  }
}

bool NScriptLoader::LdrFindEnumEntry(int* value, uint id, const SLdrEnumEntry* entries, int count) {
  const SLdrEnumEntry* const last = entries + count;
  const SLdrEnumEntry* entry = rstl::binary_find(entries, last, id, SEntryLess());
  if (entry == last) {
    return false;
  }
  *value = entry->mValue;
  return true;
}
