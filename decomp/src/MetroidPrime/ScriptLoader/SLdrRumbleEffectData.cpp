// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRumbleEffectData.hpp"

SLdrRumbleEffectData::SLdrRumbleEffectData()
: x0_(CDataEnumValue::Invalid())
, x4_(CObjectId::Invalid())
, x328_(-1.0f)
, x32c_(-1.0f)
, x330_(false)
, x331_(false)
, x332_(true) {}

SLdrRumbleEffectData::~SLdrRumbleEffectData() {}

void SLdrRumbleEffectData::Load(SLdrRumbleEffectData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2967e2fa:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xca3e806b:
      to.x4_ = CObjectId(in);
      break;
    case 0xac785b94:
      to.x18_.AssignFromStream(in, context.GetArena());
      break;
    case 0x284a1fde:
      to.x50_.AssignFromStream(in, context.GetArena());
      break;
    case 0x289c36ad:
      to.x88_.AssignFromStream(in, context.GetArena());
      break;
    case 0x37485cfe:
      to.xc0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xc183a79e:
      to.xf8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xceae9cb4:
      to.x130_.AssignFromStream(in, context.GetArena());
      break;
    case 0xb974258e:
      to.x168_.AssignFromStream(in, context.GetArena());
      break;
    case 0x45b77e91:
      to.x1a0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xf607c469:
      to.x1d8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xdafa51bc:
      to.x210_.AssignFromStream(in, context.GetArena());
      break;
    case 0xfc417b94:
      to.x248_.AssignFromStream(in, context.GetArena());
      break;
    case 0x656e8a57:
      to.x280_.AssignFromStream(in, context.GetArena());
      break;
    case 0x6a816dbf:
      to.x2b8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x9cb10d03:
      to.x2f0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xef2e61a1:
      to.x328_ = in.ReadReal32();
      break;
    case 0xf9718f5f:
      to.x32c_ = in.ReadReal32();
      break;
    case 0xfaac365c:
      to.x330_ = in.ReadBool();
      break;
    case 0x4feeb2c8:
      to.x331_ = in.ReadBool();
      break;
    case 0x51f0053e:
      to.x332_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRumbleEffectData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xac785b94:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x284a1fde:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x289c36ad:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x37485cfe:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xc183a79e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xceae9cb4:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xb974258e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x45b77e91:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xf607c469:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xdafa51bc:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xfc417b94:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x656e8a57:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x6a816dbf:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x9cb10d03:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRumbleEffectData::DeepCopyTo(const SLdrRumbleEffectData& from, SLdrRumbleEffectData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x18_ = from.x18_;
  to.x50_ = from.x50_;
  to.x88_ = from.x88_;
  to.xc0_ = from.xc0_;
  to.xf8_ = from.xf8_;
  to.x130_ = from.x130_;
  to.x168_ = from.x168_;
  to.x1a0_ = from.x1a0_;
  to.x1d8_ = from.x1d8_;
  to.x210_ = from.x210_;
  to.x248_ = from.x248_;
  to.x280_ = from.x280_;
  to.x2b8_ = from.x2b8_;
  to.x2f0_ = from.x2f0_;
  to.x328_ = from.x328_;
  to.x32c_ = from.x32c_;
  to.x330_ = from.x330_;
  to.x331_ = from.x331_;
  to.x332_ = from.x332_;
}

SLdrRumbleEffectData SLdrRumbleEffectData::MakeCopy(const SLdrRumbleEffectData& from) {
  SLdrRumbleEffectData copy;
  DeepCopyTo(from, copy);
  return copy;
}
