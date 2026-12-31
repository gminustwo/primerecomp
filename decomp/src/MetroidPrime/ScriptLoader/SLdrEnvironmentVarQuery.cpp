// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvironmentVarQuery.hpp"

SLdrEnvironmentVarQuery::SLdrEnvironmentVarQuery()
: x8_()
, x40_(false)
, x41_(false)
, x42_(false)
, x43_(false) {}

SLdrEnvironmentVarQuery::~SLdrEnvironmentVarQuery() {}

void SLdrEnvironmentVarQuery::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEnvironmentVarQuery::Load(SLdrEnvironmentVarQuery& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb11580e1:
      to.x8_ = CGuid(in);
      break;
    case 0x14585f6c:
      NScriptLoader::LoadValues(to.x18_, in, context);
      break;
    case 0x6bdef762:
      to.x40_ = in.ReadBool();
      break;
    case 0x9f9862d7:
      to.x41_ = in.ReadBool();
      break;
    case 0xdbe12b90:
      to.x42_ = in.ReadBool();
      break;
    case 0x7600c5bb:
      to.x43_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvironmentVarQuery::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x14585f6c:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEnvironmentVarQuery::DeepCopyTo(const SLdrEnvironmentVarQuery& from, SLdrEnvironmentVarQuery& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
  to.x42_ = from.x42_;
  to.x43_ = from.x43_;
}

SLdrEnvironmentVarQuery SLdrEnvironmentVarQuery::MakeCopy(const SLdrEnvironmentVarQuery& from) {
  SLdrEnvironmentVarQuery copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEnvironmentVarQuery);
