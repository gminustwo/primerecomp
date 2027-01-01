// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionReal.hpp"

SLdrGameOptionReal::SLdrGameOptionReal()
: x8_(CDataEnumValue::Invalid())
, x10_(rstl::string_l("Misc/Game Options"))
, x28_(0.0f)
, x2c_(0.0f)
, x30_(1.0f)
, x34_(0.01f) {}

SLdrGameOptionReal::~SLdrGameOptionReal() {}

ETypedefInterfaceType SLdrGameOptionReal::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf0d3112c); }

void SLdrGameOptionReal::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameOptionReal::Clone() const {
  rstl::ncrc_ptr< SLdrGameOptionReal > copy = rstl::make_ncrc_ptr< SLdrGameOptionReal >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameOptionReal::Load(SLdrGameOptionReal& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x32ffaaec:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x33d4682c:
      to.x10_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7f11cc11:
      to.x28_ = in.ReadReal32();
      break;
    case 0x05b61358:
      to.x2c_ = in.ReadReal32();
      break;
    case 0xd58187cc:
      to.x30_ = in.ReadReal32();
      break;
    case 0xf50985d0:
      to.x34_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionReal::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionReal::DeepCopyTo(const SLdrGameOptionReal& from, SLdrGameOptionReal& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
}

SLdrGameOptionReal SLdrGameOptionReal::MakeCopy(const SLdrGameOptionReal& from) {
  SLdrGameOptionReal copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameOptionReal);
