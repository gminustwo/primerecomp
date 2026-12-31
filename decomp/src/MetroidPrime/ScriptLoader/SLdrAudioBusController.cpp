// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusController.hpp"

SLdrAudioBusController::SLdrAudioBusController()
: x8_(CObjectId::Invalid())
, x40_(rstl::string_l(""))
, x58_(rstl::string_l(""))
, mAudioBusSettingsApplyMode(ELdrAudioBusSettingsApplyMode(0))
, x74_(0.2f)
, x78_(0.2f)
, x7c_(50)
, x80_(0.0f)
, x84_(-1)
, x88_(0)
, x8c_(0)
, x90_(false)
, x91_(false)
, x92_(false)
, x93_(false)
, x94_(false)
, x95_(false) {}

SLdrAudioBusController::~SLdrAudioBusController() {}

void SLdrAudioBusController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioBusController::Load(SLdrAudioBusController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbc3a88b:
      to.x8_ = CObjectId(in);
      break;
    case 0x79ae3474:
      NScriptLoader::LoadValues(to.x18_, in, context);
      break;
    case 0xa48c2a5a:
      to.x40_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x8087f769:
      to.x58_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x798b5308:
      to.mAudioBusSettingsApplyMode = LdrToEnum_AudioBusSettingsApplyMode(in);
      break;
    case 0xe8ddbdee:
      to.x74_ = in.ReadReal32();
      break;
    case 0x0901ee84:
      to.x78_ = in.ReadReal32();
      break;
    case 0xe26a9727:
      to.x7c_ = in.ReadInt32();
      break;
    case 0xa37ea8df:
      to.x80_ = in.ReadReal32();
      break;
    case 0x728858c4:
      to.x84_ = in.ReadInt32();
      break;
    case 0xf746a6f5:
      to.x88_ = in.ReadUint32();
      break;
    case 0x5480135e:
      to.x8c_ = in.ReadInt32();
      break;
    case 0x86a30415:
      to.x90_ = in.ReadBool();
      break;
    case 0x0dca7173:
      to.x91_ = in.ReadBool();
      break;
    case 0x7630aa60:
      to.x92_ = in.ReadBool();
      break;
    case 0x844fb9d7:
      to.x93_ = in.ReadBool();
      break;
    case 0x8137979b:
      to.x94_ = in.ReadBool();
      break;
    case 0x6d24e41f:
      to.x95_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79ae3474:
      NScriptLoader::AddValuesSize< uchar >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioBusController::DeepCopyTo(const SLdrAudioBusController& from, SLdrAudioBusController& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  NScriptLoader::DeepCopy(from.x40_, to.x40_);
  NScriptLoader::DeepCopy(from.x58_, to.x58_);
  to.mAudioBusSettingsApplyMode = from.mAudioBusSettingsApplyMode;
  to.x74_ = from.x74_;
  to.x78_ = from.x78_;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x91_ = from.x91_;
  to.x92_ = from.x92_;
  to.x93_ = from.x93_;
  to.x94_ = from.x94_;
  to.x95_ = from.x95_;
}

SLdrAudioBusController SLdrAudioBusController::MakeCopy(const SLdrAudioBusController& from) {
  SLdrAudioBusController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioBusController);
