// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAttackTypeTo4CC.hpp"

SLdrAttackTypeTo4CC::SLdrAttackTypeTo4CC()
: mAttackType(CDataEnumValue::Invalid())
, mFourCC(rstl::string_l("????"))
, mName(rstl::string_l("?")) {}

SLdrAttackTypeTo4CC::~SLdrAttackTypeTo4CC() {}

void SLdrAttackTypeTo4CC::Load(SLdrAttackTypeTo4CC& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeabdb583:
      to.mAttackType = CDataEnumValue(in);
      break;
    case 0x3c12d10f:
      to.mFourCC = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf5ed5a66:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAttackTypeTo4CC::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAttackTypeTo4CC::DeepCopyTo(const SLdrAttackTypeTo4CC& from, SLdrAttackTypeTo4CC& to) {
  to.mAttackType = from.mAttackType;
  NScriptLoader::DeepCopy(from.mFourCC, to.mFourCC);
  NScriptLoader::DeepCopy(from.mName, to.mName);
}

SLdrAttackTypeTo4CC SLdrAttackTypeTo4CC::MakeCopy(const SLdrAttackTypeTo4CC& from) {
  SLdrAttackTypeTo4CC copy;
  DeepCopyTo(from, copy);
  return copy;
}
