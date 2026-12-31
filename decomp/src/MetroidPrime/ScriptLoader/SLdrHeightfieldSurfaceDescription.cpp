// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHeightfieldSurfaceDescription.hpp"

SLdrHeightfieldSurfaceDescription::SLdrHeightfieldSurfaceDescription()
: x8_(CObjectId::Invalid())
, mSampleDistance(0.0f)
, mElevationMinimum(0.0f)
, mElevationMaximum(0.0f) {}

SLdrHeightfieldSurfaceDescription::~SLdrHeightfieldSurfaceDescription() {}

void SLdrHeightfieldSurfaceDescription::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHeightfieldSurfaceDescription::Load(SLdrHeightfieldSurfaceDescription& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x67221890:
      to.x8_ = CObjectId(in);
      break;
    case 0x6d9fda0e:
      to.mSampleDistance = in.ReadReal32();
      break;
    case 0x363c256a:
      to.mElevationMinimum = in.ReadReal32();
      break;
    case 0x93df0a10:
      to.mElevationMaximum = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHeightfieldSurfaceDescription::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHeightfieldSurfaceDescription::DeepCopyTo(const SLdrHeightfieldSurfaceDescription& from, SLdrHeightfieldSurfaceDescription& to) {
  to.x8_ = from.x8_;
  to.mSampleDistance = from.mSampleDistance;
  to.mElevationMinimum = from.mElevationMinimum;
  to.mElevationMaximum = from.mElevationMaximum;
}

SLdrHeightfieldSurfaceDescription SLdrHeightfieldSurfaceDescription::MakeCopy(const SLdrHeightfieldSurfaceDescription& from) {
  SLdrHeightfieldSurfaceDescription copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHeightfieldSurfaceDescription);
