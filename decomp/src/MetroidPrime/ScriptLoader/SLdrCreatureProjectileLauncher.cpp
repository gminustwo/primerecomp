// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureProjectileLauncher.hpp"

SLdrCreatureProjectileLauncher::SLdrCreatureProjectileLauncher()
: mProjectileLauncherTargetInaccuracy(ELdrProjectileLauncherTargetInaccuracy(0))
, x8c_(1.0f)
, x90_(4.0f)
, x94_(0.5f)
, x98_(false)
, x99_(false) {}

SLdrCreatureProjectileLauncher::~SLdrCreatureProjectileLauncher() {}

void SLdrCreatureProjectileLauncher::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureProjectileLauncher::Load(SLdrCreatureProjectileLauncher& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xccb4659d:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x01ee3649:
      to.x18_.AssignFromStream(in, context.GetArena());
      break;
    case 0xb2c8e316:
      to.x50_.AssignFromStream(in, context.GetArena());
      break;
    case 0xaa21b9fe:
      to.mProjectileLauncherTargetInaccuracy = LdrToEnum_ProjectileLauncherTargetInaccuracy(in);
      break;
    case 0x640bc7c3:
      to.x8c_ = in.ReadReal32();
      break;
    case 0xaf877676:
      to.x90_ = in.ReadReal32();
      break;
    case 0xdf860690:
      to.x94_ = in.ReadReal32();
      break;
    case 0x6bab6ff2:
      to.x98_ = in.ReadBool();
      break;
    case 0x565c0564:
      to.x99_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureProjectileLauncher::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xccb4659d:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x01ee3649:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xb2c8e316:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureProjectileLauncher::DeepCopyTo(const SLdrCreatureProjectileLauncher& from, SLdrCreatureProjectileLauncher& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x50_ = from.x50_;
  to.mProjectileLauncherTargetInaccuracy = from.mProjectileLauncherTargetInaccuracy;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.x98_ = from.x98_;
  to.x99_ = from.x99_;
}

SLdrCreatureProjectileLauncher SLdrCreatureProjectileLauncher::MakeCopy(const SLdrCreatureProjectileLauncher& from) {
  SLdrCreatureProjectileLauncher copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureProjectileLauncher);
