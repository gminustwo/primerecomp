// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIReceiver.hpp"

SLdrMIDIReceiver::SLdrMIDIReceiver()
: x8_(CDataEnumValue::Invalid())
, x60_(true) {}

SLdrMIDIReceiver::~SLdrMIDIReceiver() {}

void SLdrMIDIReceiver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDIReceiver::Load(SLdrMIDIReceiver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x36634024:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x17414923:
      NScriptLoader::LoadTypedefs(to.x10_, in, context);
      break;
    case 0xcf90ca29:
      NScriptLoader::LoadTypedefs(to.x38_, in, context);
      break;
    case 0xc76d380c:
      to.x60_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIReceiver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x17414923:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrMIDINoteEventCriteria > >(size, in);
      break;
    case 0xcf90ca29:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMIDIReceiver::DeepCopyTo(const SLdrMIDIReceiver& from, SLdrMIDIReceiver& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  NScriptLoader::DeepCopy(from.x38_, to.x38_);
  to.x60_ = from.x60_;
}

SLdrMIDIReceiver SLdrMIDIReceiver::MakeCopy(const SLdrMIDIReceiver& from) {
  SLdrMIDIReceiver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDIReceiver);
