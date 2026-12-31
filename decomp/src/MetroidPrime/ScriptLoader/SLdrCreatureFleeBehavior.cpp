// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureFleeBehavior.hpp"

SLdrCreatureFleeBehavior::SLdrCreatureFleeBehavior()
: xb0_(0.5f)
, xb4_(1e+02f)
, xb8_(16.0f)
, xbc_(0.5f)
, xc0_(8.0f)
, xc4_(8.0f)
, xc8_(-1.0f)
, xcc_(true)
, xcd_(false)
, xce_(false)
, xcf_(false) {}

SLdrCreatureFleeBehavior::~SLdrCreatureFleeBehavior() {}

void SLdrCreatureFleeBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureFleeBehavior::Load(SLdrCreatureFleeBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7dc22bec:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0x42a4fae2:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    case 0xd8250c93:
      to.x78_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xb548e5df:
      NScriptLoader::LoadValues(to.x88_, in, context);
      break;
    case 0x82bd68fc:
      to.xb0_ = in.ReadReal32();
      break;
    case 0xc706015f:
      to.xb4_ = in.ReadReal32();
      break;
    case 0xc782d8ee:
      to.xb8_ = in.ReadReal32();
      break;
    case 0x86afba20:
      to.xbc_ = in.ReadReal32();
      break;
    case 0xbbca02c2:
      to.xc0_ = in.ReadReal32();
      break;
    case 0xcb599944:
      to.xc4_ = in.ReadReal32();
      break;
    case 0x7cf575c6:
      to.xc8_ = in.ReadReal32();
      break;
    case 0x7774d2d7:
      to.xcc_ = in.ReadBool();
      break;
    case 0x32eef79b:
      to.xcd_ = in.ReadBool();
      break;
    case 0x755580b9:
      to.xce_ = in.ReadBool();
      break;
    case 0x3986cd2d:
      to.xcf_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureFleeBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7dc22bec:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0x42a4fae2:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0xd8250c93:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xb548e5df:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureFleeBehavior::DeepCopyTo(const SLdrCreatureFleeBehavior& from, SLdrCreatureFleeBehavior& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
  NScriptLoader::DeepCopy(from.x78_, to.x78_);
  to.x88_ = from.x88_;
  to.xb0_ = from.xb0_;
  to.xb4_ = from.xb4_;
  to.xb8_ = from.xb8_;
  to.xbc_ = from.xbc_;
  to.xc0_ = from.xc0_;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
  to.xcc_ = from.xcc_;
  to.xcd_ = from.xcd_;
  to.xce_ = from.xce_;
  to.xcf_ = from.xcf_;
}

SLdrCreatureFleeBehavior SLdrCreatureFleeBehavior::MakeCopy(const SLdrCreatureFleeBehavior& from) {
  SLdrCreatureFleeBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureFleeBehavior);
