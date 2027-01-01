// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInventoryConsumable.hpp"

SLdrInventoryConsumable::SLdrInventoryConsumable()
: mItem(CDataEnumValue::Invalid())
, mCount(0) {}

SLdrInventoryConsumable::~SLdrInventoryConsumable() {}

ETypedefInterfaceType SLdrInventoryConsumable::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xdff63833); }

void SLdrInventoryConsumable::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrInventoryConsumable::Clone() const {
  rstl::ncrc_ptr< SLdrInventoryConsumable > copy = rstl::make_ncrc_ptr< SLdrInventoryConsumable >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrInventoryConsumable::Load(SLdrInventoryConsumable& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe66c984d:
      to.mItem = CDataEnumValue(in);
      break;
    case 0xa3b7ee45:
      to.mCount = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInventoryConsumable::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInventoryConsumable::DeepCopyTo(const SLdrInventoryConsumable& from, SLdrInventoryConsumable& to) {
  to.mItem = from.mItem;
  to.mCount = from.mCount;
}

SLdrInventoryConsumable SLdrInventoryConsumable::MakeCopy(const SLdrInventoryConsumable& from) {
  SLdrInventoryConsumable copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrInventoryConsumable);
