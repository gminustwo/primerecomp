// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFireFleaMP1.hpp"

SLdrFireFleaMP1::SLdrFireFleaMP1()
: x300_(1.5f)
, x304_(true)
, x305_(true) {}

SLdrFireFleaMP1::~SLdrFireFleaMP1() {}

void SLdrFireFleaMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFireFleaMP1::Load(SLdrFireFleaMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9cc3c640:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x8e7cf0f8:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xe8ef4d6c:
      to.x300_ = in.ReadReal32();
      break;
    case 0x79fd69ab:
      to.x304_ = in.ReadBool();
      break;
    case 0xdf74c6f2:
      to.x305_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFireFleaMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9cc3c640:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8e7cf0f8:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFireFleaMP1::DeepCopyTo(const SLdrFireFleaMP1& from, SLdrFireFleaMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.x300_ = from.x300_;
  to.x304_ = from.x304_;
  to.x305_ = from.x305_;
}

SLdrFireFleaMP1 SLdrFireFleaMP1::MakeCopy(const SLdrFireFleaMP1& from) {
  SLdrFireFleaMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFireFleaMP1);
