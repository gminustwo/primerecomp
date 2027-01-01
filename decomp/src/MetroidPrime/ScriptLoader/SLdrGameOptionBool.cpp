// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionBool.hpp"

SLdrGameOptionBool::SLdrGameOptionBool()
: x8_(CDataEnumValue::Invalid())
, x10_(rstl::string_l("Misc/Game Options"))
, x28_(false) {}

SLdrGameOptionBool::~SLdrGameOptionBool() {}

ETypedefInterfaceType SLdrGameOptionBool::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xeeba1127); }

void SLdrGameOptionBool::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameOptionBool::Clone() const {
  rstl::ncrc_ptr< SLdrGameOptionBool > copy = rstl::make_ncrc_ptr< SLdrGameOptionBool >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameOptionBool::Load(SLdrGameOptionBool& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x89be0479:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x4341a2c5:
      to.x10_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf3b8db26:
      to.x28_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionBool::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionBool::DeepCopyTo(const SLdrGameOptionBool& from, SLdrGameOptionBool& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  to.x28_ = from.x28_;
}

SLdrGameOptionBool SLdrGameOptionBool::MakeCopy(const SLdrGameOptionBool& from) {
  SLdrGameOptionBool copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameOptionBool);
