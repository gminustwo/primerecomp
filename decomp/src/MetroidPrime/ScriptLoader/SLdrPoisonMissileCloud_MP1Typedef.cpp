// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPoisonMissileCloud_MP1Typedef.hpp"

SLdrPoisonMissileCloud_MP1Typedef::SLdrPoisonMissileCloud_MP1Typedef()
: mParticle(CObjectId::Invalid())
, mTexture(CObjectId::Invalid())
, x80_(0.3f)
, x84_(0.3f)
, x88_(0.3f)
, x8c_(true)
, x8d_(true)
, x8e_(false)
, x8f_(false)
, x90_(true) {}

SLdrPoisonMissileCloud_MP1Typedef::~SLdrPoisonMissileCloud_MP1Typedef() {}

void SLdrPoisonMissileCloud_MP1Typedef::Load(SLdrPoisonMissileCloud_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79d26b17:
      to.mParticle = CObjectId(in);
      break;
    case 0x7687eade:
      to.mTexture = CObjectId(in);
      break;
    case 0x0b4dbcda:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x050b48b4:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x086cb2b0:
      to.x80_ = in.ReadReal32();
      break;
    case 0x50078e2b:
      to.x84_ = in.ReadReal32();
      break;
    case 0x2c38a153:
      to.x88_ = in.ReadReal32();
      break;
    case 0x498db3f1:
      to.x8c_ = in.ReadBool();
      break;
    case 0xd551e7ef:
      to.x8d_ = in.ReadBool();
      break;
    case 0x1bc30212:
      to.x8e_ = in.ReadBool();
      break;
    case 0x323fcc1e:
      to.x8f_ = in.ReadBool();
      break;
    case 0x8512b0bf:
      to.x90_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPoisonMissileCloud_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b4dbcda:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x050b48b4:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPoisonMissileCloud_MP1Typedef::DeepCopyTo(const SLdrPoisonMissileCloud_MP1Typedef& from, SLdrPoisonMissileCloud_MP1Typedef& to) {
  to.mParticle = from.mParticle;
  to.mTexture = from.mTexture;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.mSpline = from.mSpline;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x8d_ = from.x8d_;
  to.x8e_ = from.x8e_;
  to.x8f_ = from.x8f_;
  to.x90_ = from.x90_;
}

SLdrPoisonMissileCloud_MP1Typedef SLdrPoisonMissileCloud_MP1Typedef::MakeCopy(const SLdrPoisonMissileCloud_MP1Typedef& from) {
  SLdrPoisonMissileCloud_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
