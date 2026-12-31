// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_Grapple_Beam_Typedef_MP1Typedef.hpp"

SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::SLdrTwk_Grapple_Beam_Typedef_MP1Typedef()
: mGrappleBeamSpeed(3e+01f)
, mGrappleBeamXWaveAmplitude(0.25f)
, mGrappleBeamZWaveAmplitude(0.125f)
, mGrappleBeamAnglePhaseDelta(0.875f) {}

SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::~SLdrTwk_Grapple_Beam_Typedef_MP1Typedef() {}

void SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::Load(SLdrTwk_Grapple_Beam_Typedef_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1812eacd:
      to.mGrappleBeamSpeed = in.ReadReal32();
      break;
    case 0xef637435:
      to.mGrappleBeamXWaveAmplitude = in.ReadReal32();
      break;
    case 0x23de39d8:
      to.mGrappleBeamZWaveAmplitude = in.ReadReal32();
      break;
    case 0x060575c2:
      to.mGrappleBeamAnglePhaseDelta = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::DeepCopyTo(const SLdrTwk_Grapple_Beam_Typedef_MP1Typedef& from, SLdrTwk_Grapple_Beam_Typedef_MP1Typedef& to) {
  to.mGrappleBeamSpeed = from.mGrappleBeamSpeed;
  to.mGrappleBeamXWaveAmplitude = from.mGrappleBeamXWaveAmplitude;
  to.mGrappleBeamZWaveAmplitude = from.mGrappleBeamZWaveAmplitude;
  to.mGrappleBeamAnglePhaseDelta = from.mGrappleBeamAnglePhaseDelta;
}

SLdrTwk_Grapple_Beam_Typedef_MP1Typedef SLdrTwk_Grapple_Beam_Typedef_MP1Typedef::MakeCopy(const SLdrTwk_Grapple_Beam_Typedef_MP1Typedef& from) {
  SLdrTwk_Grapple_Beam_Typedef_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
