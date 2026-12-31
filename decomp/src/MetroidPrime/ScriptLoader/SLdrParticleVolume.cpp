// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrParticleVolume.hpp"

SLdrParticleVolume::SLdrParticleVolume()
: x8_(CObjectId::Invalid())
, x40_(CVector3f(0.0f, 0.0f, 0.0f))
, x64_(0)
, x68_(0)
, x6c_(4.0f)
, x70_(1.0f)
, x74_(0)
, x78_(true)
, x79_(true) {}

SLdrParticleVolume::~SLdrParticleVolume() {}

void SLdrParticleVolume::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrParticleVolume::Load(SLdrParticleVolume& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2764c4fc:
      to.x8_ = CObjectId(in);
      break;
    case 0x959840f3:
      NScriptLoader::LoadTypedefs(to.x18_, in, context);
      break;
    case 0x8569bef2:
      to.x40_ = CVector3f(in);
      break;
    case 0xc3510e2d:
      SLdrModelLightingData::Load(to.mModelLightingData, in, context);
      break;
    case 0xcc1fbe75:
      to.x64_ = in.ReadUint32();
      break;
    case 0xfbc38f2e:
      to.x68_ = in.ReadUint32();
      break;
    case 0x53ff86bb:
      to.x6c_ = in.ReadReal32();
      break;
    case 0xb910f012:
      to.x70_ = in.ReadReal32();
      break;
    case 0xe47ea4fe:
      to.x74_ = in.ReadUint32();
      break;
    case 0x1038607e:
      to.x78_ = in.ReadBool();
      break;
    case 0xb857da6a:
      to.x79_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrParticleVolume::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x959840f3:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    case 0xc3510e2d:
      size += SLdrModelLightingData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrParticleVolume::DeepCopyTo(const SLdrParticleVolume& from, SLdrParticleVolume& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x40_ = from.x40_;
  SLdrModelLightingData::DeepCopyTo(from.mModelLightingData, to.mModelLightingData);
  to.x64_ = from.x64_;
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
  to.x70_ = from.x70_;
  to.x74_ = from.x74_;
  to.x78_ = from.x78_;
  to.x79_ = from.x79_;
}

SLdrParticleVolume SLdrParticleVolume::MakeCopy(const SLdrParticleVolume& from) {
  SLdrParticleVolume copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrParticleVolume);
