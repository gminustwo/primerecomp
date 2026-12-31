// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitivesData.hpp"

SLdrCharacterPrimitivesData::SLdrCharacterPrimitivesData() {}

SLdrCharacterPrimitivesData::~SLdrCharacterPrimitivesData() {}

ETypedefInterfaceType SLdrCharacterPrimitivesData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5c2dce7a); }

void SLdrCharacterPrimitivesData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCharacterPrimitivesData::Clone() const {
  rstl::ncrc_ptr< SLdrCharacterPrimitivesData > copy = rstl::make_ncrc_ptr< SLdrCharacterPrimitivesData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCharacterPrimitivesData::Load(SLdrCharacterPrimitivesData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1612ce3c:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCharacterPrimitivesData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1612ce3c:
      NScriptLoader::AddListSize< SLdrCharacterPrimitive >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCharacterPrimitivesData::DeepCopyTo(const SLdrCharacterPrimitivesData& from, SLdrCharacterPrimitivesData& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrCharacterPrimitivesData SLdrCharacterPrimitivesData::MakeCopy(const SLdrCharacterPrimitivesData& from) {
  SLdrCharacterPrimitivesData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCharacterPrimitivesData);
