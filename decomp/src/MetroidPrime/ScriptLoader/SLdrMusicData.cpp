// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMusicData.hpp"

SLdrMusicData::SLdrMusicData()
: x178_(CObjectId::Invalid()) {}

SLdrMusicData::~SLdrMusicData() {}

void SLdrMusicData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMusicData::Load(SLdrMusicData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2eb95c57:
      SLdrMusicDataTracks::Load(to.mMusicDataTracks, in, context);
      break;
    case 0xcbc2ca0c:
      NScriptLoader::LoadStructures(to.x150_, in, context);
      break;
    case 0x16d77261:
      to.x178_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMusicData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2eb95c57:
      size += SLdrMusicDataTracks::CalculateAllocatedMemorySize(in);
      break;
    case 0xcbc2ca0c:
      NScriptLoader::AddListSize< SLdrMixStateData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMusicData::DeepCopyTo(const SLdrMusicData& from, SLdrMusicData& to) {
  SLdrMusicDataTracks::DeepCopyTo(from.mMusicDataTracks, to.mMusicDataTracks);
  NScriptLoader::DeepCopy(from.x150_, to.x150_);
  to.x178_ = from.x178_;
}

SLdrMusicData SLdrMusicData::MakeCopy(const SLdrMusicData& from) {
  SLdrMusicData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMusicData);
