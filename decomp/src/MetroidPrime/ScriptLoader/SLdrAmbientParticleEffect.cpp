// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAmbientParticleEffect.hpp"

SLdrAmbientParticleEffect::SLdrAmbientParticleEffect()
: xd8_(1e-05f)
, xdc_(4.0f)
, xe0_(0.0015f)
, xe4_(false) {}

SLdrAmbientParticleEffect::~SLdrAmbientParticleEffect() {}

void SLdrAmbientParticleEffect::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAmbientParticleEffect::Load(SLdrAmbientParticleEffect& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa411bbc7:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x01ed34eb:
      to.x30_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xab7ac437:
      NScriptLoader::LoadValues(to.x40_, in, context);
      break;
    case 0x39f8227b:
      to.x68_.AssignFromStream(in, context.GetArena());
      break;
    case 0x6dd2591e:
      to.xa0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x7fbe0d2c:
      to.xd8_ = in.ReadReal32();
      break;
    case 0x89d67bfb:
      to.xdc_ = in.ReadReal32();
      break;
    case 0x2454053e:
      to.xe0_ = in.ReadReal32();
      break;
    case 0x0a1c9f3e:
      to.xe4_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAmbientParticleEffect::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa411bbc7:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    case 0x01ed34eb:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xab7ac437:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0x39f8227b:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x6dd2591e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAmbientParticleEffect::DeepCopyTo(const SLdrAmbientParticleEffect& from, SLdrAmbientParticleEffect& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.x40_ = from.x40_;
  to.x68_ = from.x68_;
  to.xa0_ = from.xa0_;
  to.xd8_ = from.xd8_;
  to.xdc_ = from.xdc_;
  to.xe0_ = from.xe0_;
  to.xe4_ = from.xe4_;
}

SLdrAmbientParticleEffect SLdrAmbientParticleEffect::MakeCopy(const SLdrAmbientParticleEffect& from) {
  SLdrAmbientParticleEffect copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAmbientParticleEffect);
