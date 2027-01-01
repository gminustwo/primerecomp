// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionExternalFSM.hpp"

SLdrCreatureActionExternalFSM::SLdrCreatureActionExternalFSM()
: mStateMachine(CObjectId::Invalid())
, mSubFlowName(rstl::string_l("DeployAction_ExternalActionFSM"))
, mActionAnimSet(0) {}

SLdrCreatureActionExternalFSM::~SLdrCreatureActionExternalFSM() {}

ETypedefInterfaceType SLdrCreatureActionExternalFSM::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xa17046ef); }

void SLdrCreatureActionExternalFSM::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionExternalFSM::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionExternalFSM > copy = rstl::make_ncrc_ptr< SLdrCreatureActionExternalFSM >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionExternalFSM::Load(SLdrCreatureActionExternalFSM& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x06d71ab1:
      SLdrCommonActionData::Load(to.mCommonActionData, in, context);
      break;
    case 0x4a7b5e2c:
      to.mStateMachine = CObjectId(in);
      break;
    case 0xc4d8cf8e:
      to.mSubFlowName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xa8246fb4:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    case 0x00c059ac:
      NScriptLoader::LoadTypedefs(to.mFollowUpActions, in, context);
      break;
    case 0xa5be5aeb:
      to.mFollowUpActionSelector = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x600e0814:
      NScriptLoader::LoadValues(to.x130_, in, context);
      break;
    case 0xcbd4e8d7:
      NScriptLoader::LoadStructures(to.mVariableOverrides, in, context);
      break;
    case 0x342e1c62:
      to.mActionAnimSet = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionExternalFSM::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x06d71ab1:
      size += SLdrCommonActionData::CalculateAllocatedMemorySize(in);
      break;
    case 0xa8246fb4:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0x00c059ac:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0xa5be5aeb:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x600e0814:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0xcbd4e8d7:
      NScriptLoader::AddListSize< SLdrFSMVariableOverride >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionExternalFSM::DeepCopyTo(const SLdrCreatureActionExternalFSM& from, SLdrCreatureActionExternalFSM& to) {
  SLdrCommonActionData::DeepCopyTo(from.mCommonActionData, to.mCommonActionData);
  to.mStateMachine = from.mStateMachine;
  NScriptLoader::DeepCopy(from.mSubFlowName, to.mSubFlowName);
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
  NScriptLoader::DeepCopy(from.mFollowUpActions, to.mFollowUpActions);
  NScriptLoader::DeepCopy(from.mFollowUpActionSelector, to.mFollowUpActionSelector);
  to.x130_ = from.x130_;
  NScriptLoader::DeepCopy(from.mVariableOverrides, to.mVariableOverrides);
  to.mActionAnimSet = from.mActionAnimSet;
}

SLdrCreatureActionExternalFSM SLdrCreatureActionExternalFSM::MakeCopy(const SLdrCreatureActionExternalFSM& from) {
  SLdrCreatureActionExternalFSM copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionExternalFSM);
