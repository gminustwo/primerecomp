// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControllerAnalogMovement.hpp"

SLdrControllerAnalogMovement::SLdrControllerAnalogMovement()
: xe8_(CDataEnumValue::Invalid())
, xec_(CDataEnumValue::Invalid())
, xf0_(CDataEnumValue::Invalid())
, xf4_(CDataEnumValue::Invalid())
, x120_(false) {}

SLdrControllerAnalogMovement::~SLdrControllerAnalogMovement() {}

void SLdrControllerAnalogMovement::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControllerAnalogMovement::Load(SLdrControllerAnalogMovement& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb2cba78f:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe1f757c1:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0xea9be7a6:
      to.x78_.AssignFromStream(in, context.GetArena());
      break;
    case 0xfa785a4f:
      to.xb0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xbe08e3eb:
      to.xe8_ = CDataEnumValue(in);
      break;
    case 0x8e619bbf:
      to.xec_ = CDataEnumValue(in);
      break;
    case 0xaaa867ae:
      to.xf0_ = CDataEnumValue(in);
      break;
    case 0xf2acd634:
      to.xf4_ = CDataEnumValue(in);
      break;
    case 0x9e3de5b4:
      NScriptLoader::LoadStructures(to.xf8_, in, context);
      break;
    case 0x22156bcb:
      to.x120_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControllerAnalogMovement::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb2cba78f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe1f757c1:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xea9be7a6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xfa785a4f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x9e3de5b4:
      NScriptLoader::AddListSize< SLdrAnalogMovementCurves >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControllerAnalogMovement::DeepCopyTo(const SLdrControllerAnalogMovement& from, SLdrControllerAnalogMovement& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  to.xb0_ = from.xb0_;
  to.xe8_ = from.xe8_;
  to.xec_ = from.xec_;
  to.xf0_ = from.xf0_;
  to.xf4_ = from.xf4_;
  NScriptLoader::DeepCopy(from.xf8_, to.xf8_);
  to.x120_ = from.x120_;
}

SLdrControllerAnalogMovement SLdrControllerAnalogMovement::MakeCopy(const SLdrControllerAnalogMovement& from) {
  SLdrControllerAnalogMovement copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControllerAnalogMovement);
