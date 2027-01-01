// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTakeDamage.hpp"

SLdrTakeDamage::SLdrTakeDamage()
: x8_(true)
, x9_(true)
, xa_(false) {}

SLdrTakeDamage::~SLdrTakeDamage() {}

void SLdrTakeDamage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTakeDamage::Load(SLdrTakeDamage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4bb7cbcb:
      to.x8_ = in.ReadBool();
      break;
    case 0x2e992f55:
      to.x9_ = in.ReadBool();
      break;
    case 0x3572a7f8:
      to.xa_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTakeDamage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTakeDamage::DeepCopyTo(const SLdrTakeDamage& from, SLdrTakeDamage& to) {
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
}

SLdrTakeDamage SLdrTakeDamage::MakeCopy(const SLdrTakeDamage& from) {
  SLdrTakeDamage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTakeDamage);
