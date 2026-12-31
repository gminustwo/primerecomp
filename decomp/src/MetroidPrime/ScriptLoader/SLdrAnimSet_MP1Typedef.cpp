// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"

SLdrAnimSet_MP1Typedef::SLdrAnimSet_MP1Typedef()
: mACSFile(CObjectId::Invalid())
, mCharacter(rstl::string_l(""))
, mDefaultAnim(rstl::string_l("")) {}

SLdrAnimSet_MP1Typedef::~SLdrAnimSet_MP1Typedef() {}

void SLdrAnimSet_MP1Typedef::Load(SLdrAnimSet_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa589d885:
      to.mACSFile = CObjectId(in);
      break;
    case 0xd6f0c0f0:
      to.mCharacter = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x87c03a01:
      to.mDefaultAnim = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimSet_MP1Typedef::DeepCopyTo(const SLdrAnimSet_MP1Typedef& from, SLdrAnimSet_MP1Typedef& to) {
  to.mACSFile = from.mACSFile;
  NScriptLoader::DeepCopy(from.mCharacter, to.mCharacter);
  to.mDefaultAnim = from.mDefaultAnim;
}

SLdrAnimSet_MP1Typedef SLdrAnimSet_MP1Typedef::MakeCopy(const SLdrAnimSet_MP1Typedef& from) {
  SLdrAnimSet_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
