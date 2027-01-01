// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionReachedTimeEventCriteriaWithTag.hpp"

SLdrScriptedMotionReachedTimeEventCriteriaWithTag::SLdrScriptedMotionReachedTimeEventCriteriaWithTag()
: x8_(CDataEnumValue::Invalid()) {}

SLdrScriptedMotionReachedTimeEventCriteriaWithTag::~SLdrScriptedMotionReachedTimeEventCriteriaWithTag() {}

ETypedefInterfaceType SLdrScriptedMotionReachedTimeEventCriteriaWithTag::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb3d97bdf); }

void SLdrScriptedMotionReachedTimeEventCriteriaWithTag::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionReachedTimeEventCriteriaWithTag::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionReachedTimeEventCriteriaWithTag > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionReachedTimeEventCriteriaWithTag >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionReachedTimeEventCriteriaWithTag::Load(SLdrScriptedMotionReachedTimeEventCriteriaWithTag& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf48cb7d3:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0xab2ae8d9:
      to.x10_ = NScriptLoader::LoadTypedef< SLdrScriptedMotionReachedTimeEventCriteria >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionReachedTimeEventCriteriaWithTag::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xab2ae8d9:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionReachedTimeEventCriteriaWithTag::DeepCopyTo(const SLdrScriptedMotionReachedTimeEventCriteriaWithTag& from, SLdrScriptedMotionReachedTimeEventCriteriaWithTag& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
}

SLdrScriptedMotionReachedTimeEventCriteriaWithTag SLdrScriptedMotionReachedTimeEventCriteriaWithTag::MakeCopy(const SLdrScriptedMotionReachedTimeEventCriteriaWithTag& from) {
  SLdrScriptedMotionReachedTimeEventCriteriaWithTag copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionReachedTimeEventCriteriaWithTag);
