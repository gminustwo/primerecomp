// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlangerSettings.hpp"

SLdrFlangerSettings::SLdrFlangerSettings()
: x118_(0.1f)
, x11c_(0)
, x120_(0.1f)
, x124_(0)
, x128_(0) {}

SLdrFlangerSettings::~SLdrFlangerSettings() {}

void SLdrFlangerSettings::Load(SLdrFlangerSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xabc7b647:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x3948b975:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x65d0f587:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0xd942ecde:
      to.xa8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xd5f86179:
      to.xe0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xef01f9a6:
      to.x118_ = in.ReadReal32();
      break;
    case 0x0b5b802b:
      to.x11c_ = in.ReadUint32();
      break;
    case 0x181ca137:
      to.x120_ = in.ReadReal32();
      break;
    case 0xc1a29d72:
      to.x124_ = in.ReadUint32();
      break;
    case 0x0985addf:
      to.x128_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlangerSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xabc7b647:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x3948b975:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x65d0f587:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xd942ecde:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xd5f86179:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlangerSettings::DeepCopyTo(const SLdrFlangerSettings& from, SLdrFlangerSettings& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.x70_ = from.x70_;
  to.xa8_ = from.xa8_;
  to.xe0_ = from.xe0_;
  to.x118_ = from.x118_;
  to.x11c_ = from.x11c_;
  to.x120_ = from.x120_;
  to.x124_ = from.x124_;
  to.x128_ = from.x128_;
}

SLdrFlangerSettings SLdrFlangerSettings::MakeCopy(const SLdrFlangerSettings& from) {
  SLdrFlangerSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
