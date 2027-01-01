// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrModCon.hpp"

SLdrModCon::SLdrModCon()
: x8_(CObjectId::Invalid())
, x18_()
, mRenderTargetScene(ELdrRenderTargetScene(0))
, x84_(false) {}

SLdrModCon::~SLdrModCon() {}

void SLdrModCon::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrModCon::Load(SLdrModCon& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa8e2ba93:
      to.x8_ = CObjectId(in);
      break;
    case 0xf068d36b:
      to.x18_.AssignFromStream(in, context.GetArena());
      break;
    case 0x356db82b:
      to.mRenderTargetScene = LdrToEnum_RenderTargetScene(in);
      break;
    case 0x61be7d93:
      to.x84_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrModCon::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf068d36b:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrModCon::DeepCopyTo(const SLdrModCon& from, SLdrModCon& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.mRenderTargetScene = from.mRenderTargetScene;
  to.x84_ = from.x84_;
}

SLdrModCon SLdrModCon::MakeCopy(const SLdrModCon& from) {
  SLdrModCon copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrModCon);
