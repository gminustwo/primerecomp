// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDINoteActionPayload.hpp"

SLdrMIDINoteActionPayload::SLdrMIDINoteActionPayload()
: x8_(0)
, xc_(0)
, x10_(0)
, x14_(0)
, x18_(0) {}

SLdrMIDINoteActionPayload::~SLdrMIDINoteActionPayload() {}

ETypedefInterfaceType SLdrMIDINoteActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2801cdd2); }

void SLdrMIDINoteActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMIDINoteActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrMIDINoteActionPayload > copy = rstl::make_ncrc_ptr< SLdrMIDINoteActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMIDINoteActionPayload::Load(SLdrMIDINoteActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8996f23a:
      to.x8_ = in.ReadUint32();
      break;
    case 0xa1887985:
      to.xc_ = in.ReadUint32();
      break;
    case 0x0463e531:
      to.x10_ = in.ReadUint32();
      break;
    case 0x8be26543:
      to.x14_ = in.ReadUint32();
      break;
    case 0x90b08fdb:
      to.x18_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDINoteActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDINoteActionPayload::DeepCopyTo(const SLdrMIDINoteActionPayload& from, SLdrMIDINoteActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
}

SLdrMIDINoteActionPayload SLdrMIDINoteActionPayload::MakeCopy(const SLdrMIDINoteActionPayload& from) {
  SLdrMIDINoteActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMIDINoteActionPayload);
