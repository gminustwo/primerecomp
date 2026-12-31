// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionToken.hpp"

SLdrCreatureActionToken::SLdrCreatureActionToken()
: x0_(CDataEnumValue::Invalid())
, x4_(1.0f)
, x8_(0)
, xc_(false)
, xd_(false)
, xe_(false) {}

SLdrCreatureActionToken::~SLdrCreatureActionToken() {}

void SLdrCreatureActionToken::Load(SLdrCreatureActionToken& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd5c03a13:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0x53aee817:
      to.x4_ = in.ReadReal32();
      break;
    case 0x28f6ad10:
      to.x8_ = in.ReadUint32();
      break;
    case 0xc3b749ca:
      to.xc_ = in.ReadBool();
      break;
    case 0x8c586067:
      to.xd_ = in.ReadBool();
      break;
    case 0xb8037596:
      to.xe_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionToken::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureActionToken::DeepCopyTo(const SLdrCreatureActionToken& from, SLdrCreatureActionToken& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
  to.xe_ = from.xe_;
}

SLdrCreatureActionToken SLdrCreatureActionToken::MakeCopy(const SLdrCreatureActionToken& from) {
  SLdrCreatureActionToken copy;
  DeepCopyTo(from, copy);
  return copy;
}
