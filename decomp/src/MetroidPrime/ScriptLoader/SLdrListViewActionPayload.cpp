// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrListViewActionPayload.hpp"

SLdrListViewActionPayload::SLdrListViewActionPayload() {}

SLdrListViewActionPayload::~SLdrListViewActionPayload() {}

ETypedefInterfaceType SLdrListViewActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x357ec713); }

void SLdrListViewActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrListViewActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrListViewActionPayload > copy = rstl::make_ncrc_ptr< SLdrListViewActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrListViewActionPayload::Load(SLdrListViewActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x66b68adc:
      SLdrListItem::Load(to.mListItem, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrListViewActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x66b68adc:
      size += SLdrListItem::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrListViewActionPayload::DeepCopyTo(const SLdrListViewActionPayload& from, SLdrListViewActionPayload& to) {
  SLdrListItem::DeepCopyTo(from.mListItem, to.mListItem);
}

SLdrListViewActionPayload SLdrListViewActionPayload::MakeCopy(const SLdrListViewActionPayload& from) {
  SLdrListViewActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrListViewActionPayload);
