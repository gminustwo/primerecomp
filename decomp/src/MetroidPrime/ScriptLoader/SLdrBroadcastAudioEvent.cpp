// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBroadcastAudioEvent.hpp"

SLdrBroadcastAudioEvent::SLdrBroadcastAudioEvent()
: x8_(CObjectId::Invalid())
, x40_(false)
, x41_(false)
, x42_(false) {}

SLdrBroadcastAudioEvent::~SLdrBroadcastAudioEvent() {}

void SLdrBroadcastAudioEvent::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBroadcastAudioEvent::Load(SLdrBroadcastAudioEvent& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3c2fc7ee:
      to.x8_ = CObjectId(in);
      break;
    case 0xa3756b6b:
      NScriptLoader::LoadTypedefs(to.x18_, in, context);
      break;
    case 0xb4db7369:
      to.x40_ = in.ReadBool();
      break;
    case 0x983171da:
      to.x41_ = in.ReadBool();
      break;
    case 0x59f0c06e:
      to.x42_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBroadcastAudioEvent::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa3756b6b:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBroadcastAudioEvent::DeepCopyTo(const SLdrBroadcastAudioEvent& from, SLdrBroadcastAudioEvent& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
  to.x42_ = from.x42_;
}

SLdrBroadcastAudioEvent SLdrBroadcastAudioEvent::MakeCopy(const SLdrBroadcastAudioEvent& from) {
  SLdrBroadcastAudioEvent copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBroadcastAudioEvent);
