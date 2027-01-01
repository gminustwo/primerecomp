// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_Grapple_Beam_Resource_MP1Typedef.hpp"

SLdrTwk_Grapple_Beam_Resource_MP1Typedef::SLdrTwk_Grapple_Beam_Resource_MP1Typedef()
: mGrappleSegment(rstl::string_l("grappleSegments"))
, mGrappleClaw(rstl::string_l("grappleClaw"))
, mGrappleHit(rstl::string_l("grappleHit"))
, mGrappleMuzzle(rstl::string_l("grappleMuzzle"))
, mGrappleSwoosh(rstl::string_l("grappleSwoosh")) {}

SLdrTwk_Grapple_Beam_Resource_MP1Typedef::~SLdrTwk_Grapple_Beam_Resource_MP1Typedef() {}

void SLdrTwk_Grapple_Beam_Resource_MP1Typedef::Load(SLdrTwk_Grapple_Beam_Resource_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83d8eb07:
      to.mGrappleSegment = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf0575ba9:
      to.mGrappleClaw = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xa1be0010:
      to.mGrappleHit = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb442a283:
      to.mGrappleMuzzle = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x5a0632c4:
      to.mGrappleSwoosh = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_Grapple_Beam_Resource_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_Grapple_Beam_Resource_MP1Typedef::DeepCopyTo(const SLdrTwk_Grapple_Beam_Resource_MP1Typedef& from, SLdrTwk_Grapple_Beam_Resource_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mGrappleSegment, to.mGrappleSegment);
  NScriptLoader::DeepCopy(from.mGrappleClaw, to.mGrappleClaw);
  NScriptLoader::DeepCopy(from.mGrappleHit, to.mGrappleHit);
  NScriptLoader::DeepCopy(from.mGrappleMuzzle, to.mGrappleMuzzle);
  NScriptLoader::DeepCopy(from.mGrappleSwoosh, to.mGrappleSwoosh);
}

SLdrTwk_Grapple_Beam_Resource_MP1Typedef SLdrTwk_Grapple_Beam_Resource_MP1Typedef::MakeCopy(const SLdrTwk_Grapple_Beam_Resource_MP1Typedef& from) {
  SLdrTwk_Grapple_Beam_Resource_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
