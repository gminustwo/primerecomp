// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSteamMP1.hpp"

SLdrSteamMP1::SLdrSteamMP1()
: x40_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x50_(CObjectId::Invalid())
, xd0_(CObjectId::Invalid())
, xe0_(0.25f)
, xe4_(0.5f)
, xe8_(0.8f)
, xec_(2.0f)
, xf0_(1.0f)
, xf4_(0.35f)
, xf8_(1.0f)
, xfc_(2.0f)
, x100_(0.0f)
, x104_(true)
, x105_(false) {}

SLdrSteamMP1::~SLdrSteamMP1() {}

void SLdrSteamMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSteamMP1::Load(SLdrSteamMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x25f263b0:
      SLdrTrigger_MP1Typedef::Load(to.mTrigger, in, context);
      break;
    case 0xfaa2682b:
      to.x40_ = CColor4f(in);
      break;
    case 0x4054322b:
      to.x50_ = CObjectId(in);
      break;
    case 0x8030d7a6:
      to.x60_.AssignFromStream(in, context.GetArena());
      break;
    case 0x911d77bd:
      to.x98_.AssignFromStream(in, context.GetArena());
      break;
    case 0x00470bc2:
      to.xd0_ = CObjectId(in);
      break;
    case 0x14e3228a:
      to.xe0_ = in.ReadReal32();
      break;
    case 0x6b6d170d:
      to.xe4_ = in.ReadReal32();
      break;
    case 0xd560318d:
      to.xe8_ = in.ReadReal32();
      break;
    case 0x5e432bd2:
      to.xec_ = in.ReadReal32();
      break;
    case 0x67d639e2:
      to.xf0_ = in.ReadReal32();
      break;
    case 0x67660db3:
      to.xf4_ = in.ReadReal32();
      break;
    case 0x6b941df8:
      to.xf8_ = in.ReadReal32();
      break;
    case 0x9cf72a8d:
      to.xfc_ = in.ReadReal32();
      break;
    case 0x41580db3:
      to.x100_ = in.ReadReal32();
      break;
    case 0x1c983b7f:
      to.x104_ = in.ReadBool();
      break;
    case 0x4dc70fc8:
      to.x105_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSteamMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x25f263b0:
      size += SLdrTrigger_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8030d7a6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x911d77bd:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSteamMP1::DeepCopyTo(const SLdrSteamMP1& from, SLdrSteamMP1& to) {
  SLdrTrigger_MP1Typedef::DeepCopyTo(from.mTrigger, to.mTrigger);
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x60_ = from.x60_;
  to.x98_ = from.x98_;
  to.xd0_ = from.xd0_;
  to.xe0_ = from.xe0_;
  to.xe4_ = from.xe4_;
  to.xe8_ = from.xe8_;
  to.xec_ = from.xec_;
  to.xf0_ = from.xf0_;
  to.xf4_ = from.xf4_;
  to.xf8_ = from.xf8_;
  to.xfc_ = from.xfc_;
  to.x100_ = from.x100_;
  to.x104_ = from.x104_;
  to.x105_ = from.x105_;
}

SLdrSteamMP1 SLdrSteamMP1::MakeCopy(const SLdrSteamMP1& from) {
  SLdrSteamMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSteamMP1);
