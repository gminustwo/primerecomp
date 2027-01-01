#include "MetroidPrime/ScriptLoader/NConnectionLoader.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/ScriptLoader/SComplexPropertyLoadEntry.hpp"

namespace NScriptLoader {

rstl::memory_description SizeofAllocationsForEventCriteriaActionPayloadOrLinkDataSLdrFromStream(CInputStream& in) {
  rstl::memory_description size;
  if (const uint type = in.ReadUint32()) {
    size += CalculateAllocatedMemoryForTypedefInterfaceSLdrFromCRC32(in, type);
    in.SkipAhead(size_t(long(int(in.ReadUint32()))));
  }
  return size;
}

rstl::memory_description SizeofAllocationsForEventCriteriaSLdrFromStream(CInputStream& in) {
  return SizeofAllocationsForEventCriteriaActionPayloadOrLinkDataSLdrFromStream(in);
}

rstl::memory_description SizeofAllocationsForActionPayloadSLdrFromStream(CInputStream& in) {
  return SizeofAllocationsForEventCriteriaActionPayloadOrLinkDataSLdrFromStream(in);
}

rstl::memory_description SizeofAllocationsForLinkDataSLdrFromStream(CInputStream& in) {
  return SizeofAllocationsForEventCriteriaActionPayloadOrLinkDataSLdrFromStream(in);
}

namespace {

template < typename T >
inline rstl::rc_ptr< T > LoadOptional(CInputStream& in, CScriptLoadContext& context) {
  if (const uint type = in.ReadUint32()) {
    const rstl::rc_ptr< T > loaded =
        rstl::static_pointer_cast< T >(rstl::rc_ptr< STypedefInterfaceProperties >(
            LoadTypedefInterfaceSLdrFromCRC32(in, type, context)));
    in.SkipAhead(size_t(long(int(in.ReadUint32()))));
    return loaded;
  }
  return rstl::rc_ptr< T >();
}

} // namespace

const rstl::rc_ptr< const STypedefInterfaceProperties > LoadEventCriteriaSLdr(CInputStream& in,
                                                                              CScriptLoadContext& context) {
  return LoadOptional< const STypedefInterfaceProperties >(in, context);
}

const rstl::rc_ptr< const SLdrActionPayload > LoadActionPayloadSLdr(CInputStream& in, CScriptLoadContext& context) {
  return LoadOptional< const SLdrActionPayload >(in, context);
}

const rstl::rc_ptr< const STypedefInterfaceProperties > LoadLinkDataSLdr(CInputStream& in,
                                                                         CScriptLoadContext& context) {
  return LoadOptional< const STypedefInterfaceProperties >(in, context);
}

} // namespace NScriptLoader
