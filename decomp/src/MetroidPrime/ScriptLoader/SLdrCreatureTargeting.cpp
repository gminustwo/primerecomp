// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureTargeting.hpp"

SLdrCreatureTargeting::SLdrCreatureTargeting()
: x150_(3.0f)
, x154_(5.0f)
, x158_(4.0f)
, x15c_(true)
, x15d_(true)
, x15e_(false)
, x15f_(false)
, x160_(true) {}

SLdrCreatureTargeting::~SLdrCreatureTargeting() {}

void SLdrCreatureTargeting::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureTargeting::Load(SLdrCreatureTargeting& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2e50f4a7:
      SLdrAiTargetType::Load(to.mAiTargetType, in, context);
      break;
    case 0x166ff265:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    case 0x75aaa6f9:
      NScriptLoader::LoadTypedefs(to.xd8_, in, context);
      break;
    case 0x436efb87:
      NScriptLoader::LoadTypedefs(to.x100_, in, context);
      break;
    case 0x1890567f:
      NScriptLoader::LoadStructures(to.x128_, in, context);
      break;
    case 0x92bc2c3d:
      to.x150_ = in.ReadReal32();
      break;
    case 0x5609c25f:
      to.x154_ = in.ReadReal32();
      break;
    case 0x887e0156:
      to.x158_ = in.ReadReal32();
      break;
    case 0x395a78c6:
      to.x15c_ = in.ReadBool();
      break;
    case 0x3ace3cb5:
      to.x15d_ = in.ReadBool();
      break;
    case 0x05132b3c:
      to.x15e_ = in.ReadBool();
      break;
    case 0xa05050d9:
      to.x15f_ = in.ReadBool();
      break;
    case 0x38e64127:
      to.x160_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureTargeting::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2e50f4a7:
      size += SLdrAiTargetType::CalculateAllocatedMemorySize(in);
      break;
    case 0x166ff265:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x75aaa6f9:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrITargetSelector > >(size, in);
      break;
    case 0x436efb87:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrITargetPriorityCriterion > >(size, in);
      break;
    case 0x1890567f:
      NScriptLoader::AddListSize< SLdrTargetPriorityCriteria >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureTargeting::DeepCopyTo(const SLdrCreatureTargeting& from, SLdrCreatureTargeting& to) {
  SLdrAiTargetType::DeepCopyTo(from.mAiTargetType, to.mAiTargetType);
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
  NScriptLoader::DeepCopy(from.xd8_, to.xd8_);
  NScriptLoader::DeepCopy(from.x100_, to.x100_);
  NScriptLoader::DeepCopy(from.x128_, to.x128_);
  to.x150_ = from.x150_;
  to.x154_ = from.x154_;
  to.x158_ = from.x158_;
  to.x15c_ = from.x15c_;
  to.x15d_ = from.x15d_;
  to.x15e_ = from.x15e_;
  to.x15f_ = from.x15f_;
  to.x160_ = from.x160_;
}

SLdrCreatureTargeting SLdrCreatureTargeting::MakeCopy(const SLdrCreatureTargeting& from) {
  SLdrCreatureTargeting copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureTargeting);
