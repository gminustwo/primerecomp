// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlSchemeCommandIcon.hpp"

SLdrControlSchemeCommandIcon::SLdrControlSchemeCommandIcon()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid())
, x10_(CObjectId::Invalid()) {}

SLdrControlSchemeCommandIcon::~SLdrControlSchemeCommandIcon() {}

ETypedefInterfaceType SLdrControlSchemeCommandIcon::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x08c9bff9); }

void SLdrControlSchemeCommandIcon::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrControlSchemeCommandIcon::Clone() const {
  rstl::ncrc_ptr< SLdrControlSchemeCommandIcon > copy = rstl::make_ncrc_ptr< SLdrControlSchemeCommandIcon >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrControlSchemeCommandIcon::Load(SLdrControlSchemeCommandIcon& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfe96b3aa:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0xfffd96d8:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0xcb8773b6:
      to.x10_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlSchemeCommandIcon::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlSchemeCommandIcon::DeepCopyTo(const SLdrControlSchemeCommandIcon& from, SLdrControlSchemeCommandIcon& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrControlSchemeCommandIcon SLdrControlSchemeCommandIcon::MakeCopy(const SLdrControlSchemeCommandIcon& from) {
  SLdrControlSchemeCommandIcon copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrControlSchemeCommandIcon);
