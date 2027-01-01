// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInventoryPowerup.hpp"

SLdrInventoryPowerup::SLdrInventoryPowerup()
: mItem(CDataEnumValue::Invalid())
, mHasItem(false) {}

SLdrInventoryPowerup::~SLdrInventoryPowerup() {}

ETypedefInterfaceType SLdrInventoryPowerup::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x71fb80c6); }

void SLdrInventoryPowerup::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrInventoryPowerup::Clone() const {
  rstl::ncrc_ptr< SLdrInventoryPowerup > copy = rstl::make_ncrc_ptr< SLdrInventoryPowerup >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrInventoryPowerup::Load(SLdrInventoryPowerup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6e290972:
      to.mItem = CDataEnumValue(in);
      break;
    case 0xb1eccbdf:
      to.mHasItem = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInventoryPowerup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInventoryPowerup::DeepCopyTo(const SLdrInventoryPowerup& from, SLdrInventoryPowerup& to) {
  to.mItem = from.mItem;
  to.mHasItem = from.mHasItem;
}

SLdrInventoryPowerup SLdrInventoryPowerup::MakeCopy(const SLdrInventoryPowerup& from) {
  SLdrInventoryPowerup copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrInventoryPowerup);
