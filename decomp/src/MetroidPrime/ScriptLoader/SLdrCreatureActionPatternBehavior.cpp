// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionPatternBehavior.hpp"

SLdrCreatureActionPatternBehavior::SLdrCreatureActionPatternBehavior()
: x40_(CDataEnumValue::Invalid())
, x44_(true) {}

SLdrCreatureActionPatternBehavior::~SLdrCreatureActionPatternBehavior() {}

void SLdrCreatureActionPatternBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureActionPatternBehavior::Load(SLdrCreatureActionPatternBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x38cb4a37:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x3099a646:
      to.x30_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xed8fe4b7:
      to.x40_ = CDataEnumValue(in);
      break;
    case 0x54d3bc31:
      to.x44_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionPatternBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x38cb4a37:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureActionPattern > >(size, in);
      break;
    case 0x3099a646:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionPatternBehavior::DeepCopyTo(const SLdrCreatureActionPatternBehavior& from, SLdrCreatureActionPatternBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
}

SLdrCreatureActionPatternBehavior SLdrCreatureActionPatternBehavior::MakeCopy(const SLdrCreatureActionPatternBehavior& from) {
  SLdrCreatureActionPatternBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureActionPatternBehavior);
