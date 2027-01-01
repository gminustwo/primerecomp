// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionAnimSequence.hpp"

SLdrCreatureActionAnimSequence::SLdrCreatureActionAnimSequence()
: mActionAnimSet(0)
, mActionAnimationChannel(ELdrActionAnimationChannel(0)) {}

SLdrCreatureActionAnimSequence::~SLdrCreatureActionAnimSequence() {}

ETypedefInterfaceType SLdrCreatureActionAnimSequence::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x81faf6e0); }

void SLdrCreatureActionAnimSequence::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionAnimSequence::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionAnimSequence > copy = rstl::make_ncrc_ptr< SLdrCreatureActionAnimSequence >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionAnimSequence::Load(SLdrCreatureActionAnimSequence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xce1bbfb6:
      SLdrCommonActionData::Load(to.mCommonActionData, in, context);
      break;
    case 0x1b48e39b:
      NScriptLoader::LoadStructures(to.mAnimations, in, context);
      break;
    case 0x5cd47656:
      NScriptLoader::LoadTypedefs(to.mFollowUpActions, in, context);
      break;
    case 0x8cd13774:
      to.mFollowUpActionSelector = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x85eba918:
      to.mActionAnimSet = in.ReadUint32();
      break;
    case 0xa10618ff:
      to.mActionAnimationChannel = LdrToEnum_ActionAnimationChannel(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionAnimSequence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xce1bbfb6:
      size += SLdrCommonActionData::CalculateAllocatedMemorySize(in);
      break;
    case 0x1b48e39b:
      NScriptLoader::AddListSize< SLdrCreatureActionSequenceAnimation >(size, in);
      break;
    case 0x5cd47656:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x8cd13774:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionAnimSequence::DeepCopyTo(const SLdrCreatureActionAnimSequence& from, SLdrCreatureActionAnimSequence& to) {
  SLdrCommonActionData::DeepCopyTo(from.mCommonActionData, to.mCommonActionData);
  NScriptLoader::DeepCopy(from.mAnimations, to.mAnimations);
  NScriptLoader::DeepCopy(from.mFollowUpActions, to.mFollowUpActions);
  NScriptLoader::DeepCopy(from.mFollowUpActionSelector, to.mFollowUpActionSelector);
  to.mActionAnimSet = from.mActionAnimSet;
  to.mActionAnimationChannel = from.mActionAnimationChannel;
}

SLdrCreatureActionAnimSequence SLdrCreatureActionAnimSequence::MakeCopy(const SLdrCreatureActionAnimSequence& from) {
  SLdrCreatureActionAnimSequence copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionAnimSequence);
