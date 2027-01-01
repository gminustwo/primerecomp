// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSound.hpp"

SLdrSound::SLdrSound()
: x8_(CObjectId::Invalid())
, x28_(CVector3f(0.0f, 0.0f, 0.0f))
, x34_(CVector3f(0.0f, 0.0f, 0.0f))
, x40_(1.0f)
, x44_(0.0f)
, x48_(0.0f)
, x4c_(0)
, x50_(1.0f)
, x54_(0.0f)
, x58_(0)
, x5c_(0)
, x60_(0)
, x64_(0.0f)
, x68_(3.6e+02f)
, x6c_(0.0f)
, x70_(5e+01f)
, x74_(0)
, x78_(0)
, x7c_(ELdrBooleanOverride(0))
, x80_(ELdrBooleanOverride(0))
, mSequenceRhythm(ELdrSequenceRhythm(4))
, x88_(1)
, x8c_(0)
, x90_(false)
, x91_(false)
, x92_(false)
, x93_(false)
, x94_(false)
, x95_(true)
, x96_(false)
, x97_(false)
, x98_(false)
, x99_(false)
, x9a_(false)
, x9b_(false)
, x9c_(false)
, x9d_(false)
, x9e_(false) {}

SLdrSound::~SLdrSound() {}

void SLdrSound::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSound::Load(SLdrSound& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd7b241b2:
      to.x8_ = CObjectId(in);
      break;
    case 0x362121c3:
      SLdrSoundRoutingSettings::Load(to.mSoundRoutingSettings, in, context);
      break;
    case 0x1de4fdf8:
      to.x28_ = CVector3f(in);
      break;
    case 0xb033a04d:
      to.x34_ = CVector3f(in);
      break;
    case 0x5dc7081f:
      to.x40_ = in.ReadReal32();
      break;
    case 0x2e87d6b5:
      to.x44_ = in.ReadReal32();
      break;
    case 0x0b9ad3f2:
      to.x48_ = in.ReadReal32();
      break;
    case 0x43095078:
      to.x4c_ = in.ReadUint32();
      break;
    case 0x23b7522b:
      to.x50_ = in.ReadReal32();
      break;
    case 0x0a53bea7:
      to.x54_ = in.ReadReal32();
      break;
    case 0xad74fffa:
      to.x58_ = in.ReadUint32();
      break;
    case 0x163f8e09:
      to.x5c_ = in.ReadUint32();
      break;
    case 0xb2b2a775:
      to.x60_ = in.ReadUint32();
      break;
    case 0x86505ddb:
      to.x64_ = in.ReadReal32();
      break;
    case 0xcfb4af60:
      to.x68_ = in.ReadReal32();
      break;
    case 0x16fc82fa:
      to.x6c_ = in.ReadReal32();
      break;
    case 0xcdd286cb:
      to.x70_ = in.ReadReal32();
      break;
    case 0xb9a442db:
      to.x74_ = in.ReadUint32();
      break;
    case 0x6d965207:
      to.x78_ = in.ReadUint32();
      break;
    case 0x7614e425:
      to.x7c_ = LdrToEnum_BooleanOverride(in);
      break;
    case 0xf209c8d4:
      to.x80_ = LdrToEnum_BooleanOverride(in);
      break;
    case 0x22f4d41c:
      to.mSequenceRhythm = LdrToEnum_SequenceRhythm(in);
      break;
    case 0x05e380f5:
      to.x88_ = in.ReadInt32();
      break;
    case 0x0b8d2843:
      to.x8c_ = in.ReadUint32();
      break;
    case 0x8c435e31:
      to.x90_ = in.ReadBool();
      break;
    case 0xc4d943b4:
      to.x91_ = in.ReadBool();
      break;
    case 0x70e169e4:
      to.x92_ = in.ReadBool();
      break;
    case 0x0d0c5102:
      to.x93_ = in.ReadBool();
      break;
    case 0x57fa18fb:
      to.x94_ = in.ReadBool();
      break;
    case 0x36623ed9:
      to.x95_ = in.ReadBool();
      break;
    case 0x0195ee0b:
      to.x96_ = in.ReadBool();
      break;
    case 0xabe04fcf:
      to.x97_ = in.ReadBool();
      break;
    case 0x97a8c9a0:
      to.x98_ = in.ReadBool();
      break;
    case 0x30e11fe0:
      to.x99_ = in.ReadBool();
      break;
    case 0x31cae15b:
      to.x9a_ = in.ReadBool();
      break;
    case 0x1bace1b0:
      to.x9b_ = in.ReadBool();
      break;
    case 0xe8d9a871:
      to.x9c_ = in.ReadBool();
      break;
    case 0x5add1e1f:
      to.x9d_ = in.ReadBool();
      break;
    case 0xbafc8051:
      to.x9e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSound::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x362121c3:
      size += SLdrSoundRoutingSettings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSound::DeepCopyTo(const SLdrSound& from, SLdrSound& to) {
  to.x8_ = from.x8_;
  SLdrSoundRoutingSettings::DeepCopyTo(from.mSoundRoutingSettings, to.mSoundRoutingSettings);
  to.x28_ = from.x28_;
  to.x34_ = from.x34_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x64_ = from.x64_;
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
  to.x70_ = from.x70_;
  to.x74_ = from.x74_;
  to.x78_ = from.x78_;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.mSequenceRhythm = from.mSequenceRhythm;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x91_ = from.x91_;
  to.x92_ = from.x92_;
  to.x93_ = from.x93_;
  to.x94_ = from.x94_;
  to.x95_ = from.x95_;
  to.x96_ = from.x96_;
  to.x97_ = from.x97_;
  to.x98_ = from.x98_;
  to.x99_ = from.x99_;
  to.x9a_ = from.x9a_;
  to.x9b_ = from.x9b_;
  to.x9c_ = from.x9c_;
  to.x9d_ = from.x9d_;
  to.x9e_ = from.x9e_;
}

SLdrSound SLdrSound::MakeCopy(const SLdrSound& from) {
  SLdrSound copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSound);
