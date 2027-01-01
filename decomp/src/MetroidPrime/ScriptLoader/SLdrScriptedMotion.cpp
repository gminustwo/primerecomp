// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotion.hpp"

SLdrScriptedMotion::SLdrScriptedMotion()
: mScriptedMotionMovedObjects(ELdrScriptedMotionMovedObjects(0)) {}

SLdrScriptedMotion::~SLdrScriptedMotion() {}

void SLdrScriptedMotion::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScriptedMotion::Load(SLdrScriptedMotion& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9eeb9ea8:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xd504ef24:
      SLdrScriptedMotionDirectionalityData::Load(to.mScriptedMotionDirectionalityData, in, context);
      break;
    case 0xae8dce17:
      NScriptLoader::LoadStructures(to.x20_, in, context);
      break;
    case 0xddc7f601:
      to.mScriptedMotionMovedObjects = LdrToEnum_ScriptedMotionMovedObjects(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotion::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9eeb9ea8:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xd504ef24:
      size += SLdrScriptedMotionDirectionalityData::CalculateAllocatedMemorySize(in);
      break;
    case 0xae8dce17:
      NScriptLoader::AddListSize< SLdrScriptedMotionTrack >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotion::DeepCopyTo(const SLdrScriptedMotion& from, SLdrScriptedMotion& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrScriptedMotionDirectionalityData::DeepCopyTo(from.mScriptedMotionDirectionalityData, to.mScriptedMotionDirectionalityData);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  to.mScriptedMotionMovedObjects = from.mScriptedMotionMovedObjects;
}

SLdrScriptedMotion SLdrScriptedMotion::MakeCopy(const SLdrScriptedMotion& from) {
  SLdrScriptedMotion copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScriptedMotion);
