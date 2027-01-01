// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerRoomTeleporter.hpp"

SLdrPlayerRoomTeleporter::SLdrPlayerRoomTeleporter()
: x8_(CObjectId::Invalid())
, x18_()
, x28_(0)
, x2c_(0)
, x30_(true) {}

SLdrPlayerRoomTeleporter::~SLdrPlayerRoomTeleporter() {}

void SLdrPlayerRoomTeleporter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerRoomTeleporter::Load(SLdrPlayerRoomTeleporter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe267b2c0:
      to.x8_ = CObjectId(in);
      break;
    case 0x0db89f72:
      to.x18_ = CGuid(in);
      break;
    case 0xc190f9a3:
      to.x28_ = in.ReadUint32();
      break;
    case 0xc48f170f:
      to.x2c_ = in.ReadUint32();
      break;
    case 0xef53f23d:
      to.x30_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerRoomTeleporter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerRoomTeleporter::DeepCopyTo(const SLdrPlayerRoomTeleporter& from, SLdrPlayerRoomTeleporter& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
}

SLdrPlayerRoomTeleporter SLdrPlayerRoomTeleporter::MakeCopy(const SLdrPlayerRoomTeleporter& from) {
  SLdrPlayerRoomTeleporter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerRoomTeleporter);
