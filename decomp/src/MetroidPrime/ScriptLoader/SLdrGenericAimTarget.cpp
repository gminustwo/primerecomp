// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGenericAimTarget.hpp"

SLdrGenericAimTarget::SLdrGenericAimTarget()
: x8_(CVector3f(0.0f, 0.0f, 0.0f)) {}

SLdrGenericAimTarget::~SLdrGenericAimTarget() {}

void SLdrGenericAimTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGenericAimTarget::Load(SLdrGenericAimTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0a848c86:
      to.x8_ = CVector3f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGenericAimTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGenericAimTarget::DeepCopyTo(const SLdrGenericAimTarget& from, SLdrGenericAimTarget& to) {
  to.x8_ = from.x8_;
}

SLdrGenericAimTarget SLdrGenericAimTarget::MakeCopy(const SLdrGenericAimTarget& from) {
  SLdrGenericAimTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGenericAimTarget);
