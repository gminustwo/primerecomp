// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCredits.hpp"

SLdrCredits::SLdrCredits()
: x30_(1e+01f)
, x34_(1.0f)
, x38_(1.0f)
, x3c_(1.0f)
, x40_(1.0f) {}

SLdrCredits::~SLdrCredits() {}

void SLdrCredits::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCredits::Load(SLdrCredits& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x04285968:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0xf8fa0582:
      to.x30_ = in.ReadReal32();
      break;
    case 0x090b67cf:
      to.x34_ = in.ReadReal32();
      break;
    case 0x6a7299fb:
      to.x38_ = in.ReadReal32();
      break;
    case 0x959c4c31:
      to.x3c_ = in.ReadReal32();
      break;
    case 0xf114e692:
      to.x40_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCredits::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x04285968:
      NScriptLoader::AddListSize< SLdrCreditsEntry >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCredits::DeepCopyTo(const SLdrCredits& from, SLdrCredits& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
}

SLdrCredits SLdrCredits::MakeCopy(const SLdrCredits& from) {
  SLdrCredits copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCredits);
