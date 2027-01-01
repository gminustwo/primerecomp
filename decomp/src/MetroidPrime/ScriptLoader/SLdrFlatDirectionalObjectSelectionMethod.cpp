// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlatDirectionalObjectSelectionMethod.hpp"

SLdrFlatDirectionalObjectSelectionMethod::SLdrFlatDirectionalObjectSelectionMethod()
: xc_(CDataEnumValue::Invalid())
, x10_(CDataEnumValue::Invalid()) {}

SLdrFlatDirectionalObjectSelectionMethod::~SLdrFlatDirectionalObjectSelectionMethod() {}

ETypedefInterfaceType SLdrFlatDirectionalObjectSelectionMethod::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb9846c71); }

void SLdrFlatDirectionalObjectSelectionMethod::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFlatDirectionalObjectSelectionMethod::Clone() const {
  rstl::ncrc_ptr< SLdrFlatDirectionalObjectSelectionMethod > copy = rstl::make_ncrc_ptr< SLdrFlatDirectionalObjectSelectionMethod >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFlatDirectionalObjectSelectionMethod::Load(SLdrFlatDirectionalObjectSelectionMethod& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5a3bbfc4:
      SLdrObjectSelectionMethodFlags::Load(to.mObjectSelectionMethodFlags, in, context);
      break;
    case 0x4dfd301c:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0x1c037c1b:
      to.x10_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlatDirectionalObjectSelectionMethod::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5a3bbfc4:
      size += SLdrObjectSelectionMethodFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlatDirectionalObjectSelectionMethod::DeepCopyTo(const SLdrFlatDirectionalObjectSelectionMethod& from, SLdrFlatDirectionalObjectSelectionMethod& to) {
  SLdrObjectSelectionMethodFlags::DeepCopyTo(from.mObjectSelectionMethodFlags, to.mObjectSelectionMethodFlags);
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrFlatDirectionalObjectSelectionMethod SLdrFlatDirectionalObjectSelectionMethod::MakeCopy(const SLdrFlatDirectionalObjectSelectionMethod& from) {
  SLdrFlatDirectionalObjectSelectionMethod copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFlatDirectionalObjectSelectionMethod);
