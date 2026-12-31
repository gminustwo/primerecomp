// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIGeneratorSelector.hpp"

SLdrAIGeneratorSelector::SLdrAIGeneratorSelector()
: x44_(5)
, x48_(1)
, x4c_(3)
, x50_(1e+01f)
, x54_(0)
, x58_(45.0f)
, x5c_(true)
, x5d_(true)
, x5e_(false)
, x5f_(false) {}

SLdrAIGeneratorSelector::~SLdrAIGeneratorSelector() {}

void SLdrAIGeneratorSelector::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAIGeneratorSelector::Load(SLdrAIGeneratorSelector& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3aad6029:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x14f4ae3a:
      SLdrCollisionMaterial::Load(to.mCollisionMaterial, in, context);
      break;
    case 0x740060a8:
      to.x44_ = in.ReadInt32();
      break;
    case 0xac5a2d54:
      to.x48_ = in.ReadInt32();
      break;
    case 0x34f0861c:
      to.x4c_ = in.ReadInt32();
      break;
    case 0xae977761:
      to.x50_ = in.ReadReal32();
      break;
    case 0xc16c61a6:
      to.x54_ = in.ReadUint32();
      break;
    case 0xae0e3fa0:
      to.x58_ = in.ReadReal32();
      break;
    case 0x2617b102:
      to.x5c_ = in.ReadBool();
      break;
    case 0x7f2f2804:
      to.x5d_ = in.ReadBool();
      break;
    case 0xfce9bc2b:
      to.x5e_ = in.ReadBool();
      break;
    case 0x96bc8d87:
      to.x5f_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAIGeneratorSelector::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3aad6029:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x14f4ae3a:
      size += SLdrCollisionMaterial::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAIGeneratorSelector::DeepCopyTo(const SLdrAIGeneratorSelector& from, SLdrAIGeneratorSelector& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrCollisionMaterial::DeepCopyTo(from.mCollisionMaterial, to.mCollisionMaterial);
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x5d_ = from.x5d_;
  to.x5e_ = from.x5e_;
  to.x5f_ = from.x5f_;
}

SLdrAIGeneratorSelector SLdrAIGeneratorSelector::MakeCopy(const SLdrAIGeneratorSelector& from) {
  SLdrAIGeneratorSelector copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAIGeneratorSelector);
