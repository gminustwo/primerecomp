// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrConveyorModifier.hpp"

SLdrConveyorModifier::SLdrConveyorModifier()
: x8_(CVector3f(1.0f, 0.0f, 0.0f))
, xd8_(0)
, xdc_(0)
, xe0_(0)
, xe4_(0)
, xe8_(false)
, xe9_(false) {}

SLdrConveyorModifier::~SLdrConveyorModifier() {}

void SLdrConveyorModifier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrConveyorModifier::Load(SLdrConveyorModifier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbb31fdeb:
      to.x8_ = CVector3f(in);
      break;
    case 0x6d3f1759:
      to.x18_.AssignFromStream(in, context.GetArena());
      break;
    case 0xa4b0b2d2:
      to.x50_.AssignFromStream(in, context.GetArena());
      break;
    case 0x5f77e979:
      NScriptLoader::LoadTexts(to.x88_, in, context);
      break;
    case 0xb946ae62:
      NScriptLoader::LoadTexts(to.xb0_, in, context);
      break;
    case 0x85842de8:
      to.xd8_ = in.ReadUint32();
      break;
    case 0x4d99b459:
      to.xdc_ = in.ReadUint32();
      break;
    case 0xf4a7202c:
      to.xe0_ = in.ReadUint32();
      break;
    case 0xe8e06bb1:
      to.xe4_ = in.ReadUint32();
      break;
    case 0x99c4d2c0:
      to.xe8_ = in.ReadBool();
      break;
    case 0x6382b867:
      to.xe9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrConveyorModifier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6d3f1759:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xa4b0b2d2:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x5f77e979:
      NScriptLoader::AddListSize< rstl::string >(size, in);
      break;
    case 0xb946ae62:
      NScriptLoader::AddListSize< rstl::string >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrConveyorModifier::DeepCopyTo(const SLdrConveyorModifier& from, SLdrConveyorModifier& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x50_ = from.x50_;
  NScriptLoader::DeepCopy(from.x88_, to.x88_);
  NScriptLoader::DeepCopy(from.xb0_, to.xb0_);
  to.xd8_ = from.xd8_;
  to.xdc_ = from.xdc_;
  to.xe0_ = from.xe0_;
  to.xe4_ = from.xe4_;
  to.xe8_ = from.xe8_;
  to.xe9_ = from.xe9_;
}

SLdrConveyorModifier SLdrConveyorModifier::MakeCopy(const SLdrConveyorModifier& from) {
  SLdrConveyorModifier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrConveyorModifier);
