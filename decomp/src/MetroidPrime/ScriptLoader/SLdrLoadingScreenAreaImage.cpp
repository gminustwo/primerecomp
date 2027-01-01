// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLoadingScreenAreaImage.hpp"

SLdrLoadingScreenAreaImage::SLdrLoadingScreenAreaImage()
: mArea(CObjectId::Invalid())
, mImage(CObjectId::Invalid()) {}

SLdrLoadingScreenAreaImage::~SLdrLoadingScreenAreaImage() {}

void SLdrLoadingScreenAreaImage::Load(SLdrLoadingScreenAreaImage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5f9a720b:
      to.mArea = CObjectId(in);
      break;
    case 0xc5e01984:
      to.mImage = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLoadingScreenAreaImage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLoadingScreenAreaImage::DeepCopyTo(const SLdrLoadingScreenAreaImage& from, SLdrLoadingScreenAreaImage& to) {
  to.mArea = from.mArea;
  to.mImage = from.mImage;
}

SLdrLoadingScreenAreaImage SLdrLoadingScreenAreaImage::MakeCopy(const SLdrLoadingScreenAreaImage& from) {
  SLdrLoadingScreenAreaImage copy;
  DeepCopyTo(from, copy);
  return copy;
}
