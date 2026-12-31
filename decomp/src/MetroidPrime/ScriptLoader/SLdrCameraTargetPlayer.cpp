// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraTargetPlayer.hpp"

SLdrCameraTargetPlayer::SLdrCameraTargetPlayer()
: mLookAtOffset(CVector3f(0.0f, 2.2f, 0.0f))
, mBoundsPadding(CVector3f(0.0f, 0.0f, 0.0f))
, x94_(0.1f)
, x98_(0.6f)
, x9c_(1.0f)
, mSigma(1.75f)
, xa4_(2e+01f)
, mUseBoundsShape(false) {}

SLdrCameraTargetPlayer::~SLdrCameraTargetPlayer() {}

void SLdrCameraTargetPlayer::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraTargetPlayer::Load(SLdrCameraTargetPlayer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x338a4f8c:
      to.mLookAtOffset = CVector3f(in);
      break;
    case 0x02c2ab2b:
      SLdrConvergence::Load(to.x18_, in, context);
      break;
    case 0x1d5fd841:
      SLdrConvergence::Load(to.x48_, in, context);
      break;
    case 0x43c2243d:
      to.mBoundsShape = NScriptLoader::LoadTypedef< SLdrCappedCylinderShapeData >(in, context);
      break;
    case 0x7832cf44:
      to.mBoundsPadding = CVector3f(in);
      break;
    case 0x7fa75299:
      to.x94_ = in.ReadReal32();
      break;
    case 0x1514def2:
      to.x98_ = in.ReadReal32();
      break;
    case 0x3a1c2f0c:
      to.x9c_ = in.ReadReal32();
      break;
    case 0x2f59a005:
      to.mSigma = in.ReadReal32();
      break;
    case 0x95640ed0:
      to.xa4_ = in.ReadReal32();
      break;
    case 0x77897493:
      to.mUseBoundsShape = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraTargetPlayer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x02c2ab2b:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x1d5fd841:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x43c2243d:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraTargetPlayer::DeepCopyTo(const SLdrCameraTargetPlayer& from, SLdrCameraTargetPlayer& to) {
  to.mLookAtOffset = from.mLookAtOffset;
  SLdrConvergence::DeepCopyTo(from.x18_, to.x18_);
  SLdrConvergence::DeepCopyTo(from.x48_, to.x48_);
  NScriptLoader::DeepCopy(from.mBoundsShape, to.mBoundsShape);
  to.mBoundsPadding = from.mBoundsPadding;
  to.x94_ = from.x94_;
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
  to.mSigma = from.mSigma;
  to.xa4_ = from.xa4_;
  to.mUseBoundsShape = from.mUseBoundsShape;
}

SLdrCameraTargetPlayer SLdrCameraTargetPlayer::MakeCopy(const SLdrCameraTargetPlayer& from) {
  SLdrCameraTargetPlayer copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraTargetPlayer);
