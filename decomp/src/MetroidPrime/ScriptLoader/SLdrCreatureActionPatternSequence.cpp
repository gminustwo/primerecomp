// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionPatternSequence.hpp"

SLdrCreatureActionPatternSequence::SLdrCreatureActionPatternSequence() {}

SLdrCreatureActionPatternSequence::~SLdrCreatureActionPatternSequence() {}

ETypedefInterfaceType SLdrCreatureActionPatternSequence::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xffe7889a); }

void SLdrCreatureActionPatternSequence::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionPatternSequence::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionPatternSequence > copy = rstl::make_ncrc_ptr< SLdrCreatureActionPatternSequence >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionPatternSequence::Load(SLdrCreatureActionPatternSequence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x05a97d47:
      SLdrCommonActionData::Load(to.mCommonActionData, in, context);
      break;
    case 0xdabfcfc9:
      NScriptLoader::LoadTypedefs(to.mActions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionPatternSequence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x05a97d47:
      size += SLdrCommonActionData::CalculateAllocatedMemorySize(in);
      break;
    case 0xdabfcfc9:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionPatternSequence::DeepCopyTo(const SLdrCreatureActionPatternSequence& from, SLdrCreatureActionPatternSequence& to) {
  SLdrCommonActionData::DeepCopyTo(from.mCommonActionData, to.mCommonActionData);
  NScriptLoader::DeepCopy(from.mActions, to.mActions);
}

SLdrCreatureActionPatternSequence SLdrCreatureActionPatternSequence::MakeCopy(const SLdrCreatureActionPatternSequence& from) {
  SLdrCreatureActionPatternSequence copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionPatternSequence);
