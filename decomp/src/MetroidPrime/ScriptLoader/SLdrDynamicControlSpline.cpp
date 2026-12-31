// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlSpline.hpp"

SLdrDynamicControlSpline::SLdrDynamicControlSpline()
: x50_(rstl::string_l("SplineRemapped")) {}

SLdrDynamicControlSpline::~SLdrDynamicControlSpline() {}

ETypedefInterfaceType SLdrDynamicControlSpline::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbfe5b7e2); }

void SLdrDynamicControlSpline::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlSpline::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlSpline > copy = rstl::make_ncrc_ptr< SLdrDynamicControlSpline >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlSpline::Load(SLdrDynamicControlSpline& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2de58a3e:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x370ab334:
      to.mControl = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x2acac9d0:
      to.x50_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlSpline::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2de58a3e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x370ab334:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlSpline::DeepCopyTo(const SLdrDynamicControlSpline& from, SLdrDynamicControlSpline& to) {
  to.mSpline = from.mSpline;
  NScriptLoader::DeepCopy(from.mControl, to.mControl);
  NScriptLoader::DeepCopy(from.x50_, to.x50_);
}

SLdrDynamicControlSpline SLdrDynamicControlSpline::MakeCopy(const SLdrDynamicControlSpline& from) {
  SLdrDynamicControlSpline copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlSpline);
