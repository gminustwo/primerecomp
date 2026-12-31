// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameControls.hpp"

SLdrGameControls::SLdrGameControls()
: x0_(CDataEnumValue::Invalid())
, x80_(false)
, x81_(false) {}

SLdrGameControls::~SLdrGameControls() {}

void SLdrGameControls::Load(SLdrGameControls& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8320156e:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xda192b76:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0x8a469e0f:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    case 0x2760999e:
      NScriptLoader::LoadStructures(to.x58_, in, context);
      break;
    case 0xa19b5619:
      to.x80_ = in.ReadBool();
      break;
    case 0xb92bbba3:
      to.x81_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameControls::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xda192b76:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0x8a469e0f:
      NScriptLoader::AddListSize< SLdrControlCommandMapping >(size, in);
      break;
    case 0x2760999e:
      NScriptLoader::AddListSize< SLdrCommandImageMapping >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGameControls::DeepCopyTo(const SLdrGameControls& from, SLdrGameControls& to) {
  to.x0_ = from.x0_;
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  NScriptLoader::DeepCopy(from.x58_, to.x58_);
  to.x80_ = from.x80_;
  to.x81_ = from.x81_;
}

SLdrGameControls SLdrGameControls::MakeCopy(const SLdrGameControls& from) {
  SLdrGameControls copy;
  DeepCopyTo(from, copy);
  return copy;
}
