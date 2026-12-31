#include "MetroidPrime/SConnection.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/ScriptLoader/NConnectionLoader.hpp"

rstl::memory_description SConnection::ComputeSizeFromStream(rstl::memory_description size, CInputStream& in) {
  size += rstl::memory_description::of< SConnection >();
  in.SkipAhead(0x1a);
  size += NScriptLoader::SizeofAllocationsForEventCriteriaSLdrFromStream(in);
  size += NScriptLoader::SizeofAllocationsForActionPayloadSLdrFromStream(in);
  in.SkipAhead(0x13);
  return size;
}

rstl::memory_description SScriptLink::ComputeSizeFromStream(rstl::memory_description size, CInputStream& in) {
  size += rstl::memory_description::of< SScriptLink >();
  in.SkipAhead(0x14);
  size += NScriptLoader::SizeofAllocationsForLinkDataSLdrFromStream(in);
  in.SkipAhead(0x12);
  return size;
}

SConnectionRange::const_iterator SConnectionRange::begin() const {
  const SConnection* it = mConnections->begin();
  const SConnection* const last = mConnections->end();
  if (!(mEvent == NScriptMsg::skNoEvent)) {
    while (it != last && !(it->mEvent == mEvent)) {
      ++it;
    }
  }
  return const_iterator{this, it};
}

SConnectionRange::const_iterator SConnectionRange::end() const { return const_iterator{this, mConnections->end()}; }

bool operator==(const SConnectionRange::const_iterator& a, const SConnectionRange::const_iterator& b) {
  return a.mCurrent == b.mCurrent;
}

bool operator!=(const SConnectionRange::const_iterator& a, const SConnectionRange::const_iterator& b) {
  return a.mCurrent != b.mCurrent;
}
