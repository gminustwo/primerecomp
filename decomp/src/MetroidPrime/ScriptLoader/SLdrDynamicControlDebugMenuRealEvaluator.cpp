// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuRealEvaluator.hpp"

SLdrDynamicControlDebugMenuRealEvaluator::SLdrDynamicControlDebugMenuRealEvaluator()
: mName(rstl::string_l("Controller/Control Scheme/Example/Entry"))
, mAddToDebugMenu(false) {}

SLdrDynamicControlDebugMenuRealEvaluator::~SLdrDynamicControlDebugMenuRealEvaluator() {}

ETypedefInterfaceType SLdrDynamicControlDebugMenuRealEvaluator::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5861dfec); }

void SLdrDynamicControlDebugMenuRealEvaluator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlDebugMenuRealEvaluator::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlDebugMenuRealEvaluator > copy = rstl::make_ncrc_ptr< SLdrDynamicControlDebugMenuRealEvaluator >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlDebugMenuRealEvaluator::Load(SLdrDynamicControlDebugMenuRealEvaluator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x89d32fbd:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xfe23ff86:
      to.mMenuData = NScriptLoader::LoadTypedef< SLdrDebugMenuDataReal >(in, context);
      break;
    case 0xe5829e4b:
      to.mControl = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xcb822b1f:
      to.mAddToDebugMenu = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlDebugMenuRealEvaluator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfe23ff86:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xe5829e4b:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlDebugMenuRealEvaluator::DeepCopyTo(const SLdrDynamicControlDebugMenuRealEvaluator& from, SLdrDynamicControlDebugMenuRealEvaluator& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  NScriptLoader::DeepCopy(from.mMenuData, to.mMenuData);
  NScriptLoader::DeepCopy(from.mControl, to.mControl);
  to.mAddToDebugMenu = from.mAddToDebugMenu;
}

SLdrDynamicControlDebugMenuRealEvaluator SLdrDynamicControlDebugMenuRealEvaluator::MakeCopy(const SLdrDynamicControlDebugMenuRealEvaluator& from) {
  SLdrDynamicControlDebugMenuRealEvaluator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlDebugMenuRealEvaluator);
