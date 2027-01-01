// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileLauncherTargetInaccuracyPayload.hpp"

SLdrProjectileLauncherTargetInaccuracyPayload::SLdrProjectileLauncherTargetInaccuracyPayload()
: mProjectileLauncherTargetInaccuracy(ELdrProjectileLauncherTargetInaccuracy(0)) {}

SLdrProjectileLauncherTargetInaccuracyPayload::~SLdrProjectileLauncherTargetInaccuracyPayload() {}

ETypedefInterfaceType SLdrProjectileLauncherTargetInaccuracyPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x29e905e5); }

void SLdrProjectileLauncherTargetInaccuracyPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileLauncherTargetInaccuracyPayload::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileLauncherTargetInaccuracyPayload > copy = rstl::make_ncrc_ptr< SLdrProjectileLauncherTargetInaccuracyPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileLauncherTargetInaccuracyPayload::Load(SLdrProjectileLauncherTargetInaccuracyPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1d7cbfb5:
      to.mProjectileLauncherTargetInaccuracy = LdrToEnum_ProjectileLauncherTargetInaccuracy(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileLauncherTargetInaccuracyPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectileLauncherTargetInaccuracyPayload::DeepCopyTo(const SLdrProjectileLauncherTargetInaccuracyPayload& from, SLdrProjectileLauncherTargetInaccuracyPayload& to) {
  to.mProjectileLauncherTargetInaccuracy = from.mProjectileLauncherTargetInaccuracy;
}

SLdrProjectileLauncherTargetInaccuracyPayload SLdrProjectileLauncherTargetInaccuracyPayload::MakeCopy(const SLdrProjectileLauncherTargetInaccuracyPayload& from) {
  SLdrProjectileLauncherTargetInaccuracyPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileLauncherTargetInaccuracyPayload);
