// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControllerActionMP1.hpp"

SLdrControllerActionMP1::SLdrControllerActionMP1()
: mCommand(0)
, mDeactivateOnClose(false) {}

SLdrControllerActionMP1::~SLdrControllerActionMP1() {}

void SLdrControllerActionMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControllerActionMP1::Load(SLdrControllerActionMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x401e845a:
      to.mCommand = in.ReadInt32();
      break;
    case 0x6d4ff3e1:
      to.mDeactivateOnClose = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControllerActionMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControllerActionMP1::DeepCopyTo(const SLdrControllerActionMP1& from, SLdrControllerActionMP1& to) {
  to.mCommand = from.mCommand;
  to.mDeactivateOnClose = from.mDeactivateOnClose;
}

SLdrControllerActionMP1 SLdrControllerActionMP1::MakeCopy(const SLdrControllerActionMP1& from) {
  SLdrControllerActionMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControllerActionMP1);
