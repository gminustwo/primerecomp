// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControllerAction.hpp"

SLdrControllerAction::SLdrControllerAction()
: x8_(CDataEnumValue::Invalid())
, xc_(0)
, x10_(0)
, x14_(0)
, x18_(true)
, x19_(false)
, x1a_(true)
, x1b_(false)
, x1c_(false)
, x1d_(false)
, x1e_(false)
, x1f_(false) {}

SLdrControllerAction::~SLdrControllerAction() {}

void SLdrControllerAction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControllerAction::Load(SLdrControllerAction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4de6428d:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x6e078710:
      to.xc_ = in.ReadUint32();
      break;
    case 0x160c63cd:
      to.x10_ = in.ReadUint32();
      break;
    case 0x69a40d7b:
      to.x14_ = in.ReadUint32();
      break;
    case 0x89b3cfc1:
      to.x18_ = in.ReadBool();
      break;
    case 0x112908fa:
      to.x19_ = in.ReadBool();
      break;
    case 0x3e2d392c:
      to.x1a_ = in.ReadBool();
      break;
    case 0xd9ebd3c9:
      to.x1b_ = in.ReadBool();
      break;
    case 0xe98d8918:
      to.x1c_ = in.ReadBool();
      break;
    case 0x568d6440:
      to.x1d_ = in.ReadBool();
      break;
    case 0xe408b247:
      to.x1e_ = in.ReadBool();
      break;
    case 0x0f24f220:
      to.x1f_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControllerAction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControllerAction::DeepCopyTo(const SLdrControllerAction& from, SLdrControllerAction& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x19_ = from.x19_;
  to.x1a_ = from.x1a_;
  to.x1b_ = from.x1b_;
  to.x1c_ = from.x1c_;
  to.x1d_ = from.x1d_;
  to.x1e_ = from.x1e_;
  to.x1f_ = from.x1f_;
}

SLdrControllerAction SLdrControllerAction::MakeCopy(const SLdrControllerAction& from) {
  SLdrControllerAction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControllerAction);
