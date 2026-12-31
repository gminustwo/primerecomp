// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorCollisionDCLN.hpp"

SLdrActorCollisionDCLN::SLdrActorCollisionDCLN()
: mCollisionModel(CObjectId::Invalid()) {}

SLdrActorCollisionDCLN::~SLdrActorCollisionDCLN() {}

ETypedefInterfaceType SLdrActorCollisionDCLN::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf81daa61); }

void SLdrActorCollisionDCLN::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrActorCollisionDCLN::Clone() const {
  rstl::ncrc_ptr< SLdrActorCollisionDCLN > copy = rstl::make_ncrc_ptr< SLdrActorCollisionDCLN >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrActorCollisionDCLN::Load(SLdrActorCollisionDCLN& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4e99bc64:
      to.mCollisionModel = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorCollisionDCLN::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorCollisionDCLN::DeepCopyTo(const SLdrActorCollisionDCLN& from, SLdrActorCollisionDCLN& to) {
  to.mCollisionModel = from.mCollisionModel;
}

SLdrActorCollisionDCLN SLdrActorCollisionDCLN::MakeCopy(const SLdrActorCollisionDCLN& from) {
  SLdrActorCollisionDCLN copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrActorCollisionDCLN);
