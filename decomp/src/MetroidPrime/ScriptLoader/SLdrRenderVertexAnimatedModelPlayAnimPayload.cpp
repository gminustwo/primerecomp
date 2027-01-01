// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModelPlayAnimPayload.hpp"

SLdrRenderVertexAnimatedModelPlayAnimPayload::SLdrRenderVertexAnimatedModelPlayAnimPayload()
: x8_(rstl::string_l(""))
, mVertexAnimationPlayDirection(ELdrVertexAnimationPlayDirection(0))
, mVertexAnimationPlayWrapMode(ELdrVertexAnimationPlayWrapMode(1))
, x28_(1.0f)
, x2c_(0)
, x30_(false) {}

SLdrRenderVertexAnimatedModelPlayAnimPayload::~SLdrRenderVertexAnimatedModelPlayAnimPayload() {}

ETypedefInterfaceType SLdrRenderVertexAnimatedModelPlayAnimPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe791385d); }

void SLdrRenderVertexAnimatedModelPlayAnimPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderVertexAnimatedModelPlayAnimPayload::Clone() const {
  rstl::ncrc_ptr< SLdrRenderVertexAnimatedModelPlayAnimPayload > copy = rstl::make_ncrc_ptr< SLdrRenderVertexAnimatedModelPlayAnimPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderVertexAnimatedModelPlayAnimPayload::Load(SLdrRenderVertexAnimatedModelPlayAnimPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e58f65f:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x25130e44:
      to.mVertexAnimationPlayDirection = LdrToEnum_VertexAnimationPlayDirection(in);
      break;
    case 0xe11cc754:
      to.mVertexAnimationPlayWrapMode = LdrToEnum_VertexAnimationPlayWrapMode(in);
      break;
    case 0x8c95ebb5:
      to.x28_ = in.ReadReal32();
      break;
    case 0xa60f6249:
      to.x2c_ = in.ReadUint32();
      break;
    case 0x623b24f3:
      to.x30_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderVertexAnimatedModelPlayAnimPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderVertexAnimatedModelPlayAnimPayload::DeepCopyTo(const SLdrRenderVertexAnimatedModelPlayAnimPayload& from, SLdrRenderVertexAnimatedModelPlayAnimPayload& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.mVertexAnimationPlayDirection = from.mVertexAnimationPlayDirection;
  to.mVertexAnimationPlayWrapMode = from.mVertexAnimationPlayWrapMode;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
}

SLdrRenderVertexAnimatedModelPlayAnimPayload SLdrRenderVertexAnimatedModelPlayAnimPayload::MakeCopy(const SLdrRenderVertexAnimatedModelPlayAnimPayload& from) {
  SLdrRenderVertexAnimatedModelPlayAnimPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderVertexAnimatedModelPlayAnimPayload);
