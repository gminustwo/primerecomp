// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorCollisionRenderBounds.hpp"

SLdrActorCollisionRenderBounds::SLdrActorCollisionRenderBounds() {}

SLdrActorCollisionRenderBounds::~SLdrActorCollisionRenderBounds() {}

ETypedefInterfaceType SLdrActorCollisionRenderBounds::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe24e4b70); }

void SLdrActorCollisionRenderBounds::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrActorCollisionRenderBounds::Clone() const {
  rstl::ncrc_ptr< SLdrActorCollisionRenderBounds > copy = rstl::make_ncrc_ptr< SLdrActorCollisionRenderBounds >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrActorCollisionRenderBounds::Load(SLdrActorCollisionRenderBounds& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrActorCollisionRenderBounds::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorCollisionRenderBounds::DeepCopyTo(const SLdrActorCollisionRenderBounds& from, SLdrActorCollisionRenderBounds& to) {
}

SLdrActorCollisionRenderBounds SLdrActorCollisionRenderBounds::MakeCopy(const SLdrActorCollisionRenderBounds& from) {
  SLdrActorCollisionRenderBounds copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrActorCollisionRenderBounds);
