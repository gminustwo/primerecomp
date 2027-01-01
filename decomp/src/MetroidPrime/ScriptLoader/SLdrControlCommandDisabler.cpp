// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandDisabler.hpp"

SLdrControlCommandDisabler::SLdrControlCommandDisabler()
: x8_()
, x70_(false)
, x71_(false) {}

SLdrControlCommandDisabler::~SLdrControlCommandDisabler() {}

void SLdrControlCommandDisabler::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandDisabler::Load(SLdrControlCommandDisabler& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe239573d:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xa236c2cb:
      to.x70_ = in.ReadBool();
      break;
    case 0xcada4187:
      to.x71_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandDisabler::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe239573d:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlCommandDisabler::DeepCopyTo(const SLdrControlCommandDisabler& from, SLdrControlCommandDisabler& to) {
  to.x8_ = from.x8_;
  to.x70_ = from.x70_;
  to.x71_ = from.x71_;
}

SLdrControlCommandDisabler SLdrControlCommandDisabler::MakeCopy(const SLdrControlCommandDisabler& from) {
  SLdrControlCommandDisabler copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandDisabler);
