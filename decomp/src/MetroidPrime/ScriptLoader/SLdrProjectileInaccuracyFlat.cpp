// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileInaccuracyFlat.hpp"

SLdrProjectileInaccuracyFlat::SLdrProjectileInaccuracyFlat()
: mFirstShotMissDistance(1.0f)
, mFirstShotMinRange(4.0f)
, mStillTargetMultiplier(0.5f)
, mFirstShotMisses(false) {}

SLdrProjectileInaccuracyFlat::~SLdrProjectileInaccuracyFlat() {}

ETypedefInterfaceType SLdrProjectileInaccuracyFlat::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd3099e89); }

void SLdrProjectileInaccuracyFlat::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileInaccuracyFlat::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileInaccuracyFlat > copy = rstl::make_ncrc_ptr< SLdrProjectileInaccuracyFlat >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileInaccuracyFlat::Load(SLdrProjectileInaccuracyFlat& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdeec5ac3:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x27e5b519:
      to.mFirstShotMissDistance = in.ReadReal32();
      break;
    case 0xda1fff62:
      to.mFirstShotMinRange = in.ReadReal32();
      break;
    case 0x15f7bc66:
      to.mStillTargetMultiplier = in.ReadReal32();
      break;
    case 0xd3cb67f5:
      to.mFirstShotMisses = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileInaccuracyFlat::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdeec5ac3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileInaccuracyFlat::DeepCopyTo(const SLdrProjectileInaccuracyFlat& from, SLdrProjectileInaccuracyFlat& to) {
  to.mSpline = from.mSpline;
  to.mFirstShotMissDistance = from.mFirstShotMissDistance;
  to.mFirstShotMinRange = from.mFirstShotMinRange;
  to.mStillTargetMultiplier = from.mStillTargetMultiplier;
  to.mFirstShotMisses = from.mFirstShotMisses;
}

SLdrProjectileInaccuracyFlat SLdrProjectileInaccuracyFlat::MakeCopy(const SLdrProjectileInaccuracyFlat& from) {
  SLdrProjectileInaccuracyFlat copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileInaccuracyFlat);
