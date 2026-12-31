// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureNavigationLogic_Ground.hpp"

SLdrCreatureNavigationLogic_Ground::SLdrCreatureNavigationLogic_Ground()
: x3c_(2.0f)
, x40_(0.3f)
, x44_(0.6f)
, x48_(1.0f)
, x4c_(false)
, x4d_(false)
, x4e_(false)
, x4f_(false)
, x50_(false) {}

SLdrCreatureNavigationLogic_Ground::~SLdrCreatureNavigationLogic_Ground() {}

ETypedefInterfaceType SLdrCreatureNavigationLogic_Ground::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf32aab92); }

void SLdrCreatureNavigationLogic_Ground::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureNavigationLogic_Ground::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureNavigationLogic_Ground > copy = rstl::make_ncrc_ptr< SLdrCreatureNavigationLogic_Ground >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureNavigationLogic_Ground::Load(SLdrCreatureNavigationLogic_Ground& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf1d16b6c:
      SLdrCommonNavigationData::Load(to.mCommonNavigationData, in, context);
      break;
    case 0x275e665a:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x63cd9847:
      to.x40_ = in.ReadReal32();
      break;
    case 0xae072401:
      to.x44_ = in.ReadReal32();
      break;
    case 0x2e98c35e:
      to.x48_ = in.ReadReal32();
      break;
    case 0x332e9a6e:
      to.x4c_ = in.ReadBool();
      break;
    case 0x413b307b:
      to.x4d_ = in.ReadBool();
      break;
    case 0xf6860511:
      to.x4e_ = in.ReadBool();
      break;
    case 0x57f9f1fd:
      to.x4f_ = in.ReadBool();
      break;
    case 0x1db427f1:
      to.x50_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureNavigationLogic_Ground::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf1d16b6c:
      size += SLdrCommonNavigationData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureNavigationLogic_Ground::DeepCopyTo(const SLdrCreatureNavigationLogic_Ground& from, SLdrCreatureNavigationLogic_Ground& to) {
  SLdrCommonNavigationData::DeepCopyTo(from.mCommonNavigationData, to.mCommonNavigationData);
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x4d_ = from.x4d_;
  to.x4e_ = from.x4e_;
  to.x4f_ = from.x4f_;
  to.x50_ = from.x50_;
}

SLdrCreatureNavigationLogic_Ground SLdrCreatureNavigationLogic_Ground::MakeCopy(const SLdrCreatureNavigationLogic_Ground& from) {
  SLdrCreatureNavigationLogic_Ground copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureNavigationLogic_Ground);
