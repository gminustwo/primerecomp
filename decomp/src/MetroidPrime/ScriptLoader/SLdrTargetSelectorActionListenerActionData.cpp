// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorActionListenerActionData.hpp"

SLdrTargetSelectorActionListenerActionData::SLdrTargetSelectorActionListenerActionData()
: mMaxDistance(15.0f)
, mTargetSource(false)
, mTargetItsTarget(false) {}

SLdrTargetSelectorActionListenerActionData::~SLdrTargetSelectorActionListenerActionData() {}

void SLdrTargetSelectorActionListenerActionData::Load(SLdrTargetSelectorActionListenerActionData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc578add6:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0x17eef095:
      to.mTargetSource = in.ReadBool();
      break;
    case 0xbae1c863:
      to.mTargetItsTarget = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorActionListenerActionData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetSelectorActionListenerActionData::DeepCopyTo(const SLdrTargetSelectorActionListenerActionData& from, SLdrTargetSelectorActionListenerActionData& to) {
  to.mMaxDistance = from.mMaxDistance;
  to.mTargetSource = from.mTargetSource;
  to.mTargetItsTarget = from.mTargetItsTarget;
}

SLdrTargetSelectorActionListenerActionData SLdrTargetSelectorActionListenerActionData::MakeCopy(const SLdrTargetSelectorActionListenerActionData& from) {
  SLdrTargetSelectorActionListenerActionData copy;
  DeepCopyTo(from, copy);
  return copy;
}
