// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicCylinderBox.hpp"

SLdrDynamicCylinderBox::SLdrDynamicCylinderBox()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mRadius(0.0f)
, mHeight(0.0f) {}

SLdrDynamicCylinderBox::~SLdrDynamicCylinderBox() {}

ETypedefInterfaceType SLdrDynamicCylinderBox::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf125900a); }

void SLdrDynamicCylinderBox::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicCylinderBox::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicCylinderBox > copy = rstl::make_ncrc_ptr< SLdrDynamicCylinderBox >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicCylinderBox::Load(SLdrDynamicCylinderBox& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8f6e2b89:
      to.mOffset = CVector3f(in);
      break;
    case 0xbd6fb0e2:
      to.mRadius = in.ReadReal32();
      break;
    case 0xb74338c0:
      to.mHeight = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicCylinderBox::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicCylinderBox::DeepCopyTo(const SLdrDynamicCylinderBox& from, SLdrDynamicCylinderBox& to) {
  to.mOffset = from.mOffset;
  to.mRadius = from.mRadius;
  to.mHeight = from.mHeight;
}

SLdrDynamicCylinderBox SLdrDynamicCylinderBox::MakeCopy(const SLdrDynamicCylinderBox& from) {
  SLdrDynamicCylinderBox copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicCylinderBox);
