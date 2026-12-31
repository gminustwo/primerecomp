#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/NScriptLoaderMP1.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/NScriptStringPool.hpp"
#include "MetroidPrime/ScriptLoader/SGOComponentProperties.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

// Loading of property structures (SLdr...). A structure in a file is the number of its properties, then for each
// its id, the size of its value and the value. Ids that aren't known are skipped.

typedef rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > SLdrAllocator;
template < typename T >
using TSLdrVector = rstl::vector< T, SLdrAllocator >;

namespace NScriptLoader {

rstl::ncrc_ptr< STypedefInterfaceProperties > LoadTypedefInterfaceSLdr(CInputStream& in,
                                                                      CScriptLoadContext& context);
rstl::memory_description SizeofAllocationsForTypedefInterfaceFromStream(CInputStream& in);

template < typename T >
using TTypedefBlock = rstl::rc_ptr_private::rc_ptr_allocator_control_block< T, SLdrAllocator >;

template < typename T >
const rstl::ncrc_ptr< STypedefInterfaceProperties >
ConstructProperties(rstl::owned_memory_arena_allocator* arena) {
  return rstl::allocate_ncrc_ptr< T >(SLdrAllocator(arena));
}

// Eight bytes more than ConstructProperties takes.
template < typename T >
const rstl::memory_description SizeofAllocatedProperties(CInputStream& in) {
  return rstl::memory_description(alignof(TTypedefBlock< T >), sizeof(TTypedefBlock< T >) + 8) +
         T::CalculateAllocatedMemorySize(in);
}

// ---- The rest are this decompilation's own: what the loaders have in common.

template < typename T >
inline rstl::rc_ptr< T > LoadTypedef(CInputStream& in, CScriptLoadContext& context) {
  return rstl::static_pointer_cast< T >(LoadTypedefInterfaceSLdr(in, context));
}

// One element of a list.
template < typename T >
struct TElement { // a structure
  static inline void Load(T& to, CInputStream& in, CScriptLoadContext& context) { T::Load(to, in, context); }
  static inline void DeepCopy(const T& from, T& to) { T::DeepCopyTo(from, to); }
  static inline void AddSize(rstl::memory_description& size, CInputStream& in) {
    size += T::CalculateAllocatedMemorySize(in);
  }
};

template < typename T >
struct TElement< rstl::rc_ptr< T > > { // any structure of a kind
  static inline void DeepCopy(const rstl::rc_ptr< T >& from, rstl::rc_ptr< T >& to) {
    if (from.get() != nullptr) {
      to = rstl::static_pointer_cast< T >(from->Clone());
    } else {
      to = rstl::rc_ptr< T >();
    }
  }
  static inline void AddSize(rstl::memory_description& size, CInputStream& in) {
    size += SizeofAllocationsForTypedefInterfaceFromStream(in);
  }
};

template <>
struct TElement< rstl::string > {
  // Not a reference to the same text: that one belongs to the level.
  static inline void DeepCopy(const rstl::string& from, rstl::string& to) { to = rstl::string(from.data()); }
  static inline void AddSize(rstl::memory_description& size, CInputStream& in) {
    size = NScriptStringPool::calculate_pooled_string_memory< rstl::string >(size, in);
  }
};

template < typename T >
inline void DeepCopy(const T& from, T& to) {
  TElement< T >::DeepCopy(from, to);
}

template < typename T >
inline void DeepCopy(const TSLdrVector< T >& from, TSLdrVector< T >& to) {
  to.resize(ulong(from.size()));
  for (int i = 0; i < from.size(); ++i) {
    TElement< T >::DeepCopy(from[i], to[i]);
  }
}

// A list that already has the right length isn't emptied first: the new elements go behind the old ones.
template < typename T >
inline int StartList(TSLdrVector< T >& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadInt32();
  if (to.size() != count) {
    to = TSLdrVector< T >(SLdrAllocator(context.GetArena()));
    to.clear();
    to.reserve(ulong(count));
  }
  return count;
}

template < typename T >
inline void LoadStructures(TSLdrVector< T >& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = StartList(to, in, context);
  for (int i = 0; i != count; ++i) {
    to.emplace_back();
    T::Load(to.back(), in, context);
  }
}

template < typename T >
inline void LoadTypedefs(TSLdrVector< rstl::rc_ptr< T > >& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = StartList(to, in, context);
  for (int i = 0; i != count; ++i) {
    to.push_back(LoadTypedef< T >(in, context));
  }
}

inline void LoadTexts(TSLdrVector< rstl::string >& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = StartList(to, in, context);
  for (int i = 0; i != count; ++i) {
    to.push_back(NScriptStringPool::read_pooled_string(in, context.GetStringPool()));
  }
}

template < typename T >
inline void LoadValues(TSLdrVector< T >& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = StartList(to, in, context);
  for (int i = 0; i != count; ++i) {
    to.push_back(in.Get< T >());
  }
}

// Values of the data's enums and checksums are read in place.
inline void LoadValues(TSLdrVector< CDataEnumValue >& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = StartList(to, in, context);
  for (int i = 0; i != count; ++i) {
    to.emplace_back(in);
  }
}

inline void LoadValues(TSLdrVector< CStringCRC32 >& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = StartList(to, in, context);
  for (int i = 0; i != count; ++i) {
    to.emplace_back();
    to.back().FromStream(in);
  }
}

// Enums the files name by a number.
template < typename T, typename TLoaded >
inline void LoadEnums(TSLdrVector< T >& to, CInputStream& in, CScriptLoadContext& context,
                      TLoaded (*toEnum)(CInputStream&)) {
  const int count = StartList(to, in, context);
  for (int i = 0; i != count; ++i) {
    to.push_back(T(toEnum(in)));
  }
}

// The room for a list whose elements need more of their own.
template < typename T >
inline void AddListSize(rstl::memory_description& size, CInputStream& in) {
  const uint count = in.ReadUint32();
  size += rstl::memory_description::of< T >(count);
  for (uint i = 0; i != count; ++i) {
    TElement< T >::AddSize(size, in);
  }
}

// The room for a list of plain values. Only looks at the count.
template < typename T >
inline void AddValuesSize(rstl::memory_description& size, CInputStream& in) {
  size += rstl::memory_description::of< T >(in.ReadUint32(CInputStream::kRA_Peek));
}

} // namespace NScriptLoader

// A component's properties in the arena, or on the heap without one.
template < typename T >
SGOComponentProperties* ConstructProperties(rstl::owned_memory_arena_allocator* arena) {
  if (arena != nullptr) {
    T* room;
    arena->allocate(room, 1);
    return ::new (static_cast< void* >(room)) T();
  }
  return NEW T();
}

template < typename T >
const rstl::memory_description ComputeComponentPropertiesSize(CInputStream& in, rstl::memory_description size) {
  return size + rstl::memory_description::of< T >() + T::CalculateAllocatedMemorySize(in);
}

// The structures that go into Prime 1's own list of load entries.
template < typename T >
struct TIsTypedefMP1 {
  static const bool value = false;
};
#define SLDR_TYPEDEF_MP1(T)                                                                                            \
  struct T;                                                                                                            \
  template <>                                                                                                          \
  struct TIsTypedefMP1< T > {                                                                                          \
    static const bool value = true;                                                                                    \
  }
SLDR_TYPEDEF_MP1(SLdrMP1CameraBehaviorData);
SLDR_TYPEDEF_MP1(SLdrPlayerVisorMP1EventCriteria);
SLDR_TYPEDEF_MP1(SLdrScanStateEventMP1EventCriteria);
SLDR_TYPEDEF_MP1(SLdrDeltaTimeModifier_MP1PlayerSpeed);
SLDR_TYPEDEF_MP1(SLdrMetroidPrimeVulnerabilityCriteria);
SLDR_TYPEDEF_MP1(SLdrPlayerMorphBallStateMP1EventCriteria);
SLDR_TYPEDEF_MP1(SLdrPerformanceTestPathCameraMP1BehaviorData);

// Every typedef adds its load entry at the start. The game has the type as a constant here.
template < typename T >
inline bool AddTypedefLoadEntry() {
  NScriptLoader::SComplexPropertyLoadEntry entry;
  entry.mType = T().GetTypedefInterfaceType();
  entry.mConstruct = &NScriptLoader::ConstructProperties< T >;
  entry.mSize = &NScriptLoader::SizeofAllocatedProperties< T >;
  return TIsTypedefMP1< T >::value ? NScriptLoaderMP1::AddComplexPropertyLoadEntry(entry)
                                   : NScriptLoader::AddComplexPropertyLoadEntry(entry);
}

// What the game has for every kind of component, and for every structure a typedef can be.
#define SLDR_COMPONENT(T)                                                                                              \
  template SGOComponentProperties* ConstructProperties< T >(rstl::owned_memory_arena_allocator*);                      \
  template const rstl::memory_description ComputeComponentPropertiesSize< T >(CInputStream&, rstl::memory_description)

#define SLDR_TYPEDEF(T)                                                                                                \
  bool T##_return_true() { return true; }                                                                              \
  template class rstl::rc_ptr_private::rc_ptr_emplace_control_block< T >;                                              \
  template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<                                                 \
      T, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >;                                             \
  template rstl::ncrc_ptr< T > rstl::allocate_ncrc_ptr< T >(                                                           \
      const rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >&);                                          \
  template const rstl::ncrc_ptr< STypedefInterfaceProperties > NScriptLoader::ConstructProperties< T >(                \
      rstl::owned_memory_arena_allocator*);                                                                            \
  template const rstl::memory_description NScriptLoader::SizeofAllocatedProperties< T >(CInputStream&);                \
  static const bool sIsRegistered = AddTypedefLoadEntry< T >()
