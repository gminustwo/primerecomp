// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureDeployActionBehavior.hpp"

SLdrCreatureDeployActionBehavior::SLdrCreatureDeployActionBehavior()
: x40_()
, xa8_(CDataEnumValue::Invalid())
, xb0_() {}

SLdrCreatureDeployActionBehavior::~SLdrCreatureDeployActionBehavior() {}

void SLdrCreatureDeployActionBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureDeployActionBehavior::Load(SLdrCreatureDeployActionBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0fd490c7:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x0b024e6f:
      to.x30_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xd8416f13:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0xc076af6f:
      to.xa8_ = CDataEnumValue(in);
      break;
    case 0xbfedc972:
      to.xb0_.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureDeployActionBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0fd490c7:
      NScriptLoader::AddListSize< SLdrCreatureActionCollection >(size, in);
      break;
    case 0x0b024e6f:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xd8416f13:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xbfedc972:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureDeployActionBehavior::DeepCopyTo(const SLdrCreatureDeployActionBehavior& from, SLdrCreatureDeployActionBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.x40_ = from.x40_;
  to.xa8_ = from.xa8_;
  to.xb0_ = from.xb0_;
}

SLdrCreatureDeployActionBehavior SLdrCreatureDeployActionBehavior::MakeCopy(const SLdrCreatureDeployActionBehavior& from) {
  SLdrCreatureDeployActionBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureDeployActionBehavior);
