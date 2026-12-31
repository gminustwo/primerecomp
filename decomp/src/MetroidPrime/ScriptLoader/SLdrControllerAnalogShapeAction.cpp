// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControllerAnalogShapeAction.hpp"

SLdrControllerAnalogShapeAction::SLdrControllerAnalogShapeAction()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid())
, x10_(CDataEnumValue::Invalid())
, x14_(CDataEnumValue::Invalid())
, mPlayerIndex(ELdrPlayerIndex(0))
, x1c_(0)
, x20_(0.0f)
, x24_(0.0f)
, x28_(0.0f)
, x2c_(0.0f)
, x30_(false)
, x31_(false)
, x32_(false)
, x33_(false) {}

SLdrControllerAnalogShapeAction::~SLdrControllerAnalogShapeAction() {}

void SLdrControllerAnalogShapeAction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControllerAnalogShapeAction::Load(SLdrControllerAnalogShapeAction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1c6f9de5:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0xf26db68c:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0xb1d66d49:
      to.x10_ = CDataEnumValue(in);
      break;
    case 0xc2761990:
      to.x14_ = CDataEnumValue(in);
      break;
    case 0xf2f90f86:
      to.mPlayerIndex = LdrToEnum_PlayerIndex(in);
      break;
    case 0xca044474:
      to.x1c_ = in.ReadUint32();
      break;
    case 0x835a3b46:
      to.x20_ = in.ReadReal32();
      break;
    case 0x2436e6f4:
      to.x24_ = in.ReadReal32();
      break;
    case 0x2e51d496:
      to.x28_ = in.ReadReal32();
      break;
    case 0xc2e4c7f7:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x171bf817:
      to.x30_ = in.ReadBool();
      break;
    case 0xd13b7e57:
      to.x31_ = in.ReadBool();
      break;
    case 0xf71f9f0e:
      to.x32_ = in.ReadBool();
      break;
    case 0x52457b06:
      to.x33_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControllerAnalogShapeAction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControllerAnalogShapeAction::DeepCopyTo(const SLdrControllerAnalogShapeAction& from, SLdrControllerAnalogShapeAction& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.mPlayerIndex = from.mPlayerIndex;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x31_ = from.x31_;
  to.x32_ = from.x32_;
  to.x33_ = from.x33_;
}

SLdrControllerAnalogShapeAction SLdrControllerAnalogShapeAction::MakeCopy(const SLdrControllerAnalogShapeAction& from) {
  SLdrControllerAnalogShapeAction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControllerAnalogShapeAction);
