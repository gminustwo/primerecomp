// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModelSetAnimPhasePayload.hpp"

SLdrRenderVertexAnimatedModelSetAnimPhasePayload::SLdrRenderVertexAnimatedModelSetAnimPhasePayload()
: x8_(rstl::string_l(""))
, mVertexAnimationPlayDirection(ELdrVertexAnimationPlayDirection(0))
, mVertexAnimationPlayWrapMode(ELdrVertexAnimationPlayWrapMode(0))
, x28_(0)
, x2c_(false) {}

SLdrRenderVertexAnimatedModelSetAnimPhasePayload::~SLdrRenderVertexAnimatedModelSetAnimPhasePayload() {}

ETypedefInterfaceType SLdrRenderVertexAnimatedModelSetAnimPhasePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc9aa7f0f); }

void SLdrRenderVertexAnimatedModelSetAnimPhasePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderVertexAnimatedModelSetAnimPhasePayload::Clone() const {
  rstl::ncrc_ptr< SLdrRenderVertexAnimatedModelSetAnimPhasePayload > copy = rstl::make_ncrc_ptr< SLdrRenderVertexAnimatedModelSetAnimPhasePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderVertexAnimatedModelSetAnimPhasePayload::Load(SLdrRenderVertexAnimatedModelSetAnimPhasePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x27401dc8:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x671551c2:
      to.mVertexAnimationPlayDirection = LdrToEnum_VertexAnimationPlayDirection(in);
      break;
    case 0x3d8f8dfe:
      to.mVertexAnimationPlayWrapMode = LdrToEnum_VertexAnimationPlayWrapMode(in);
      break;
    case 0xfb8f7364:
      to.x28_ = in.ReadUint32();
      break;
    case 0x92def904:
      to.x2c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderVertexAnimatedModelSetAnimPhasePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderVertexAnimatedModelSetAnimPhasePayload::DeepCopyTo(const SLdrRenderVertexAnimatedModelSetAnimPhasePayload& from, SLdrRenderVertexAnimatedModelSetAnimPhasePayload& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.mVertexAnimationPlayDirection = from.mVertexAnimationPlayDirection;
  to.mVertexAnimationPlayWrapMode = from.mVertexAnimationPlayWrapMode;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
}

SLdrRenderVertexAnimatedModelSetAnimPhasePayload SLdrRenderVertexAnimatedModelSetAnimPhasePayload::MakeCopy(const SLdrRenderVertexAnimatedModelSetAnimPhasePayload& from) {
  SLdrRenderVertexAnimatedModelSetAnimPhasePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderVertexAnimatedModelSetAnimPhasePayload);
