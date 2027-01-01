// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupSelector_Generic.hpp"

SLdrPickupSelector_Generic::SLdrPickupSelector_Generic()
: mPickups() {}

SLdrPickupSelector_Generic::~SLdrPickupSelector_Generic() {}

ETypedefInterfaceType SLdrPickupSelector_Generic::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5108ccd0); }

void SLdrPickupSelector_Generic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPickupSelector_Generic::Clone() const {
  rstl::ncrc_ptr< SLdrPickupSelector_Generic > copy = rstl::make_ncrc_ptr< SLdrPickupSelector_Generic >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPickupSelector_Generic::Load(SLdrPickupSelector_Generic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x930165b4:
      to.mPickups.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupSelector_Generic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x930165b4:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickupSelector_Generic::DeepCopyTo(const SLdrPickupSelector_Generic& from, SLdrPickupSelector_Generic& to) {
  to.mPickups = from.mPickups;
}

SLdrPickupSelector_Generic SLdrPickupSelector_Generic::MakeCopy(const SLdrPickupSelector_Generic& from) {
  SLdrPickupSelector_Generic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPickupSelector_Generic);
