// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUIButton.hpp"

SLdrUIButton::SLdrUIButton()
: mUIBoundingType(ELdrUIBoundingType(0)) {}

SLdrUIButton::~SLdrUIButton() {}

void SLdrUIButton::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrUIButton::Load(SLdrUIButton& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb839eeb4:
      to.x8_ = NScriptLoader::LoadTypedef< SLdrRectangle >(in, context);
      break;
    case 0x2fa35ea5:
      to.x18_ = NScriptLoader::LoadTypedef< SLdrCircle >(in, context);
      break;
    case 0x240593e5:
      to.mUIBoundingType = LdrToEnum_UIBoundingType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUIButton::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb839eeb4:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x2fa35ea5:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrUIButton::DeepCopyTo(const SLdrUIButton& from, SLdrUIButton& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.mUIBoundingType = from.mUIBoundingType;
}

SLdrUIButton SLdrUIButton::MakeCopy(const SLdrUIButton& from) {
  SLdrUIButton copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrUIButton);
