// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpindleCameraMP1.hpp"

SLdrSpindleCameraMP1::SLdrSpindleCameraMP1()
: mHintToCamDistMin(1.0f)
, mHintToCamDistMax(1e+02f)
, mHintToCamVOffMin(1.0f)
, mHintToCamVOffMax(1e+02f) {}

SLdrSpindleCameraMP1::~SLdrSpindleCameraMP1() {}

void SLdrSpindleCameraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSpindleCameraMP1::Load(SLdrSpindleCameraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xae9b718d:
      SLdrFlags9_MP1Typedef::Load(to.mFlags, in, context);
      break;
    case 0x3187d52e:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg1, in, context);
      break;
    case 0xc3fe3e18:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg2, in, context);
      break;
    case 0x4dcd302b:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg3, in, context);
      break;
    case 0xfd91f95b:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg4, in, context);
      break;
    case 0x55d4e416:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg5, in, context);
      break;
    case 0x27dc0be9:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg6, in, context);
      break;
    case 0x91db2a36:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg7, in, context);
      break;
    case 0x00d04adc:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg8, in, context);
      break;
    case 0x048610c4:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg9, in, context);
      break;
    case 0x9890e893:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg10, in, context);
      break;
    case 0x8affc587:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg11, in, context);
      break;
    case 0x3c8b6ef7:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg12, in, context);
      break;
    case 0xca42fa89:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg13, in, context);
      break;
    case 0x89a3cdc0:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg14, in, context);
      break;
    case 0x1ab584b1:
      SLdrAngularSpeed2_MP1Typedef::Load(to.mSeg15, in, context);
      break;
    case 0xf0baf210:
      to.mHintToCamDistMin = in.ReadReal32();
      break;
    case 0x6ae5578a:
      to.mHintToCamDistMax = in.ReadReal32();
      break;
    case 0x5d8004ca:
      to.mHintToCamVOffMin = in.ReadReal32();
      break;
    case 0xd81338eb:
      to.mHintToCamVOffMax = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpindleCameraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xae9b718d:
      size += SLdrFlags9_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3187d52e:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc3fe3e18:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4dcd302b:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfd91f95b:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x55d4e416:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x27dc0be9:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x91db2a36:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x00d04adc:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x048610c4:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9890e893:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8affc587:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3c8b6ef7:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xca42fa89:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x89a3cdc0:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1ab584b1:
      size += SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSpindleCameraMP1::DeepCopyTo(const SLdrSpindleCameraMP1& from, SLdrSpindleCameraMP1& to) {
  SLdrFlags9_MP1Typedef::DeepCopyTo(from.mFlags, to.mFlags);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg1, to.mSeg1);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg2, to.mSeg2);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg3, to.mSeg3);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg4, to.mSeg4);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg5, to.mSeg5);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg6, to.mSeg6);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg7, to.mSeg7);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg8, to.mSeg8);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg9, to.mSeg9);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg10, to.mSeg10);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg11, to.mSeg11);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg12, to.mSeg12);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg13, to.mSeg13);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg14, to.mSeg14);
  SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(from.mSeg15, to.mSeg15);
  to.mHintToCamDistMin = from.mHintToCamDistMin;
  to.mHintToCamDistMax = from.mHintToCamDistMax;
  to.mHintToCamVOffMin = from.mHintToCamVOffMin;
  to.mHintToCamVOffMax = from.mHintToCamVOffMax;
}

SLdrSpindleCameraMP1 SLdrSpindleCameraMP1::MakeCopy(const SLdrSpindleCameraMP1& from) {
  SLdrSpindleCameraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSpindleCameraMP1);
