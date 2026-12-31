#pragma once

#include "MetroidPrime/SConnection.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/rc_ptr.hpp"

class CInputStream;
class CScriptLoadContext;

// The structures that connections and links have with them: the number of the kind, or 0 for none, then the structure,
// then the size of something the game skips.
namespace NScriptLoader {

rstl::memory_description SizeofAllocationsForEventCriteriaActionPayloadOrLinkDataSLdrFromStream(CInputStream& in);
rstl::memory_description SizeofAllocationsForEventCriteriaSLdrFromStream(CInputStream& in);
rstl::memory_description SizeofAllocationsForActionPayloadSLdrFromStream(CInputStream& in);
rstl::memory_description SizeofAllocationsForLinkDataSLdrFromStream(CInputStream& in);

const rstl::rc_ptr< const STypedefInterfaceProperties > LoadEventCriteriaSLdr(CInputStream& in,
                                                                              CScriptLoadContext& context);
const rstl::rc_ptr< const SLdrActionPayload > LoadActionPayloadSLdr(CInputStream& in, CScriptLoadContext& context);
const rstl::rc_ptr< const STypedefInterfaceProperties > LoadLinkDataSLdr(CInputStream& in,
                                                                         CScriptLoadContext& context);

} // namespace NScriptLoader
