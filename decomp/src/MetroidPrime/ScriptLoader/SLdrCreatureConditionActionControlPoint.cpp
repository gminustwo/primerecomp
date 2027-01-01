// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionActionControlPoint.hpp"

SLdrCreatureConditionActionControlPoint::SLdrCreatureConditionActionControlPoint()
: mActionTag(CStringCRC32(0xffffffff, "")) {}

SLdrCreatureConditionActionControlPoint::~SLdrCreatureConditionActionControlPoint() {}

ETypedefInterfaceType SLdrCreatureConditionActionControlPoint::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x306e21dc); }

void SLdrCreatureConditionActionControlPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionActionControlPoint::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionActionControlPoint > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionActionControlPoint >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionActionControlPoint::Load(SLdrCreatureConditionActionControlPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x739a6168:
      to.mActionTag.FromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionActionControlPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionActionControlPoint::DeepCopyTo(const SLdrCreatureConditionActionControlPoint& from, SLdrCreatureConditionActionControlPoint& to) {
  to.mActionTag = from.mActionTag;
}

SLdrCreatureConditionActionControlPoint SLdrCreatureConditionActionControlPoint::MakeCopy(const SLdrCreatureConditionActionControlPoint& from) {
  SLdrCreatureConditionActionControlPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionActionControlPoint);
