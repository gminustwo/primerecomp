// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureChangePostureBehavior.hpp"

SLdrCreatureChangePostureBehavior::SLdrCreatureChangePostureBehavior()
: mPosture(ELdrPosture(0))
, xc_(25.0f)
, x10_(1.0f)
, x14_(true)
, x15_(true)
, x16_(true) {}

SLdrCreatureChangePostureBehavior::~SLdrCreatureChangePostureBehavior() {}

void SLdrCreatureChangePostureBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureChangePostureBehavior::Load(SLdrCreatureChangePostureBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6f4de876:
      to.mPosture = LdrToEnum_Posture(in);
      break;
    case 0x895c69b9:
      to.xc_ = in.ReadReal32();
      break;
    case 0x234a9901:
      to.x10_ = in.ReadReal32();
      break;
    case 0x8a56fbc6:
      to.x14_ = in.ReadBool();
      break;
    case 0x35402e73:
      to.x15_ = in.ReadBool();
      break;
    case 0xd677be98:
      to.x16_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureChangePostureBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureChangePostureBehavior::DeepCopyTo(const SLdrCreatureChangePostureBehavior& from, SLdrCreatureChangePostureBehavior& to) {
  to.mPosture = from.mPosture;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x15_ = from.x15_;
  to.x16_ = from.x16_;
}

SLdrCreatureChangePostureBehavior SLdrCreatureChangePostureBehavior::MakeCopy(const SLdrCreatureChangePostureBehavior& from) {
  SLdrCreatureChangePostureBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureChangePostureBehavior);
