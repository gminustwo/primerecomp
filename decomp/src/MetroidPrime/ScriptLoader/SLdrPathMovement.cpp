// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathMovement.hpp"

SLdrPathMovement::SLdrPathMovement()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid())
, x160_(CVector3f(0.0f, 1.0f, 0.0f))
, x16c_(CVector3f(0.0f, 0.0f, -1.0f))
, x1a4_(1.0f)
, x1a8_(1.0f)
, x1ac_(0.1f)
, x1b0_(1.0f)
, x1b4_(0)
, x1b8_(9e+01f)
, x1bc_(45.0f)
, x1c0_(6e+01f)
, x1c4_(0.1f)
, x1c8_(0.9f)
, x1cc_(0.99f)
, x1d0_(0)
, x1d4_(false)
, x1d5_(true)
, x1d6_(false)
, x1d7_(false)
, x1d8_(false)
, x1d9_(false) {}

SLdrPathMovement::~SLdrPathMovement() {}

void SLdrPathMovement::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPathMovement::Load(SLdrPathMovement& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4c5d6b12:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x2c95652f:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0xd2b41bb8:
      to.x10_.AssignFromStream(in, context.GetArena());
      break;
    case 0x87ba6a79:
      to.x48_.AssignFromStream(in, context.GetArena());
      break;
    case 0x6ba9b151:
      to.x80_.AssignFromStream(in, context.GetArena());
      break;
    case 0x3651185c:
      to.xb8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x15d19b1d:
      to.xf0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x41c0d8a7:
      to.x128_.AssignFromStream(in, context.GetArena());
      break;
    case 0x3ba9cacf:
      to.x160_ = CVector3f(in);
      break;
    case 0x1133ce1a:
      to.x16c_ = CVector3f(in);
      break;
    case 0x0863edfa:
      SLdrCollisionFilters::Load(to.x178_, in, context);
      break;
    case 0x023ccda3:
      SLdrCollisionFilters::Load(to.x18e_, in, context);
      break;
    case 0x1f5e3982:
      to.x1a4_ = in.ReadReal32();
      break;
    case 0x3602972f:
      to.x1a8_ = in.ReadReal32();
      break;
    case 0xc2e3c0e5:
      to.x1ac_ = in.ReadReal32();
      break;
    case 0x3b510288:
      to.x1b0_ = in.ReadReal32();
      break;
    case 0x6d5e4cc1:
      to.x1b4_ = in.ReadUint32();
      break;
    case 0x54520194:
      to.x1b8_ = in.ReadReal32();
      break;
    case 0xe68397f6:
      to.x1bc_ = in.ReadReal32();
      break;
    case 0xfe2eb1aa:
      to.x1c0_ = in.ReadReal32();
      break;
    case 0xc32ae9c6:
      to.x1c4_ = in.ReadReal32();
      break;
    case 0xd1cd5f53:
      to.x1c8_ = in.ReadReal32();
      break;
    case 0xf244248a:
      to.x1cc_ = in.ReadReal32();
      break;
    case 0xc24c0d53:
      to.x1d0_ = in.ReadUint32();
      break;
    case 0x3d0bc2f8:
      to.x1d4_ = in.ReadBool();
      break;
    case 0x86c2cb63:
      to.x1d5_ = in.ReadBool();
      break;
    case 0xd55cb7bf:
      to.x1d6_ = in.ReadBool();
      break;
    case 0x97f45ace:
      to.x1d7_ = in.ReadBool();
      break;
    case 0x7752723d:
      to.x1d8_ = in.ReadBool();
      break;
    case 0xd366f8cf:
      to.x1d9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathMovement::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd2b41bb8:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x87ba6a79:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x6ba9b151:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x3651185c:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x15d19b1d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x41c0d8a7:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x0863edfa:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0x023ccda3:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathMovement::DeepCopyTo(const SLdrPathMovement& from, SLdrPathMovement& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x48_ = from.x48_;
  to.x80_ = from.x80_;
  to.xb8_ = from.xb8_;
  to.xf0_ = from.xf0_;
  to.x128_ = from.x128_;
  to.x160_ = from.x160_;
  to.x16c_ = from.x16c_;
  SLdrCollisionFilters::DeepCopyTo(from.x178_, to.x178_);
  SLdrCollisionFilters::DeepCopyTo(from.x18e_, to.x18e_);
  to.x1a4_ = from.x1a4_;
  to.x1a8_ = from.x1a8_;
  to.x1ac_ = from.x1ac_;
  to.x1b0_ = from.x1b0_;
  to.x1b4_ = from.x1b4_;
  to.x1b8_ = from.x1b8_;
  to.x1bc_ = from.x1bc_;
  to.x1c0_ = from.x1c0_;
  to.x1c4_ = from.x1c4_;
  to.x1c8_ = from.x1c8_;
  to.x1cc_ = from.x1cc_;
  to.x1d0_ = from.x1d0_;
  to.x1d4_ = from.x1d4_;
  to.x1d5_ = from.x1d5_;
  to.x1d6_ = from.x1d6_;
  to.x1d7_ = from.x1d7_;
  to.x1d8_ = from.x1d8_;
  to.x1d9_ = from.x1d9_;
}

SLdrPathMovement SLdrPathMovement::MakeCopy(const SLdrPathMovement& from) {
  SLdrPathMovement copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPathMovement);
