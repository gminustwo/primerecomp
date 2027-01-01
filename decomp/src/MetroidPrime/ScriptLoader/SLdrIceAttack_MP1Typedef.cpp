// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIceAttack_MP1Typedef.hpp"

SLdrIceAttack_MP1Typedef::SLdrIceAttack_MP1Typedef()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, x40_(CObjectId::Invalid())
, x50_(CObjectId::Invalid())
, x60_(CObjectId::Invalid())
, x98_(CObjectId::Invalid())
, xa8_(6e+01f)
, xac_(42.0f)
, xb0_(true) {}

SLdrIceAttack_MP1Typedef::~SLdrIceAttack_MP1Typedef() {}

void SLdrIceAttack_MP1Typedef::Load(SLdrIceAttack_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb23c036d:
      to.x0_ = CObjectId(in);
      break;
    case 0x1cf59892:
      to.x10_ = CObjectId(in);
      break;
    case 0x18ece050:
      to.x20_ = CObjectId(in);
      break;
    case 0x3342218e:
      to.x30_ = CObjectId(in);
      break;
    case 0xff178a53:
      to.x40_ = CObjectId(in);
      break;
    case 0xba6c3f72:
      to.x50_ = CObjectId(in);
      break;
    case 0x2d6ad10d:
      to.x60_ = CObjectId(in);
      break;
    case 0x07679ec4:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x967dcb50:
      to.x98_ = CObjectId(in);
      break;
    case 0x139549d4:
      to.xa8_ = in.ReadReal32();
      break;
    case 0xd683fdfe:
      to.xac_ = in.ReadReal32();
      break;
    case 0xd7fa4f91:
      to.xb0_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIceAttack_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x07679ec4:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrIceAttack_MP1Typedef::DeepCopyTo(const SLdrIceAttack_MP1Typedef& from, SLdrIceAttack_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x60_ = from.x60_;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.x98_ = from.x98_;
  to.xa8_ = from.xa8_;
  to.xac_ = from.xac_;
  to.xb0_ = from.xb0_;
}

SLdrIceAttack_MP1Typedef SLdrIceAttack_MP1Typedef::MakeCopy(const SLdrIceAttack_MP1Typedef& from) {
  SLdrIceAttack_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
