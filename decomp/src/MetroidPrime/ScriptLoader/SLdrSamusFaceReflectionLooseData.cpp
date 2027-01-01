// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSamusFaceReflectionLooseData.hpp"

SLdrSamusFaceReflectionLooseData::SLdrSamusFaceReflectionLooseData() {}

SLdrSamusFaceReflectionLooseData::~SLdrSamusFaceReflectionLooseData() {}

void SLdrSamusFaceReflectionLooseData::Load(SLdrSamusFaceReflectionLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x62601b71:
      SLdrFaceReflectionParameters_MP1TypeDef::Load(to.mMode1, in, context);
      break;
    case 0x229df178:
      SLdrFaceReflectionParameters_MP1TypeDef::Load(to.mMode2, in, context);
      break;
    case 0x3382bad0:
      SLdrFaceReflectionParameters_MP1TypeDef::Load(to.mMode3, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSamusFaceReflectionLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x62601b71:
      size += SLdrFaceReflectionParameters_MP1TypeDef::CalculateAllocatedMemorySize(in);
      break;
    case 0x229df178:
      size += SLdrFaceReflectionParameters_MP1TypeDef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3382bad0:
      size += SLdrFaceReflectionParameters_MP1TypeDef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSamusFaceReflectionLooseData::DeepCopyTo(const SLdrSamusFaceReflectionLooseData& from, SLdrSamusFaceReflectionLooseData& to) {
  SLdrFaceReflectionParameters_MP1TypeDef::DeepCopyTo(from.mMode1, to.mMode1);
  SLdrFaceReflectionParameters_MP1TypeDef::DeepCopyTo(from.mMode2, to.mMode2);
  SLdrFaceReflectionParameters_MP1TypeDef::DeepCopyTo(from.mMode3, to.mMode3);
}

SLdrSamusFaceReflectionLooseData SLdrSamusFaceReflectionLooseData::MakeCopy(const SLdrSamusFaceReflectionLooseData& from) {
  SLdrSamusFaceReflectionLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
