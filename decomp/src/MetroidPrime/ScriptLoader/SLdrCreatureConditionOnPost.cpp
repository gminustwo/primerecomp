// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionOnPost.hpp"

SLdrCreatureConditionOnPost::SLdrCreatureConditionOnPost()
: mCreatureCondition_Participant(ELdrCreatureCondition_Participant(1))
, mMaxDistance(1.0f) {}

SLdrCreatureConditionOnPost::~SLdrCreatureConditionOnPost() {}

ETypedefInterfaceType SLdrCreatureConditionOnPost::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x30978088); }

void SLdrCreatureConditionOnPost::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionOnPost::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionOnPost > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionOnPost >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionOnPost::Load(SLdrCreatureConditionOnPost& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8eaf35eb:
      NScriptLoader::LoadValues(to.mPostTypes, in, context);
      break;
    case 0x63ea4809:
      to.mCreatureCondition_Participant = LdrToEnum_CreatureCondition_Participant(in);
      break;
    case 0x85aabd48:
      to.mMaxDistance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionOnPost::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8eaf35eb:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionOnPost::DeepCopyTo(const SLdrCreatureConditionOnPost& from, SLdrCreatureConditionOnPost& to) {
  to.mPostTypes = from.mPostTypes;
  to.mCreatureCondition_Participant = from.mCreatureCondition_Participant;
  to.mMaxDistance = from.mMaxDistance;
}

SLdrCreatureConditionOnPost SLdrCreatureConditionOnPost::MakeCopy(const SLdrCreatureConditionOnPost& from) {
  SLdrCreatureConditionOnPost copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionOnPost);
