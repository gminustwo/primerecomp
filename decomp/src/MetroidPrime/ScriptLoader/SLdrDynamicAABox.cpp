// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicAABox.hpp"

SLdrDynamicAABox::SLdrDynamicAABox()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mWidth(0.0f)
, mHeight(0.0f)
, mDepth(0.0f) {}

SLdrDynamicAABox::~SLdrDynamicAABox() {}

ETypedefInterfaceType SLdrDynamicAABox::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc9991902); }

void SLdrDynamicAABox::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicAABox::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicAABox > copy = rstl::make_ncrc_ptr< SLdrDynamicAABox >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicAABox::Load(SLdrDynamicAABox& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9a560d24:
      to.mOffset = CVector3f(in);
      break;
    case 0xb4982b55:
      to.mWidth = in.ReadReal32();
      break;
    case 0x9a2a9213:
      to.mHeight = in.ReadReal32();
      break;
    case 0xa949537d:
      to.mDepth = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicAABox::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicAABox::DeepCopyTo(const SLdrDynamicAABox& from, SLdrDynamicAABox& to) {
  to.mOffset = from.mOffset;
  to.mWidth = from.mWidth;
  to.mHeight = from.mHeight;
  to.mDepth = from.mDepth;
}

SLdrDynamicAABox SLdrDynamicAABox::MakeCopy(const SLdrDynamicAABox& from) {
  SLdrDynamicAABox copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicAABox);
