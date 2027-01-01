// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIMatcher.hpp"

SLdrMIDIMatcher::SLdrMIDIMatcher()
: x40_(1)
, x44_(0)
, x48_(1.0f)
, x4c_(0)
, x50_(0.1f)
, x54_(0)
, x58_(0.1f)
, mSequenceRhythm(ELdrSequenceRhythm(8))
, x60_(0)
, x64_(0.1f)
, x68_(0)
, x6c_(true) {}

SLdrMIDIMatcher::~SLdrMIDIMatcher() {}

void SLdrMIDIMatcher::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDIMatcher::Load(SLdrMIDIMatcher& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b4d2584:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xd58dfee6:
      to.x40_ = in.ReadInt32();
      break;
    case 0x9484b9f1:
      to.x44_ = in.ReadUint32();
      break;
    case 0xc492c3af:
      to.x48_ = in.ReadReal32();
      break;
    case 0x68a91707:
      to.x4c_ = in.ReadUint32();
      break;
    case 0x9b6a0eb7:
      to.x50_ = in.ReadReal32();
      break;
    case 0x62bab1da:
      to.x54_ = in.ReadUint32();
      break;
    case 0x7aa6b73c:
      to.x58_ = in.ReadReal32();
      break;
    case 0x4f51e3ca:
      to.mSequenceRhythm = LdrToEnum_SequenceRhythm(in);
      break;
    case 0x8b33858e:
      to.x60_ = in.ReadUint32();
      break;
    case 0xcd209a3c:
      to.x64_ = in.ReadReal32();
      break;
    case 0x01622d53:
      to.x68_ = in.ReadUint32();
      break;
    case 0x4b36dfbf:
      to.x6c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIMatcher::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b4d2584:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMIDIMatcher::DeepCopyTo(const SLdrMIDIMatcher& from, SLdrMIDIMatcher& to) {
  to.mSpline = from.mSpline;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.mSequenceRhythm = from.mSequenceRhythm;
  to.x60_ = from.x60_;
  to.x64_ = from.x64_;
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
}

SLdrMIDIMatcher SLdrMIDIMatcher::MakeCopy(const SLdrMIDIMatcher& from) {
  SLdrMIDIMatcher copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDIMatcher);
