// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPatternMatcher.hpp"

SLdrPatternMatcher::SLdrPatternMatcher()
: x30_(CObjectId::Invalid())
, x40_(CObjectId::Invalid())
, x50_(0.1f)
, x54_(0.2f)
, x58_(3)
, x5c_(1)
, x60_(2)
, x64_(false)
, x65_(false)
, x66_(false)
, x67_(false) {}

SLdrPatternMatcher::~SLdrPatternMatcher() {}

void SLdrPatternMatcher::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPatternMatcher::Load(SLdrPatternMatcher& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc4e1f186:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x6a69e96a:
      to.x30_ = CObjectId(in);
      break;
    case 0x827ce230:
      to.x40_ = CObjectId(in);
      break;
    case 0x7cd39c83:
      to.x50_ = in.ReadReal32();
      break;
    case 0x4f0ba3a2:
      to.x54_ = in.ReadReal32();
      break;
    case 0xca352b71:
      to.x58_ = in.ReadInt32();
      break;
    case 0x663e7366:
      to.x5c_ = in.ReadInt32();
      break;
    case 0x8db297aa:
      to.x60_ = in.ReadInt32();
      break;
    case 0x97d23f5b:
      to.x64_ = in.ReadBool();
      break;
    case 0xdced52ce:
      to.x65_ = in.ReadBool();
      break;
    case 0xc6f4aab9:
      to.x66_ = in.ReadBool();
      break;
    case 0xc4c71e54:
      to.x67_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPatternMatcher::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc4e1f186:
      NScriptLoader::AddListSize< SLdrPatternMatcherSequenceElement >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPatternMatcher::DeepCopyTo(const SLdrPatternMatcher& from, SLdrPatternMatcher& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x64_ = from.x64_;
  to.x65_ = from.x65_;
  to.x66_ = from.x66_;
  to.x67_ = from.x67_;
}

SLdrPatternMatcher SLdrPatternMatcher::MakeCopy(const SLdrPatternMatcher& from) {
  SLdrPatternMatcher copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPatternMatcher);
