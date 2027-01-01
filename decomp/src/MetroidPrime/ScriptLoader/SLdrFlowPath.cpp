// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlowPath.hpp"

SLdrFlowPath::SLdrFlowPath()
: x188_(9.0f)
, x18c_(4.0f)
, x190_(5e+01f)
, x194_(1e+01f)
, x198_(3e+01f)
, x19c_(3e+01f)
, x1a0_(5.0f)
, x1a4_(5.0f)
, x1a8_(0.5f)
, x1ac_(1e+01f)
, x1b0_(false)
, x1b1_(true) {}

SLdrFlowPath::~SLdrFlowPath() {}

void SLdrFlowPath::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlowPath::Load(SLdrFlowPath& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x471ef380:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe5624446:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0x34e2e6fb:
      to.x78_.AssignFromStream(in, context.GetArena());
      break;
    case 0xee2f76e5:
      SLdrPlayerSteeringStateData::Load(to.mPlayerSteeringStateData, in, context);
      break;
    case 0xd24498c1:
      SLdrFlowPathEntryData::Load(to.mFlowPathEntryData, in, context);
      break;
    case 0x6ff5acf5:
      SLdrFlowPathTransitionData::Load(to.x100_, in, context);
      break;
    case 0x02780014:
      SLdrFlowPathTransitionData::Load(to.x110_, in, context);
      break;
    case 0xb480483c:
      SLdrFlowPathSideExitData::Load(to.mFlowPathSideExitData, in, context);
      break;
    case 0x823f0965:
      SLdrFlowPathDebugData::Load(to.mFlowPathDebugData, in, context);
      break;
    case 0x5e2b64f0:
      to.x188_ = in.ReadReal32();
      break;
    case 0x401ea5a8:
      to.x18c_ = in.ReadReal32();
      break;
    case 0x9d67aa9c:
      to.x190_ = in.ReadReal32();
      break;
    case 0xaf45da2a:
      to.x194_ = in.ReadReal32();
      break;
    case 0x4a1d647e:
      to.x198_ = in.ReadReal32();
      break;
    case 0x3f8a6315:
      to.x19c_ = in.ReadReal32();
      break;
    case 0x3ae537d8:
      to.x1a0_ = in.ReadReal32();
      break;
    case 0x48994dcd:
      to.x1a4_ = in.ReadReal32();
      break;
    case 0x5d08c216:
      to.x1a8_ = in.ReadReal32();
      break;
    case 0xc76fb868:
      to.x1ac_ = in.ReadReal32();
      break;
    case 0x22ca09ea:
      to.x1b0_ = in.ReadBool();
      break;
    case 0x8ea116b7:
      to.x1b1_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlowPath::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x471ef380:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe5624446:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x34e2e6fb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xee2f76e5:
      size += SLdrPlayerSteeringStateData::CalculateAllocatedMemorySize(in);
      break;
    case 0xd24498c1:
      size += SLdrFlowPathEntryData::CalculateAllocatedMemorySize(in);
      break;
    case 0x6ff5acf5:
      size += SLdrFlowPathTransitionData::CalculateAllocatedMemorySize(in);
      break;
    case 0x02780014:
      size += SLdrFlowPathTransitionData::CalculateAllocatedMemorySize(in);
      break;
    case 0xb480483c:
      size += SLdrFlowPathSideExitData::CalculateAllocatedMemorySize(in);
      break;
    case 0x823f0965:
      size += SLdrFlowPathDebugData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlowPath::DeepCopyTo(const SLdrFlowPath& from, SLdrFlowPath& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  SLdrPlayerSteeringStateData::DeepCopyTo(from.mPlayerSteeringStateData, to.mPlayerSteeringStateData);
  SLdrFlowPathEntryData::DeepCopyTo(from.mFlowPathEntryData, to.mFlowPathEntryData);
  SLdrFlowPathTransitionData::DeepCopyTo(from.x100_, to.x100_);
  SLdrFlowPathTransitionData::DeepCopyTo(from.x110_, to.x110_);
  SLdrFlowPathSideExitData::DeepCopyTo(from.mFlowPathSideExitData, to.mFlowPathSideExitData);
  SLdrFlowPathDebugData::DeepCopyTo(from.mFlowPathDebugData, to.mFlowPathDebugData);
  to.x188_ = from.x188_;
  to.x18c_ = from.x18c_;
  to.x190_ = from.x190_;
  to.x194_ = from.x194_;
  to.x198_ = from.x198_;
  to.x19c_ = from.x19c_;
  to.x1a0_ = from.x1a0_;
  to.x1a4_ = from.x1a4_;
  to.x1a8_ = from.x1a8_;
  to.x1ac_ = from.x1ac_;
  to.x1b0_ = from.x1b0_;
  to.x1b1_ = from.x1b1_;
}

SLdrFlowPath SLdrFlowPath::MakeCopy(const SLdrFlowPath& from) {
  SLdrFlowPath copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlowPath);
