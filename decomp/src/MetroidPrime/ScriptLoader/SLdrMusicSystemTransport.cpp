// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMusicSystemTransport.hpp"

SLdrMusicSystemTransport::SLdrMusicSystemTransport()
: x78_(false)
, x79_(false) {}

SLdrMusicSystemTransport::~SLdrMusicSystemTransport() {}

void SLdrMusicSystemTransport::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMusicSystemTransport::Load(SLdrMusicSystemTransport& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7b10a22e:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x86f36711:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0x32a3b877:
      to.x78_ = in.ReadBool();
      break;
    case 0x3bc456ca:
      to.x79_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMusicSystemTransport::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7b10a22e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x86f36711:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMusicSystemTransport::DeepCopyTo(const SLdrMusicSystemTransport& from, SLdrMusicSystemTransport& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  to.x79_ = from.x79_;
}

SLdrMusicSystemTransport SLdrMusicSystemTransport::MakeCopy(const SLdrMusicSystemTransport& from) {
  SLdrMusicSystemTransport copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMusicSystemTransport);
