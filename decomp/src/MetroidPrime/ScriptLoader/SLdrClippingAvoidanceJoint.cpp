// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrClippingAvoidanceJoint.hpp"

SLdrClippingAvoidanceJoint::SLdrClippingAvoidanceJoint()
: x0_(rstl::string_l(""))
, x18_(CVector3f(0.0f, 0.0f, 0.0f))
, x78_(rstl::string_l(""))
, x90_(0.5f)
, x94_(1)
, x98_(true)
, x99_(true)
, x9a_(false)
, x9b_(false) {}

SLdrClippingAvoidanceJoint::~SLdrClippingAvoidanceJoint() {}

void SLdrClippingAvoidanceJoint::Load(SLdrClippingAvoidanceJoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9d4f341c:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xbe40d4f2:
      to.x18_ = CVector3f(in);
      break;
    case 0x997eefc0:
      SLdrExplosionData::Load(to.mExplosionData, in, context);
      break;
    case 0xee74dacf:
      SLdrModelLightingData::Load(to.mModelLightingData, in, context);
      break;
    case 0xb9a8d891:
      to.x78_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x273711d1:
      to.x90_ = in.ReadReal32();
      break;
    case 0x58c98725:
      to.x94_ = in.ReadInt32();
      break;
    case 0x76705a72:
      to.x98_ = in.ReadBool();
      break;
    case 0xfe079926:
      to.x99_ = in.ReadBool();
      break;
    case 0x7e748b6b:
      to.x9a_ = in.ReadBool();
      break;
    case 0x01233011:
      to.x9b_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrClippingAvoidanceJoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x997eefc0:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    case 0xee74dacf:
      size += SLdrModelLightingData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrClippingAvoidanceJoint::DeepCopyTo(const SLdrClippingAvoidanceJoint& from, SLdrClippingAvoidanceJoint& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.x18_ = from.x18_;
  SLdrExplosionData::DeepCopyTo(from.mExplosionData, to.mExplosionData);
  SLdrModelLightingData::DeepCopyTo(from.mModelLightingData, to.mModelLightingData);
  NScriptLoader::DeepCopy(from.x78_, to.x78_);
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.x98_ = from.x98_;
  to.x99_ = from.x99_;
  to.x9a_ = from.x9a_;
  to.x9b_ = from.x9b_;
}

SLdrClippingAvoidanceJoint SLdrClippingAvoidanceJoint::MakeCopy(const SLdrClippingAvoidanceJoint& from) {
  SLdrClippingAvoidanceJoint copy;
  DeepCopyTo(from, copy);
  return copy;
}
