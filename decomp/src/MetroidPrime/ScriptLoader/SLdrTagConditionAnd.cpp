// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTagConditionAnd.hpp"

SLdrTagConditionAnd::SLdrTagConditionAnd()
: mInvert(false) {}

SLdrTagConditionAnd::~SLdrTagConditionAnd() {}

ETypedefInterfaceType SLdrTagConditionAnd::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcd12cb97); }

void SLdrTagConditionAnd::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTagConditionAnd::Clone() const {
  rstl::ncrc_ptr< SLdrTagConditionAnd > copy = rstl::make_ncrc_ptr< SLdrTagConditionAnd >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTagConditionAnd::Load(SLdrTagConditionAnd& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x549528a5:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    case 0xaea243b3:
      to.mInvert = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTagConditionAnd::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x549528a5:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrITagCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTagConditionAnd::DeepCopyTo(const SLdrTagConditionAnd& from, SLdrTagConditionAnd& to) {
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
  to.mInvert = from.mInvert;
}

SLdrTagConditionAnd SLdrTagConditionAnd::MakeCopy(const SLdrTagConditionAnd& from) {
  SLdrTagConditionAnd copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTagConditionAnd);
