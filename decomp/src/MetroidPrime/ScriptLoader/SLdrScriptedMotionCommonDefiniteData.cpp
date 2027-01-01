// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCommonDefiniteData.hpp"

SLdrScriptedMotionCommonDefiniteData::SLdrScriptedMotionCommonDefiniteData()
: mTag(CDataEnumValue::Invalid())
, mOverrideInitialTime(false)
, mOverrideDirectionality(false) {}

SLdrScriptedMotionCommonDefiniteData::~SLdrScriptedMotionCommonDefiniteData() {}

void SLdrScriptedMotionCommonDefiniteData::Load(SLdrScriptedMotionCommonDefiniteData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdf3a6e9f:
      to.mTag = CDataEnumValue(in);
      break;
    case 0xec4ce1b5:
      to.mInitialTime = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x2cb16ece:
      SLdrScriptedMotionDirectionalityData::Load(to.mScriptedMotionDirectionalityData, in, context);
      break;
    case 0xf592baf7:
      to.mOverrideInitialTime = in.ReadBool();
      break;
    case 0x4feaff1c:
      to.mOverrideDirectionality = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionCommonDefiniteData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xec4ce1b5:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x2cb16ece:
      size += SLdrScriptedMotionDirectionalityData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionCommonDefiniteData::DeepCopyTo(const SLdrScriptedMotionCommonDefiniteData& from, SLdrScriptedMotionCommonDefiniteData& to) {
  to.mTag = from.mTag;
  NScriptLoader::DeepCopy(from.mInitialTime, to.mInitialTime);
  SLdrScriptedMotionDirectionalityData::DeepCopyTo(from.mScriptedMotionDirectionalityData, to.mScriptedMotionDirectionalityData);
  to.mOverrideInitialTime = from.mOverrideInitialTime;
  to.mOverrideDirectionality = from.mOverrideDirectionality;
}

SLdrScriptedMotionCommonDefiniteData SLdrScriptedMotionCommonDefiniteData::MakeCopy(const SLdrScriptedMotionCommonDefiniteData& from) {
  SLdrScriptedMotionCommonDefiniteData copy;
  DeepCopyTo(from, copy);
  return copy;
}
