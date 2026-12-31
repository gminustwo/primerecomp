// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerSpawnTeleporter.hpp"

SLdrPlayerSpawnTeleporter::SLdrPlayerSpawnTeleporter()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l(""))
, x30_(0.0f)
, x34_(0.0f)
, x38_(true)
, x39_(true) {}

SLdrPlayerSpawnTeleporter::~SLdrPlayerSpawnTeleporter() {}

void SLdrPlayerSpawnTeleporter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerSpawnTeleporter::Load(SLdrPlayerSpawnTeleporter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbccd322:
      to.x8_ = CObjectId(in);
      break;
    case 0x2cac4b73:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xdda19e33:
      to.x30_ = in.ReadReal32();
      break;
    case 0x775d2dab:
      to.x34_ = in.ReadReal32();
      break;
    case 0xfc9ee991:
      to.x38_ = in.ReadBool();
      break;
    case 0x1c0f8016:
      to.x39_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerSpawnTeleporter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerSpawnTeleporter::DeepCopyTo(const SLdrPlayerSpawnTeleporter& from, SLdrPlayerSpawnTeleporter& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x39_ = from.x39_;
}

SLdrPlayerSpawnTeleporter SLdrPlayerSpawnTeleporter::MakeCopy(const SLdrPlayerSpawnTeleporter& from) {
  SLdrPlayerSpawnTeleporter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerSpawnTeleporter);
