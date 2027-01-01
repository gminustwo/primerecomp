// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathFind.hpp"

SLdrPathFind::SLdrPathFind()
: x98_(false)
, x99_(false)
, x9a_(true) {}

SLdrPathFind::~SLdrPathFind() {}

void SLdrPathFind::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPathFind::Load(SLdrPathFind& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2d8a9edf:
      SLdrPathFindRegionParameters::Load(to.mPathFindRegionParameters, in, context);
      break;
    case 0x704c144b:
      SLdrPathFindNavigationParameters::Load(to.mPathFindNavigationParameters, in, context);
      break;
    case 0xc346de35:
      to.x98_ = in.ReadBool();
      break;
    case 0x2856dc5c:
      to.x99_ = in.ReadBool();
      break;
    case 0x0982ab5b:
      to.x9a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathFind::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2d8a9edf:
      size += SLdrPathFindRegionParameters::CalculateAllocatedMemorySize(in);
      break;
    case 0x704c144b:
      size += SLdrPathFindNavigationParameters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathFind::DeepCopyTo(const SLdrPathFind& from, SLdrPathFind& to) {
  SLdrPathFindRegionParameters::DeepCopyTo(from.mPathFindRegionParameters, to.mPathFindRegionParameters);
  SLdrPathFindNavigationParameters::DeepCopyTo(from.mPathFindNavigationParameters, to.mPathFindNavigationParameters);
  to.x98_ = from.x98_;
  to.x99_ = from.x99_;
  to.x9a_ = from.x9a_;
}

SLdrPathFind SLdrPathFind::MakeCopy(const SLdrPathFind& from) {
  SLdrPathFind copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPathFind);
