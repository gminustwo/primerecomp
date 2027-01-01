// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraBehaviorData.hpp"

SLdrAnimatedCameraBehaviorData::SLdrAnimatedCameraBehaviorData()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l(""))
, x30_(true)
, x31_(true)
, x32_(false) {}

SLdrAnimatedCameraBehaviorData::~SLdrAnimatedCameraBehaviorData() {}

ETypedefInterfaceType SLdrAnimatedCameraBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf5bd278d); }

void SLdrAnimatedCameraBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAnimatedCameraBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrAnimatedCameraBehaviorData > copy = rstl::make_ncrc_ptr< SLdrAnimatedCameraBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAnimatedCameraBehaviorData::Load(SLdrAnimatedCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x03ec2be0:
      to.x8_ = CObjectId(in);
      break;
    case 0x8c8e6720:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x2a569925:
      to.x30_ = in.ReadBool();
      break;
    case 0x915125f5:
      to.x31_ = in.ReadBool();
      break;
    case 0xfb08ab13:
      to.x32_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimatedCameraBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimatedCameraBehaviorData::DeepCopyTo(const SLdrAnimatedCameraBehaviorData& from, SLdrAnimatedCameraBehaviorData& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x30_ = from.x30_;
  to.x31_ = from.x31_;
  to.x32_ = from.x32_;
}

SLdrAnimatedCameraBehaviorData SLdrAnimatedCameraBehaviorData::MakeCopy(const SLdrAnimatedCameraBehaviorData& from) {
  SLdrAnimatedCameraBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAnimatedCameraBehaviorData);
