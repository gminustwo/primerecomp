// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDITransmitter.hpp"

SLdrMIDITransmitter::SLdrMIDITransmitter()
: x8_(CDataEnumValue::Invalid())
, mMIDITransmitterMode(ELdrMIDITransmitterMode(1))
, x3c_(0)
, x40_(0)
, x44_(true) {}

SLdrMIDITransmitter::~SLdrMIDITransmitter() {}

void SLdrMIDITransmitter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDITransmitter::Load(SLdrMIDITransmitter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5eb1bc23:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x15c52705:
      NScriptLoader::LoadTypedefs(to.x10_, in, context);
      break;
    case 0x1e22ef5b:
      to.mMIDITransmitterMode = LdrToEnum_MIDITransmitterMode(in);
      break;
    case 0xfab9bdac:
      to.x3c_ = in.ReadUint32();
      break;
    case 0xd55adbf9:
      to.x40_ = in.ReadUint32();
      break;
    case 0x7b29bbe7:
      to.x44_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDITransmitter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x15c52705:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMIDITransmitter::DeepCopyTo(const SLdrMIDITransmitter& from, SLdrMIDITransmitter& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  to.mMIDITransmitterMode = from.mMIDITransmitterMode;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
}

SLdrMIDITransmitter SLdrMIDITransmitter::MakeCopy(const SLdrMIDITransmitter& from) {
  SLdrMIDITransmitter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDITransmitter);
