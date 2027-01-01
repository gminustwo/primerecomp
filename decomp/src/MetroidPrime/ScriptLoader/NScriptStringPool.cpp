#include "MetroidPrime/ScriptLoader/NScriptStringPool.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

void CScriptStringPoolBase::SkipStringPoolInStream(CInputStream& in) {
  in.ReadInt32(); // how big a block is
  const uint blocks = in.ReadUint32();
  for (uint i = 0; i < blocks; ++i) {
    const int length = in.ReadInt32();
    in.SkipAhead(ulong(long(length)));
  }
}

// Only checks something in debug builds.
void CScriptStringPoolBase::ValidateStringPoolLookup(int, int, int) const {}

void NScriptStringPool::skip_pooled_string(CInputStream& in) {
  const int place = in.ReadInt32();
  const int length = in.ReadInt32();
  if (place == -1) {
    in.SkipAhead(ulong(long(length)));
  }
}

template < typename String >
const String NScriptStringPool::read_pooled_string(CInputStream& in, const CScriptStringPool< String >* pool) {
  const int place = in.ReadInt32();
  if (place == -1) {
    return String(in);
  }
  const int length = in.ReadInt32();
  if (pool != nullptr) {
    return pool->Lookup(place, length);
  }
  return String();
}

template < typename String >
const rstl::memory_description
NScriptStringPool::calculate_pooled_string_memory(const rstl::memory_description& size, CInputStream& in) {
  skip_pooled_string(in);
  return size;
}

template const rstl::string
NScriptStringPool::read_pooled_string(CInputStream& in, const CScriptStringPool< rstl::string >* pool);
template const rstl::memory_description
NScriptStringPool::calculate_pooled_string_memory< rstl::string >(const rstl::memory_description& size, CInputStream& in);
