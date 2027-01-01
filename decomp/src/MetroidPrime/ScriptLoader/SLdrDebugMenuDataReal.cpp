// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataReal.hpp"

SLdrDebugMenuDataReal::SLdrDebugMenuDataReal()
: mName(rstl::string_l(""))
, mDefault(0.0f)
, x24_(0.0f)
, x28_(1.0f)
, x2c_(0.1f) {}

SLdrDebugMenuDataReal::~SLdrDebugMenuDataReal() {}

ETypedefInterfaceType SLdrDebugMenuDataReal::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb1d91b9f); }

void SLdrDebugMenuDataReal::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDebugMenuDataReal::Clone() const {
  rstl::ncrc_ptr< SLdrDebugMenuDataReal > copy = rstl::make_ncrc_ptr< SLdrDebugMenuDataReal >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDebugMenuDataReal::Load(SLdrDebugMenuDataReal& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x902ffa15:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xe2ea72f7:
      to.mDefault = in.ReadReal32();
      break;
    case 0x1a6fbcc2:
      to.x24_ = in.ReadReal32();
      break;
    case 0xbe2e7292:
      to.x28_ = in.ReadReal32();
      break;
    case 0x48b3ba87:
      to.x2c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebugMenuDataReal::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDebugMenuDataReal::DeepCopyTo(const SLdrDebugMenuDataReal& from, SLdrDebugMenuDataReal& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  to.mDefault = from.mDefault;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
}

SLdrDebugMenuDataReal SLdrDebugMenuDataReal::MakeCopy(const SLdrDebugMenuDataReal& from) {
  SLdrDebugMenuDataReal copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDebugMenuDataReal);
