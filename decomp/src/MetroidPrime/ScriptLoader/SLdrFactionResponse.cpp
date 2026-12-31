// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFactionResponse.hpp"

SLdrFactionResponse::SLdrFactionResponse()
: x0_(CDataEnumValue::Invalid())
, mResponse(ELdrResponse(0)) {}

SLdrFactionResponse::~SLdrFactionResponse() {}

void SLdrFactionResponse::Load(SLdrFactionResponse& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x65ec4306:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0x0fa39613:
      to.mResponse = LdrToEnum_Response(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFactionResponse::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFactionResponse::DeepCopyTo(const SLdrFactionResponse& from, SLdrFactionResponse& to) {
  to.x0_ = from.x0_;
  to.mResponse = from.mResponse;
}

SLdrFactionResponse SLdrFactionResponse::MakeCopy(const SLdrFactionResponse& from) {
  SLdrFactionResponse copy;
  DeepCopyTo(from, copy);
  return copy;
}
