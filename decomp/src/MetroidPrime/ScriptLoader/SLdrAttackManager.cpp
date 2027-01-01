// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAttackManager.hpp"

SLdrAttackManager::SLdrAttackManager()
: x8_()
, x70_()
, xd8_(CDataEnumValue::Invalid())
, mAttackManagerTargetType(ELdrAttackManagerTargetType(0))
, x13c_(0)
, x140_(false) {}

SLdrAttackManager::~SLdrAttackManager() {}

void SLdrAttackManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAttackManager::Load(SLdrAttackManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x133c4725:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x7fc829da:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0xf664612f:
      to.xd8_ = CDataEnumValue(in);
      break;
    case 0xe031659a:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0x36b5003e:
      NScriptLoader::LoadTypedefs(to.xe8_, in, context);
      break;
    case 0xf3ec0d60:
      NScriptLoader::LoadStructures(to.x110_, in, context);
      break;
    case 0x95c5a408:
      to.mAttackManagerTargetType = LdrToEnum_AttackManagerTargetType(in);
      break;
    case 0x383ce948:
      to.x13c_ = in.ReadUint32();
      break;
    case 0xf117f016:
      to.x140_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAttackManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x133c4725:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0x7fc829da:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xe031659a:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0x36b5003e:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIAttackManagerScoringCriterion > >(size, in);
      break;
    case 0xf3ec0d60:
      NScriptLoader::AddListSize< SLdrCreatureActionTokenSetArray >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAttackManager::DeepCopyTo(const SLdrAttackManager& from, SLdrAttackManager& to) {
  to.x8_ = from.x8_;
  to.x70_ = from.x70_;
  to.xd8_ = from.xd8_;
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  NScriptLoader::DeepCopy(from.xe8_, to.xe8_);
  NScriptLoader::DeepCopy(from.x110_, to.x110_);
  to.mAttackManagerTargetType = from.mAttackManagerTargetType;
  to.x13c_ = from.x13c_;
  to.x140_ = from.x140_;
}

SLdrAttackManager SLdrAttackManager::MakeCopy(const SLdrAttackManager& from) {
  SLdrAttackManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAttackManager);
