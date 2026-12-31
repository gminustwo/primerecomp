// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathMovementMagnetizationPoint.hpp"

SLdrPathMovementMagnetizationPoint::SLdrPathMovementMagnetizationPoint()
: x78_(1.0f)
, x7c_(1.0f)
, x80_(true)
, x81_(false)
, x82_(false)
, x83_(false)
, x84_(false) {}

SLdrPathMovementMagnetizationPoint::~SLdrPathMovementMagnetizationPoint() {}

void SLdrPathMovementMagnetizationPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPathMovementMagnetizationPoint::Load(SLdrPathMovementMagnetizationPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x395e115a:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe8fce0a3:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0xb76788c2:
      to.x78_ = in.ReadReal32();
      break;
    case 0xac499cbe:
      to.x7c_ = in.ReadReal32();
      break;
    case 0xbb03dd82:
      to.x80_ = in.ReadBool();
      break;
    case 0x5313ecf0:
      to.x81_ = in.ReadBool();
      break;
    case 0x14901519:
      to.x82_ = in.ReadBool();
      break;
    case 0x59eb726e:
      to.x83_ = in.ReadBool();
      break;
    case 0x18ae3093:
      to.x84_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathMovementMagnetizationPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x395e115a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe8fce0a3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathMovementMagnetizationPoint::DeepCopyTo(const SLdrPathMovementMagnetizationPoint& from, SLdrPathMovementMagnetizationPoint& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.x81_ = from.x81_;
  to.x82_ = from.x82_;
  to.x83_ = from.x83_;
  to.x84_ = from.x84_;
}

SLdrPathMovementMagnetizationPoint SLdrPathMovementMagnetizationPoint::MakeCopy(const SLdrPathMovementMagnetizationPoint& from) {
  SLdrPathMovementMagnetizationPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPathMovementMagnetizationPoint);
