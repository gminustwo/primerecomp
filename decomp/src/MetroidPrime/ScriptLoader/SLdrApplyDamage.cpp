// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrApplyDamage.hpp"

SLdrApplyDamage::SLdrApplyDamage()
: x1c8_(false)
, x1c9_(false)
, x1ca_(false)
, x1cb_(false)
, x1cc_(false) {}

SLdrApplyDamage::~SLdrApplyDamage() {}

void SLdrApplyDamage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrApplyDamage::Load(SLdrApplyDamage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xddcfa33b:
      SLdrDamageInfo::Load(to.x8_, in, context);
      break;
    case 0xe0bda879:
      SLdrDamageInfo::Load(to.xe8_, in, context);
      break;
    case 0x7e918327:
      to.x1c8_ = in.ReadBool();
      break;
    case 0x94c17883:
      to.x1c9_ = in.ReadBool();
      break;
    case 0x630dedf3:
      to.x1ca_ = in.ReadBool();
      break;
    case 0x5875b773:
      to.x1cb_ = in.ReadBool();
      break;
    case 0xc14a78ee:
      to.x1cc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrApplyDamage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xddcfa33b:
      size += SLdrDamageInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0xe0bda879:
      size += SLdrDamageInfo::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrApplyDamage::DeepCopyTo(const SLdrApplyDamage& from, SLdrApplyDamage& to) {
  SLdrDamageInfo::DeepCopyTo(from.x8_, to.x8_);
  SLdrDamageInfo::DeepCopyTo(from.xe8_, to.xe8_);
  to.x1c8_ = from.x1c8_;
  to.x1c9_ = from.x1c9_;
  to.x1ca_ = from.x1ca_;
  to.x1cb_ = from.x1cb_;
  to.x1cc_ = from.x1cc_;
}

SLdrApplyDamage SLdrApplyDamage::MakeCopy(const SLdrApplyDamage& from) {
  SLdrApplyDamage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrApplyDamage);
