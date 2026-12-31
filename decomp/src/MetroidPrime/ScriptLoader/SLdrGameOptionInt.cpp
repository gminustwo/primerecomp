// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionInt.hpp"

SLdrGameOptionInt::SLdrGameOptionInt()
: x8_(CDataEnumValue::Invalid())
, x10_(rstl::string_l("Misc/Game Options"))
, x28_(0)
, x2c_(0)
, x30_(100) {}

SLdrGameOptionInt::~SLdrGameOptionInt() {}

ETypedefInterfaceType SLdrGameOptionInt::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xae78ba5f); }

void SLdrGameOptionInt::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameOptionInt::Clone() const {
  rstl::ncrc_ptr< SLdrGameOptionInt > copy = rstl::make_ncrc_ptr< SLdrGameOptionInt >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameOptionInt::Load(SLdrGameOptionInt& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x69ae86f5:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x0ada0d5d:
      to.x10_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb947228d:
      to.x28_ = in.ReadUint32();
      break;
    case 0x9594f84b:
      to.x2c_ = in.ReadUint32();
      break;
    case 0x84ece391:
      to.x30_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionInt::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionInt::DeepCopyTo(const SLdrGameOptionInt& from, SLdrGameOptionInt& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
}

SLdrGameOptionInt SLdrGameOptionInt::MakeCopy(const SLdrGameOptionInt& from) {
  SLdrGameOptionInt copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameOptionInt);
