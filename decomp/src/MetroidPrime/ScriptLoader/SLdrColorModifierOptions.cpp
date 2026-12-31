// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColorModifierOptions.hpp"

SLdrColorModifierOptions::SLdrColorModifierOptions()
: x0_(0.0f)
, x4_(0.0f)
, x8_(false)
, x9_(false)
, xa_(false)
, xb_(false)
, xc_(false)
, xd_(false)
, xe_(false)
, xf_(false)
, x10_(true) {}

SLdrColorModifierOptions::~SLdrColorModifierOptions() {}

void SLdrColorModifierOptions::Load(SLdrColorModifierOptions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x28376d3f:
      to.x0_ = in.ReadReal32();
      break;
    case 0xb1437b20:
      to.x4_ = in.ReadReal32();
      break;
    case 0xe4c9cd3e:
      to.x8_ = in.ReadBool();
      break;
    case 0x47a9b8f4:
      to.x9_ = in.ReadBool();
      break;
    case 0xcb60e6ae:
      to.xa_ = in.ReadBool();
      break;
    case 0xe000181c:
      to.xb_ = in.ReadBool();
      break;
    case 0xf9159caf:
      to.xc_ = in.ReadBool();
      break;
    case 0xff17f0bb:
      to.xd_ = in.ReadBool();
      break;
    case 0xcb494abc:
      to.xe_ = in.ReadBool();
      break;
    case 0x68b9c38e:
      to.xf_ = in.ReadBool();
      break;
    case 0x83737173:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColorModifierOptions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrColorModifierOptions::DeepCopyTo(const SLdrColorModifierOptions& from, SLdrColorModifierOptions& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
  to.xb_ = from.xb_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
  to.xe_ = from.xe_;
  to.xf_ = from.xf_;
  to.x10_ = from.x10_;
}

SLdrColorModifierOptions SLdrColorModifierOptions::MakeCopy(const SLdrColorModifierOptions& from) {
  SLdrColorModifierOptions copy;
  DeepCopyTo(from, copy);
  return copy;
}
