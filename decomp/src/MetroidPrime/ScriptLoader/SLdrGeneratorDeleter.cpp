// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGeneratorDeleter.hpp"

SLdrGeneratorDeleter::SLdrGeneratorDeleter() {}

SLdrGeneratorDeleter::~SLdrGeneratorDeleter() {}

void SLdrGeneratorDeleter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGeneratorDeleter::Load(SLdrGeneratorDeleter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xef66f870:
      SLdrGenerateDeleterOptions::Load(to.mGenerateDeleterOptions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGeneratorDeleter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xef66f870:
      size += SLdrGenerateDeleterOptions::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGeneratorDeleter::DeepCopyTo(const SLdrGeneratorDeleter& from, SLdrGeneratorDeleter& to) {
  SLdrGenerateDeleterOptions::DeepCopyTo(from.mGenerateDeleterOptions, to.mGenerateDeleterOptions);
}

SLdrGeneratorDeleter SLdrGeneratorDeleter::MakeCopy(const SLdrGeneratorDeleter& from) {
  SLdrGeneratorDeleter copy;
  DeepCopyTo(from, copy);
  return copy;
}
