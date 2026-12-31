// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTippy.hpp"

SLdrTippy::SLdrTippy()
: x78_(CObjectId::Invalid())
, x88_(CObjectId::Invalid())
, x98_(CObjectId::Invalid())
, x1c0_(1)
, x1c4_(0)
, x1c8_(0)
, x1cc_(0)
, x1d0_(0)
, x1d4_(0)
, x1d8_(5.0f)
, x1dc_(5.0f)
, x1e0_(5.0f)
, x1e4_(0)
, x1e8_(0)
, x1ec_(0.5f) {}

SLdrTippy::~SLdrTippy() {}

void SLdrTippy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTippy::Load(SLdrTippy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbdcf987:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x8951f6c0:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0x6c431204:
      to.x78_ = CObjectId(in);
      break;
    case 0xdda27363:
      to.x88_ = CObjectId(in);
      break;
    case 0x1e36a06d:
      to.x98_ = CObjectId(in);
      break;
    case 0xa0db62e0:
      to.xa8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x7f7d75c3:
      to.xe0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x352eef1e:
      to.x118_.AssignFromStream(in, context.GetArena());
      break;
    case 0x41980435:
      to.x150_.AssignFromStream(in, context.GetArena());
      break;
    case 0x1ffef09e:
      to.x188_.AssignFromStream(in, context.GetArena());
      break;
    case 0x69277e45:
      to.x1c0_ = in.ReadInt32();
      break;
    case 0x523afadf:
      to.x1c4_ = in.ReadUint32();
      break;
    case 0x39c657fa:
      to.x1c8_ = in.ReadUint32();
      break;
    case 0x3857484e:
      to.x1cc_ = in.ReadUint32();
      break;
    case 0xc10c6303:
      to.x1d0_ = in.ReadUint32();
      break;
    case 0x56fd0874:
      to.x1d4_ = in.ReadUint32();
      break;
    case 0xf47d0542:
      to.x1d8_ = in.ReadReal32();
      break;
    case 0x4a594e9c:
      to.x1dc_ = in.ReadReal32();
      break;
    case 0x79fa408d:
      to.x1e0_ = in.ReadReal32();
      break;
    case 0xc32e64c7:
      to.x1e4_ = in.ReadUint32();
      break;
    case 0x397ecf2b:
      to.x1e8_ = in.ReadUint32();
      break;
    case 0x131c967a:
      to.x1ec_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTippy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbdcf987:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x8951f6c0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xa0db62e0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x7f7d75c3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x352eef1e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x41980435:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x1ffef09e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTippy::DeepCopyTo(const SLdrTippy& from, SLdrTippy& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  to.x88_ = from.x88_;
  to.x98_ = from.x98_;
  to.xa8_ = from.xa8_;
  to.xe0_ = from.xe0_;
  to.x118_ = from.x118_;
  to.x150_ = from.x150_;
  to.x188_ = from.x188_;
  to.x1c0_ = from.x1c0_;
  to.x1c4_ = from.x1c4_;
  to.x1c8_ = from.x1c8_;
  to.x1cc_ = from.x1cc_;
  to.x1d0_ = from.x1d0_;
  to.x1d4_ = from.x1d4_;
  to.x1d8_ = from.x1d8_;
  to.x1dc_ = from.x1dc_;
  to.x1e0_ = from.x1e0_;
  to.x1e4_ = from.x1e4_;
  to.x1e8_ = from.x1e8_;
  to.x1ec_ = from.x1ec_;
}

SLdrTippy SLdrTippy::MakeCopy(const SLdrTippy& from) {
  SLdrTippy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTippy);
