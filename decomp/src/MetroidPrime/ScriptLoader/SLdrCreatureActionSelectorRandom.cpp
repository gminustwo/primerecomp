// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorRandom.hpp"

SLdrCreatureActionSelectorRandom::SLdrCreatureActionSelectorRandom()
: mCooldown(0.0f)
, mMaxTimesInARow(2)
, mByPriority(true)
, mLimitTimesInARow(false) {}

SLdrCreatureActionSelectorRandom::~SLdrCreatureActionSelectorRandom() {}

ETypedefInterfaceType SLdrCreatureActionSelectorRandom::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc027df1e); }

void SLdrCreatureActionSelectorRandom::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionSelectorRandom::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionSelectorRandom > copy = rstl::make_ncrc_ptr< SLdrCreatureActionSelectorRandom >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionSelectorRandom::Load(SLdrCreatureActionSelectorRandom& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa15d92b7:
      NScriptLoader::LoadStructures(to.mActions, in, context);
      break;
    case 0x0659bd46:
      to.mCooldown = in.ReadReal32();
      break;
    case 0x4c612aae:
      to.mMaxTimesInARow = in.ReadInt32();
      break;
    case 0xbced95c3:
      to.mByPriority = in.ReadBool();
      break;
    case 0xda0c7c55:
      to.mLimitTimesInARow = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionSelectorRandom::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa15d92b7:
      NScriptLoader::AddListSize< SLdrCreatureActionSelectorRandomAction >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionSelectorRandom::DeepCopyTo(const SLdrCreatureActionSelectorRandom& from, SLdrCreatureActionSelectorRandom& to) {
  NScriptLoader::DeepCopy(from.mActions, to.mActions);
  to.mCooldown = from.mCooldown;
  to.mMaxTimesInARow = from.mMaxTimesInARow;
  to.mByPriority = from.mByPriority;
  to.mLimitTimesInARow = from.mLimitTimesInARow;
}

SLdrCreatureActionSelectorRandom SLdrCreatureActionSelectorRandom::MakeCopy(const SLdrCreatureActionSelectorRandom& from) {
  SLdrCreatureActionSelectorRandom copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionSelectorRandom);
