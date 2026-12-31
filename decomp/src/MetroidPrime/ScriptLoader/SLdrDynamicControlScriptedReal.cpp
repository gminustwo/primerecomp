// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlScriptedReal.hpp"

SLdrDynamicControlScriptedReal::SLdrDynamicControlScriptedReal()
: mScriptedReal(CDataEnumValue::Invalid()) {}

SLdrDynamicControlScriptedReal::~SLdrDynamicControlScriptedReal() {}

ETypedefInterfaceType SLdrDynamicControlScriptedReal::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xce80aaf5); }

void SLdrDynamicControlScriptedReal::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlScriptedReal::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlScriptedReal > copy = rstl::make_ncrc_ptr< SLdrDynamicControlScriptedReal >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlScriptedReal::Load(SLdrDynamicControlScriptedReal& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7cf22b23:
      to.mScriptedReal = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlScriptedReal::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicControlScriptedReal::DeepCopyTo(const SLdrDynamicControlScriptedReal& from, SLdrDynamicControlScriptedReal& to) {
  to.mScriptedReal = from.mScriptedReal;
}

SLdrDynamicControlScriptedReal SLdrDynamicControlScriptedReal::MakeCopy(const SLdrDynamicControlScriptedReal& from) {
  SLdrDynamicControlScriptedReal copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlScriptedReal);
