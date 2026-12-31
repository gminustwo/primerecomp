// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorCollisionCapsule.hpp"

SLdrActorCollisionCapsule::SLdrActorCollisionCapsule()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mHeight(0.0f)
, mRadius(0.0f) {}

SLdrActorCollisionCapsule::~SLdrActorCollisionCapsule() {}

ETypedefInterfaceType SLdrActorCollisionCapsule::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6e42f199); }

void SLdrActorCollisionCapsule::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrActorCollisionCapsule::Clone() const {
  rstl::ncrc_ptr< SLdrActorCollisionCapsule > copy = rstl::make_ncrc_ptr< SLdrActorCollisionCapsule >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrActorCollisionCapsule::Load(SLdrActorCollisionCapsule& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfce6102f:
      to.mOffset = CVector3f(in);
      break;
    case 0x128c69b2:
      to.mHeight = in.ReadReal32();
      break;
    case 0x84d89995:
      to.mRadius = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorCollisionCapsule::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorCollisionCapsule::DeepCopyTo(const SLdrActorCollisionCapsule& from, SLdrActorCollisionCapsule& to) {
  to.mOffset = from.mOffset;
  to.mHeight = from.mHeight;
  to.mRadius = from.mRadius;
}

SLdrActorCollisionCapsule SLdrActorCollisionCapsule::MakeCopy(const SLdrActorCollisionCapsule& from) {
  SLdrActorCollisionCapsule copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrActorCollisionCapsule);
