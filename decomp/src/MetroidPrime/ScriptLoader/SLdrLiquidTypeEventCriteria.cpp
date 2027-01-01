// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLiquidTypeEventCriteria.hpp"

SLdrLiquidTypeEventCriteria::SLdrLiquidTypeEventCriteria()
: x8_()
, x70_(true) {}

SLdrLiquidTypeEventCriteria::~SLdrLiquidTypeEventCriteria() {}

ETypedefInterfaceType SLdrLiquidTypeEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x19bd33ba); }

void SLdrLiquidTypeEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLiquidTypeEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrLiquidTypeEventCriteria > copy = rstl::make_ncrc_ptr< SLdrLiquidTypeEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLiquidTypeEventCriteria::Load(SLdrLiquidTypeEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5137cfb8:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x28edbed7:
      to.x70_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLiquidTypeEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5137cfb8:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLiquidTypeEventCriteria::DeepCopyTo(const SLdrLiquidTypeEventCriteria& from, SLdrLiquidTypeEventCriteria& to) {
  to.x8_ = from.x8_;
  to.x70_ = from.x70_;
}

SLdrLiquidTypeEventCriteria SLdrLiquidTypeEventCriteria::MakeCopy(const SLdrLiquidTypeEventCriteria& from) {
  SLdrLiquidTypeEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLiquidTypeEventCriteria);
