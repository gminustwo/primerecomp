// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorCollisionAABox.hpp"

SLdrActorCollisionAABox::SLdrActorCollisionAABox()
: mSize(CVector3f(0.0f, 0.0f, 0.0f))
, mOffset(CVector3f(0.0f, 0.0f, 0.0f)) {}

SLdrActorCollisionAABox::~SLdrActorCollisionAABox() {}

ETypedefInterfaceType SLdrActorCollisionAABox::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc4b002dd); }

void SLdrActorCollisionAABox::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrActorCollisionAABox::Clone() const {
  rstl::ncrc_ptr< SLdrActorCollisionAABox > copy = rstl::make_ncrc_ptr< SLdrActorCollisionAABox >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrActorCollisionAABox::Load(SLdrActorCollisionAABox& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x068f982f:
      to.mSize = CVector3f(in);
      break;
    case 0x53bd3ab0:
      to.mOffset = CVector3f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorCollisionAABox::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorCollisionAABox::DeepCopyTo(const SLdrActorCollisionAABox& from, SLdrActorCollisionAABox& to) {
  to.mSize = from.mSize;
  to.mOffset = from.mOffset;
}

SLdrActorCollisionAABox SLdrActorCollisionAABox::MakeCopy(const SLdrActorCollisionAABox& from) {
  SLdrActorCollisionAABox copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrActorCollisionAABox);
