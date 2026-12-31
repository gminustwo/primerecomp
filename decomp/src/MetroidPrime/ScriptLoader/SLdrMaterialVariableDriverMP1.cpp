// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMaterialVariableDriverMP1.hpp"

SLdrMaterialVariableDriverMP1::SLdrMaterialVariableDriverMP1() {}

SLdrMaterialVariableDriverMP1::~SLdrMaterialVariableDriverMP1() {}

void SLdrMaterialVariableDriverMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMaterialVariableDriverMP1::Load(SLdrMaterialVariableDriverMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0238c7cb:
      SLdrMaterialVariableInfoMP1::Load(to.mMaterialVariableInfoMP1, in, context);
      break;
    case 0x4a2d414a:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMaterialVariableDriverMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0238c7cb:
      size += SLdrMaterialVariableInfoMP1::CalculateAllocatedMemorySize(in);
      break;
    case 0x4a2d414a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMaterialVariableDriverMP1::DeepCopyTo(const SLdrMaterialVariableDriverMP1& from, SLdrMaterialVariableDriverMP1& to) {
  SLdrMaterialVariableInfoMP1::DeepCopyTo(from.mMaterialVariableInfoMP1, to.mMaterialVariableInfoMP1);
  to.mSpline = from.mSpline;
}

SLdrMaterialVariableDriverMP1 SLdrMaterialVariableDriverMP1::MakeCopy(const SLdrMaterialVariableDriverMP1& from) {
  SLdrMaterialVariableDriverMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMaterialVariableDriverMP1);
