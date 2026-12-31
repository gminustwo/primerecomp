// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionEnum.hpp"

SLdrGameOptionEnum::SLdrGameOptionEnum()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid())
, x10_(rstl::string_l("Misc/Game Options")) {}

SLdrGameOptionEnum::~SLdrGameOptionEnum() {}

ETypedefInterfaceType SLdrGameOptionEnum::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfd6ab794); }

void SLdrGameOptionEnum::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameOptionEnum::Clone() const {
  rstl::ncrc_ptr< SLdrGameOptionEnum > copy = rstl::make_ncrc_ptr< SLdrGameOptionEnum >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameOptionEnum::Load(SLdrGameOptionEnum& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd36eaa2c:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x79327fa8:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0xca057663:
      to.x10_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionEnum::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionEnum::DeepCopyTo(const SLdrGameOptionEnum& from, SLdrGameOptionEnum& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
}

SLdrGameOptionEnum SLdrGameOptionEnum::MakeCopy(const SLdrGameOptionEnum& from) {
  SLdrGameOptionEnum copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameOptionEnum);
