// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraHint.hpp"

SLdrCameraHint::SLdrCameraHint()
: x3d0_(CObjectId::Invalid())
, mPlayerIndex(ELdrPlayerIndex(0))
, x3ec_(4e+01f)
, x3f0_(2.5f)
, x3f4_(1e+04f)
, mLinkedAudioListenerType(ELdrLinkedAudioListenerType(0))
, x3fc_(false)
, x3fd_(true)
, x3fe_(false)
, x3ff_(false)
, x400_(true) {}

SLdrCameraHint::~SLdrCameraHint() {}

void SLdrCameraHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraHint::Load(SLdrCameraHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7ecc452a:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0x002ec111:
      SLdrCameraFlags::Load(to.mCameraFlags, in, context);
      break;
    case 0x16d11d72:
      SLdrCinematicCameraSettings::Load(to.mCinematicCameraSettings, in, context);
      break;
    case 0x50405e85:
      NScriptLoader::LoadTypedefs(to.x88_, in, context);
      break;
    case 0x868412a2:
      SLdrCameraInterpolation::Load(to.xb0_, in, context);
      break;
    case 0x0691b5a8:
      SLdrCameraInterpolation::Load(to.x240_, in, context);
      break;
    case 0xe1842df7:
      to.x3d0_ = CObjectId(in);
      break;
    case 0x6a1bcf61:
      SLdrCameraControlReference::Load(to.mCameraControlReference, in, context);
      break;
    case 0x47dea20f:
      to.mPlayerIndex = LdrToEnum_PlayerIndex(in);
      break;
    case 0x6e8bd962:
      to.x3ec_ = in.ReadReal32();
      break;
    case 0x90198be3:
      to.x3f0_ = in.ReadReal32();
      break;
    case 0x714a49d6:
      to.x3f4_ = in.ReadReal32();
      break;
    case 0x8c31724d:
      to.mLinkedAudioListenerType = LdrToEnum_LinkedAudioListenerType(in);
      break;
    case 0xacea3a85:
      to.x3fc_ = in.ReadBool();
      break;
    case 0x7199a963:
      to.x3fd_ = in.ReadBool();
      break;
    case 0x0415103f:
      to.x3fe_ = in.ReadBool();
      break;
    case 0xcb91ed48:
      to.x3ff_ = in.ReadBool();
      break;
    case 0x40c72aba:
      to.x400_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7ecc452a:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    case 0x002ec111:
      size += SLdrCameraFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x16d11d72:
      size += SLdrCinematicCameraSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x50405e85:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICameraBehaviorData > >(size, in);
      break;
    case 0x868412a2:
      size += SLdrCameraInterpolation::CalculateAllocatedMemorySize(in);
      break;
    case 0x0691b5a8:
      size += SLdrCameraInterpolation::CalculateAllocatedMemorySize(in);
      break;
    case 0x6a1bcf61:
      size += SLdrCameraControlReference::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraHint::DeepCopyTo(const SLdrCameraHint& from, SLdrCameraHint& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  SLdrCameraFlags::DeepCopyTo(from.mCameraFlags, to.mCameraFlags);
  SLdrCinematicCameraSettings::DeepCopyTo(from.mCinematicCameraSettings, to.mCinematicCameraSettings);
  NScriptLoader::DeepCopy(from.x88_, to.x88_);
  SLdrCameraInterpolation::DeepCopyTo(from.xb0_, to.xb0_);
  SLdrCameraInterpolation::DeepCopyTo(from.x240_, to.x240_);
  to.x3d0_ = from.x3d0_;
  SLdrCameraControlReference::DeepCopyTo(from.mCameraControlReference, to.mCameraControlReference);
  to.mPlayerIndex = from.mPlayerIndex;
  to.x3ec_ = from.x3ec_;
  to.x3f0_ = from.x3f0_;
  to.x3f4_ = from.x3f4_;
  to.mLinkedAudioListenerType = from.mLinkedAudioListenerType;
  to.x3fc_ = from.x3fc_;
  to.x3fd_ = from.x3fd_;
  to.x3fe_ = from.x3fe_;
  to.x3ff_ = from.x3ff_;
  to.x400_ = from.x400_;
}

SLdrCameraHint SLdrCameraHint::MakeCopy(const SLdrCameraHint& from) {
  SLdrCameraHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraHint);
