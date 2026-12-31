// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNotSTD_DockMP1.hpp"

SLdrNotSTD_DockMP1::SLdrNotSTD_DockMP1()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l(""))
, x58_(true)
, x59_(true) {}

SLdrNotSTD_DockMP1::~SLdrNotSTD_DockMP1() {}

void SLdrNotSTD_DockMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNotSTD_DockMP1::Load(SLdrNotSTD_DockMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb0042d72:
      to.x8_ = CObjectId(in);
      break;
    case 0x19949cf9:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x0b1b5e21:
      NScriptLoader::LoadValues(to.x30_, in, context);
      break;
    case 0x362f213c:
      to.x58_ = in.ReadBool();
      break;
    case 0x0e5dfc56:
      to.x59_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNotSTD_DockMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b1b5e21:
      NScriptLoader::AddValuesSize< CVector3f >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNotSTD_DockMP1::DeepCopyTo(const SLdrNotSTD_DockMP1& from, SLdrNotSTD_DockMP1& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x30_ = from.x30_;
  to.x58_ = from.x58_;
  to.x59_ = from.x59_;
}

SLdrNotSTD_DockMP1 SLdrNotSTD_DockMP1::MakeCopy(const SLdrNotSTD_DockMP1& from) {
  SLdrNotSTD_DockMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNotSTD_DockMP1);
