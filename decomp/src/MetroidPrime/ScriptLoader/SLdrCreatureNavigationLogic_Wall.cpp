// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureNavigationLogic_Wall.hpp"

SLdrCreatureNavigationLogic_Wall::SLdrCreatureNavigationLogic_Wall()
: x3c_(1.8e+02f)
, x40_(9e+01f)
, x44_(0.0f)
, x48_(0.25f)
, x4c_(89.0f)
, x50_(89.0f)
, x54_(true) {}

SLdrCreatureNavigationLogic_Wall::~SLdrCreatureNavigationLogic_Wall() {}

ETypedefInterfaceType SLdrCreatureNavigationLogic_Wall::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2f34c084); }

void SLdrCreatureNavigationLogic_Wall::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureNavigationLogic_Wall::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureNavigationLogic_Wall > copy = rstl::make_ncrc_ptr< SLdrCreatureNavigationLogic_Wall >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureNavigationLogic_Wall::Load(SLdrCreatureNavigationLogic_Wall& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa08d7f04:
      SLdrCommonNavigationData::Load(to.mCommonNavigationData, in, context);
      break;
    case 0xbe8f4529:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x479c4af2:
      to.x40_ = in.ReadReal32();
      break;
    case 0xa8cff785:
      to.x44_ = in.ReadReal32();
      break;
    case 0xe985feee:
      to.x48_ = in.ReadReal32();
      break;
    case 0x316cf573:
      to.x4c_ = in.ReadReal32();
      break;
    case 0x4194b694:
      to.x50_ = in.ReadReal32();
      break;
    case 0xfed2abdc:
      to.x54_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureNavigationLogic_Wall::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa08d7f04:
      size += SLdrCommonNavigationData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureNavigationLogic_Wall::DeepCopyTo(const SLdrCreatureNavigationLogic_Wall& from, SLdrCreatureNavigationLogic_Wall& to) {
  SLdrCommonNavigationData::DeepCopyTo(from.mCommonNavigationData, to.mCommonNavigationData);
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
}

SLdrCreatureNavigationLogic_Wall SLdrCreatureNavigationLogic_Wall::MakeCopy(const SLdrCreatureNavigationLogic_Wall& from) {
  SLdrCreatureNavigationLogic_Wall copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureNavigationLogic_Wall);
