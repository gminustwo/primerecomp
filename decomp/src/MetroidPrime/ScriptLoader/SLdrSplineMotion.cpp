// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSplineMotion.hpp"

SLdrSplineMotion::SLdrSplineMotion()
: x38_(CVector3f(0.0f, 0.0f, 0.0f))
, x44_(1e+01f)
, mSplineAdvancementDirection(ELdrSplineAdvancementDirection(1))
, x4c_(0.0f)
, x50_(0)
, x54_(0)
, x58_(1.0f)
, mOrientSplineReferenceEntity(ELdrOrientSplineReferenceEntity(0))
, mCalculateDurationOption(ELdrCalculateDurationOption(1))
, x64_(false)
, x65_(false)
, x66_(false)
, x67_(true)
, x68_(false)
, x69_(false)
, x6a_(false)
, x6b_(false)
, x6c_(false)
, x6d_(false)
, x6e_(false)
, x6f_(false)
, x70_(false)
, x71_(false)
, x72_(false)
, x73_(true)
, x74_(false)
, x75_(true)
, x76_(true)
, x77_(true)
, x78_(false) {}

SLdrSplineMotion::~SLdrSplineMotion() {}

void SLdrSplineMotion::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSplineMotion::Load(SLdrSplineMotion& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x024c807f:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xadb0bfa9:
      to.x18_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x5ffef3fc:
      to.x28_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xe141a761:
      to.x38_ = CVector3f(in);
      break;
    case 0x5e36053e:
      to.x44_ = in.ReadReal32();
      break;
    case 0x2de88d86:
      to.mSplineAdvancementDirection = LdrToEnum_SplineAdvancementDirection(in);
      break;
    case 0xdedc25fb:
      to.x4c_ = in.ReadReal32();
      break;
    case 0x0fce73a2:
      to.x50_ = in.ReadUint32();
      break;
    case 0x6f7194e0:
      to.x54_ = in.ReadUint32();
      break;
    case 0x60d99841:
      to.x58_ = in.ReadReal32();
      break;
    case 0x05fb71ce:
      to.mOrientSplineReferenceEntity = LdrToEnum_OrientSplineReferenceEntity(in);
      break;
    case 0xebdf57d2:
      to.mCalculateDurationOption = LdrToEnum_CalculateDurationOption(in);
      break;
    case 0xc8b147c8:
      to.x64_ = in.ReadBool();
      break;
    case 0xb7882363:
      to.x65_ = in.ReadBool();
      break;
    case 0x41f1d7b8:
      to.x66_ = in.ReadBool();
      break;
    case 0x8b909449:
      to.x67_ = in.ReadBool();
      break;
    case 0x6107788c:
      to.x68_ = in.ReadBool();
      break;
    case 0xa7df6480:
      to.x69_ = in.ReadBool();
      break;
    case 0xe99d9d07:
      to.x6a_ = in.ReadBool();
      break;
    case 0xc23141a6:
      to.x6b_ = in.ReadBool();
      break;
    case 0xcb3aa402:
      to.x6c_ = in.ReadBool();
      break;
    case 0x24e071bc:
      to.x6d_ = in.ReadBool();
      break;
    case 0x5500056c:
      to.x6e_ = in.ReadBool();
      break;
    case 0x84ee70b1:
      to.x6f_ = in.ReadBool();
      break;
    case 0x95f96136:
      to.x70_ = in.ReadBool();
      break;
    case 0xb2c7e74a:
      to.x71_ = in.ReadBool();
      break;
    case 0xc1b0f6dd:
      to.x72_ = in.ReadBool();
      break;
    case 0xdd8f61ea:
      to.x73_ = in.ReadBool();
      break;
    case 0xae12be75:
      to.x74_ = in.ReadBool();
      break;
    case 0x9878d30b:
      to.x75_ = in.ReadBool();
      break;
    case 0xb90b0615:
      to.x76_ = in.ReadBool();
      break;
    case 0x89ad5aa0:
      to.x77_ = in.ReadBool();
      break;
    case 0x8f53ae07:
      to.x78_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSplineMotion::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x024c807f:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xadb0bfa9:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x5ffef3fc:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSplineMotion::DeepCopyTo(const SLdrSplineMotion& from, SLdrSplineMotion& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  NScriptLoader::DeepCopy(from.x28_, to.x28_);
  to.x38_ = from.x38_;
  to.x44_ = from.x44_;
  to.mSplineAdvancementDirection = from.mSplineAdvancementDirection;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.mOrientSplineReferenceEntity = from.mOrientSplineReferenceEntity;
  to.mCalculateDurationOption = from.mCalculateDurationOption;
  to.x64_ = from.x64_;
  to.x65_ = from.x65_;
  to.x66_ = from.x66_;
  to.x67_ = from.x67_;
  to.x68_ = from.x68_;
  to.x69_ = from.x69_;
  to.x6a_ = from.x6a_;
  to.x6b_ = from.x6b_;
  to.x6c_ = from.x6c_;
  to.x6d_ = from.x6d_;
  to.x6e_ = from.x6e_;
  to.x6f_ = from.x6f_;
  to.x70_ = from.x70_;
  to.x71_ = from.x71_;
  to.x72_ = from.x72_;
  to.x73_ = from.x73_;
  to.x74_ = from.x74_;
  to.x75_ = from.x75_;
  to.x76_ = from.x76_;
  to.x77_ = from.x77_;
  to.x78_ = from.x78_;
}

SLdrSplineMotion SLdrSplineMotion::MakeCopy(const SLdrSplineMotion& from) {
  SLdrSplineMotion copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSplineMotion);
