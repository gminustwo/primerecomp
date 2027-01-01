// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraTargetCreature.hpp"

SLdrCameraTargetCreature::SLdrCameraTargetCreature()
: mLookAtOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mBoundsPadding(CVector3f(0.0f, 0.0f, 0.0f))
, mActive(true)
, mUseBoundsShape(false) {}

SLdrCameraTargetCreature::~SLdrCameraTargetCreature() {}

void SLdrCameraTargetCreature::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraTargetCreature::Load(SLdrCameraTargetCreature& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa44bd03b:
      to.mLookAtOffset = CVector3f(in);
      break;
    case 0xd23302ce:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x8bb506b8:
      to.mBoundsShape = NScriptLoader::LoadTypedef< SLdrCappedCylinderShapeData >(in, context);
      break;
    case 0xe33f19ea:
      to.mBoundsPadding = CVector3f(in);
      break;
    case 0xa5e9f451:
      to.mActive = in.ReadBool();
      break;
    case 0xd22d4612:
      to.mUseBoundsShape = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraTargetCreature::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd23302ce:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x8bb506b8:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraTargetCreature::DeepCopyTo(const SLdrCameraTargetCreature& from, SLdrCameraTargetCreature& to) {
  to.mLookAtOffset = from.mLookAtOffset;
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  NScriptLoader::DeepCopy(from.mBoundsShape, to.mBoundsShape);
  to.mBoundsPadding = from.mBoundsPadding;
  to.mActive = from.mActive;
  to.mUseBoundsShape = from.mUseBoundsShape;
}

SLdrCameraTargetCreature SLdrCameraTargetCreature::MakeCopy(const SLdrCameraTargetCreature& from) {
  SLdrCameraTargetCreature copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraTargetCreature);
