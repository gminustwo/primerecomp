// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathGenerator.hpp"

SLdrPathGenerator::SLdrPathGenerator()
: xf8_(CVector3f(0.0f, 1.0f, 0.0f))
, x104_(1)
, x108_(1.0f)
, x10c_(0)
, x110_(0)
, x114_(0.01f)
, x118_(1e+01f)
, x11c_(0)
, x120_(1.0f)
, mSplineAdvancementDirection(ELdrSplineAdvancementDirection(1))
, x128_(true)
, x129_(false)
, x12a_(false)
, x12b_(false)
, x12c_(false)
, x12d_(false)
, x12e_(false)
, x12f_(false)
, x130_(false)
, x131_(false) {}

SLdrPathGenerator::~SLdrPathGenerator() {}

void SLdrPathGenerator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPathGenerator::Load(SLdrPathGenerator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x28a06659:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x8953ef28:
      to.x18_.AssignFromStream(in, context.GetArena());
      break;
    case 0x84e30001:
      to.x50_.AssignFromStream(in, context.GetArena());
      break;
    case 0xce96fc15:
      to.x88_.AssignFromStream(in, context.GetArena());
      break;
    case 0x1ab67d2f:
      to.xc0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xd29fd873:
      to.xf8_ = CVector3f(in);
      break;
    case 0x0b7459d4:
      to.x104_ = in.ReadInt32();
      break;
    case 0xcf350f3f:
      to.x108_ = in.ReadReal32();
      break;
    case 0xd21cbea5:
      to.x10c_ = in.ReadUint32();
      break;
    case 0x29eda509:
      to.x110_ = in.ReadUint32();
      break;
    case 0xaa9f6e64:
      to.x114_ = in.ReadReal32();
      break;
    case 0xb686061c:
      to.x118_ = in.ReadReal32();
      break;
    case 0x21aaaa4b:
      to.x11c_ = in.ReadUint32();
      break;
    case 0x2659b3be:
      to.x120_ = in.ReadReal32();
      break;
    case 0x89920234:
      to.mSplineAdvancementDirection = LdrToEnum_SplineAdvancementDirection(in);
      break;
    case 0xad4113f5:
      to.x128_ = in.ReadBool();
      break;
    case 0xa24e9417:
      to.x129_ = in.ReadBool();
      break;
    case 0x88edc3c5:
      to.x12a_ = in.ReadBool();
      break;
    case 0xfbccaa29:
      to.x12b_ = in.ReadBool();
      break;
    case 0x376446e8:
      to.x12c_ = in.ReadBool();
      break;
    case 0x6cadaa7c:
      to.x12d_ = in.ReadBool();
      break;
    case 0x4c00086a:
      to.x12e_ = in.ReadBool();
      break;
    case 0x4815c2e7:
      to.x12f_ = in.ReadBool();
      break;
    case 0xbe87e9a4:
      to.x130_ = in.ReadBool();
      break;
    case 0x5a743ed3:
      to.x131_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathGenerator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x28a06659:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x8953ef28:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x84e30001:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xce96fc15:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x1ab67d2f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathGenerator::DeepCopyTo(const SLdrPathGenerator& from, SLdrPathGenerator& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x50_ = from.x50_;
  to.x88_ = from.x88_;
  to.xc0_ = from.xc0_;
  to.xf8_ = from.xf8_;
  to.x104_ = from.x104_;
  to.x108_ = from.x108_;
  to.x10c_ = from.x10c_;
  to.x110_ = from.x110_;
  to.x114_ = from.x114_;
  to.x118_ = from.x118_;
  to.x11c_ = from.x11c_;
  to.x120_ = from.x120_;
  to.mSplineAdvancementDirection = from.mSplineAdvancementDirection;
  to.x128_ = from.x128_;
  to.x129_ = from.x129_;
  to.x12a_ = from.x12a_;
  to.x12b_ = from.x12b_;
  to.x12c_ = from.x12c_;
  to.x12d_ = from.x12d_;
  to.x12e_ = from.x12e_;
  to.x12f_ = from.x12f_;
  to.x130_ = from.x130_;
  to.x131_ = from.x131_;
}

SLdrPathGenerator SLdrPathGenerator::MakeCopy(const SLdrPathGenerator& from) {
  SLdrPathGenerator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPathGenerator);
