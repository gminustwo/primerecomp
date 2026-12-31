// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSurfaceInputBehaviorData.hpp"

SLdrSurfaceInputBehaviorData::SLdrSurfaceInputBehaviorData()
: mSurfaceInputBehaviorType(ELdrSurfaceInputBehaviorType(0)) {}

SLdrSurfaceInputBehaviorData::~SLdrSurfaceInputBehaviorData() {}

ETypedefInterfaceType SLdrSurfaceInputBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf5828b90); }

void SLdrSurfaceInputBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSurfaceInputBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrSurfaceInputBehaviorData > copy = rstl::make_ncrc_ptr< SLdrSurfaceInputBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSurfaceInputBehaviorData::Load(SLdrSurfaceInputBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b095330:
      to.mHorizontalInput = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x42fc0ec7:
      to.mHorizontalSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xac41151c:
      to.mVerticalInput = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x80ee3e38:
      to.mVerticalSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x52d0922a:
      to.mSurfaceInputBehaviorType = LdrToEnum_SurfaceInputBehaviorType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSurfaceInputBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b095330:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x42fc0ec7:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xac41151c:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x80ee3e38:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSurfaceInputBehaviorData::DeepCopyTo(const SLdrSurfaceInputBehaviorData& from, SLdrSurfaceInputBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mHorizontalInput, to.mHorizontalInput);
  to.mHorizontalSpline = from.mHorizontalSpline;
  NScriptLoader::DeepCopy(from.mVerticalInput, to.mVerticalInput);
  to.mVerticalSpline = from.mVerticalSpline;
  to.mSurfaceInputBehaviorType = from.mSurfaceInputBehaviorType;
}

SLdrSurfaceInputBehaviorData SLdrSurfaceInputBehaviorData::MakeCopy(const SLdrSurfaceInputBehaviorData& from) {
  SLdrSurfaceInputBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSurfaceInputBehaviorData);
