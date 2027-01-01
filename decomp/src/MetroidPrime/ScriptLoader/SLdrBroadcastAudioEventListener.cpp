// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBroadcastAudioEventListener.hpp"

SLdrBroadcastAudioEventListener::SLdrBroadcastAudioEventListener()
: x30_()
, x98_(rstl::string_l(""))
, xb0_(true) {}

SLdrBroadcastAudioEventListener::~SLdrBroadcastAudioEventListener() {}

void SLdrBroadcastAudioEventListener::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBroadcastAudioEventListener::Load(SLdrBroadcastAudioEventListener& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb409cfc9:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x656581cc:
      to.x30_.AssignFromStream(in, context.GetArena());
      break;
    case 0xd30c4302:
      to.x98_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7e20e957:
      to.xb0_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBroadcastAudioEventListener::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb409cfc9:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    case 0x656581cc:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBroadcastAudioEventListener::DeepCopyTo(const SLdrBroadcastAudioEventListener& from, SLdrBroadcastAudioEventListener& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  NScriptLoader::DeepCopy(from.x98_, to.x98_);
  to.xb0_ = from.xb0_;
}

SLdrBroadcastAudioEventListener SLdrBroadcastAudioEventListener::MakeCopy(const SLdrBroadcastAudioEventListener& from) {
  SLdrBroadcastAudioEventListener copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBroadcastAudioEventListener);
