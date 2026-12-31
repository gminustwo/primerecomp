#include "Kyoto/Audio/CAudioSoundEffectEvent.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

CAudioSoundEffectEvent::CAudioSoundEffectEvent(CInputStream& in, const CObjectId&)
: mId(in), mValue(in.ReadUint32()) {
  in.SkipAhead(ulong(long(in.ReadInt32())));
}

CAudioSoundEffectEvent::CAudioSoundEffectEvent(const CObjectId& id, uint value, const CObjectId&)
: mId(id), mValue(value) {}
