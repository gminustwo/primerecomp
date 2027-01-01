// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUIMenu.hpp"

SLdrUIMenu::SLdrUIMenu()
: x8_(1)
, xc_(-1)
, mUIMenuScrollType(ELdrUIMenuScrollType(0))
, x14_(false) {}

SLdrUIMenu::~SLdrUIMenu() {}

void SLdrUIMenu::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrUIMenu::Load(SLdrUIMenu& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x321284a5:
      to.x8_ = in.ReadInt32();
      break;
    case 0x8b59a8c9:
      to.xc_ = in.ReadInt32();
      break;
    case 0x7245cce2:
      to.mUIMenuScrollType = LdrToEnum_UIMenuScrollType(in);
      break;
    case 0x1113afbd:
      to.x14_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUIMenu::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrUIMenu::DeepCopyTo(const SLdrUIMenu& from, SLdrUIMenu& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.mUIMenuScrollType = from.mUIMenuScrollType;
  to.x14_ = from.x14_;
}

SLdrUIMenu SLdrUIMenu::MakeCopy(const SLdrUIMenu& from) {
  SLdrUIMenu copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrUIMenu);
