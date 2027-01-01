// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriverSettings.hpp"

SLdrAudioBusDriverSettings::SLdrAudioBusDriverSettings()
: x0_(CObjectId::Invalid())
, xa8_(rstl::string_l(""))
, x1a0_(rstl::string_l(""))
, x1f0_(0.0f)
, x1f4_(0.0f)
, mAudioBusSettingsApplyMode(ELdrAudioBusSettingsApplyMode(0))
, x1fc_(50)
, mAudioBusParameterType(ELdrAudioBusParameterType(0))
, mAudioBusDriverPolicy(ELdrAudioBusDriverPolicy(1))
, x208_(false)
, x209_(false)
, x20a_(false) {}

SLdrAudioBusDriverSettings::~SLdrAudioBusDriverSettings() {}

void SLdrAudioBusDriverSettings::Load(SLdrAudioBusDriverSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5df75370:
      to.x0_ = CObjectId(in);
      break;
    case 0x48e21e84:
      NScriptLoader::LoadValues(to.x10_, in, context);
      break;
    case 0xdb159f55:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x60f33c33:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0x3e0c1e4d:
      to.xa8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3d1ded83:
      to.xc0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x9da2b769:
      to.xf8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x4943b49d:
      to.x130_.AssignFromStream(in, context.GetArena());
      break;
    case 0x07689828:
      to.x168_.AssignFromStream(in, context.GetArena());
      break;
    case 0x5caef3ae:
      to.x1a0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x9520cd9b:
      to.x1b8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x9169fa59:
      to.x1f0_ = in.ReadReal32();
      break;
    case 0x3f621256:
      to.x1f4_ = in.ReadReal32();
      break;
    case 0x4ba84300:
      to.mAudioBusSettingsApplyMode = LdrToEnum_AudioBusSettingsApplyMode(in);
      break;
    case 0xc015c373:
      to.x1fc_ = in.ReadInt32();
      break;
    case 0xbbe0d9fa:
      to.mAudioBusParameterType = LdrToEnum_AudioBusParameterType(in);
      break;
    case 0x507fd0ea:
      to.mAudioBusDriverPolicy = LdrToEnum_AudioBusDriverPolicy(in);
      break;
    case 0x65054bc4:
      to.x208_ = in.ReadBool();
      break;
    case 0xd7f40191:
      to.x209_ = in.ReadBool();
      break;
    case 0x3c839a70:
      to.x20a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusDriverSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x48e21e84:
      NScriptLoader::AddValuesSize< uchar >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0xdb159f55:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x60f33c33:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x3d1ded83:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x9da2b769:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x4943b49d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x07689828:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x9520cd9b:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioBusDriverSettings::DeepCopyTo(const SLdrAudioBusDriverSettings& from, SLdrAudioBusDriverSettings& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x38_ = from.x38_;
  to.x70_ = from.x70_;
  NScriptLoader::DeepCopy(from.xa8_, to.xa8_);
  to.xc0_ = from.xc0_;
  to.xf8_ = from.xf8_;
  to.x130_ = from.x130_;
  to.x168_ = from.x168_;
  NScriptLoader::DeepCopy(from.x1a0_, to.x1a0_);
  to.x1b8_ = from.x1b8_;
  to.x1f0_ = from.x1f0_;
  to.x1f4_ = from.x1f4_;
  to.mAudioBusSettingsApplyMode = from.mAudioBusSettingsApplyMode;
  to.x1fc_ = from.x1fc_;
  to.mAudioBusParameterType = from.mAudioBusParameterType;
  to.mAudioBusDriverPolicy = from.mAudioBusDriverPolicy;
  to.x208_ = from.x208_;
  to.x209_ = from.x209_;
  to.x20a_ = from.x20a_;
}

SLdrAudioBusDriverSettings SLdrAudioBusDriverSettings::MakeCopy(const SLdrAudioBusDriverSettings& from) {
  SLdrAudioBusDriverSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
