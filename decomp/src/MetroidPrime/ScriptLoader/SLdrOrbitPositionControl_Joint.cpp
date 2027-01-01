// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOrbitPositionControl_Joint.hpp"

SLdrOrbitPositionControl_Joint::SLdrOrbitPositionControl_Joint()
: mJointName(rstl::string_l("")) {}

SLdrOrbitPositionControl_Joint::~SLdrOrbitPositionControl_Joint() {}

ETypedefInterfaceType SLdrOrbitPositionControl_Joint::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xab054402); }

void SLdrOrbitPositionControl_Joint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrOrbitPositionControl_Joint::Clone() const {
  rstl::ncrc_ptr< SLdrOrbitPositionControl_Joint > copy = rstl::make_ncrc_ptr< SLdrOrbitPositionControl_Joint >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrOrbitPositionControl_Joint::Load(SLdrOrbitPositionControl_Joint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7e6a336a:
      to.mJointName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOrbitPositionControl_Joint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrOrbitPositionControl_Joint::DeepCopyTo(const SLdrOrbitPositionControl_Joint& from, SLdrOrbitPositionControl_Joint& to) {
  NScriptLoader::DeepCopy(from.mJointName, to.mJointName);
}

SLdrOrbitPositionControl_Joint SLdrOrbitPositionControl_Joint::MakeCopy(const SLdrOrbitPositionControl_Joint& from) {
  SLdrOrbitPositionControl_Joint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrOrbitPositionControl_Joint);
