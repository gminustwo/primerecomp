// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionFactionResponse.hpp"

SLdrTargetPriorityCriterionFactionResponse::SLdrTargetPriorityCriterionFactionResponse()
: mResponse(ELdrResponse(0)) {}

SLdrTargetPriorityCriterionFactionResponse::~SLdrTargetPriorityCriterionFactionResponse() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionFactionResponse::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x7cc0eaa2); }

void SLdrTargetPriorityCriterionFactionResponse::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionFactionResponse::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionFactionResponse > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionFactionResponse >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionFactionResponse::Load(SLdrTargetPriorityCriterionFactionResponse& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x10a6d88d:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    case 0x31aca639:
      to.mResponse = LdrToEnum_Response(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionFactionResponse::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x10a6d88d:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionFactionResponse::DeepCopyTo(const SLdrTargetPriorityCriterionFactionResponse& from, SLdrTargetPriorityCriterionFactionResponse& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
  to.mResponse = from.mResponse;
}

SLdrTargetPriorityCriterionFactionResponse SLdrTargetPriorityCriterionFactionResponse::MakeCopy(const SLdrTargetPriorityCriterionFactionResponse& from) {
  SLdrTargetPriorityCriterionFactionResponse copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionFactionResponse);
