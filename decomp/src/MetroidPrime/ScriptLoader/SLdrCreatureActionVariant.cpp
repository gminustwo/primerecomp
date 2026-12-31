// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionVariant.hpp"

SLdrCreatureActionVariant::SLdrCreatureActionVariant() {}

SLdrCreatureActionVariant::~SLdrCreatureActionVariant() {}

ETypedefInterfaceType SLdrCreatureActionVariant::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x3ff09494); }

void SLdrCreatureActionVariant::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionVariant::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionVariant > copy = rstl::make_ncrc_ptr< SLdrCreatureActionVariant >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionVariant::Load(SLdrCreatureActionVariant& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x13325727:
      SLdrCommonActionData::Load(to.mCommonActionData, in, context);
      break;
    case 0xc654f158:
      NScriptLoader::LoadTypedefs(to.mActions, in, context);
      break;
    case 0x00de967b:
      to.mSelector = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionVariant::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x13325727:
      size += SLdrCommonActionData::CalculateAllocatedMemorySize(in);
      break;
    case 0xc654f158:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x00de967b:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionVariant::DeepCopyTo(const SLdrCreatureActionVariant& from, SLdrCreatureActionVariant& to) {
  SLdrCommonActionData::DeepCopyTo(from.mCommonActionData, to.mCommonActionData);
  NScriptLoader::DeepCopy(from.mActions, to.mActions);
  NScriptLoader::DeepCopy(from.mSelector, to.mSelector);
}

SLdrCreatureActionVariant SLdrCreatureActionVariant::MakeCopy(const SLdrCreatureActionVariant& from) {
  SLdrCreatureActionVariant copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionVariant);
