// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionControl_TranslateViaSpline.hpp"

SLdrScriptedMotionControl_TranslateViaSpline::SLdrScriptedMotionControl_TranslateViaSpline() {}

SLdrScriptedMotionControl_TranslateViaSpline::~SLdrScriptedMotionControl_TranslateViaSpline() {}

ETypedefInterfaceType SLdrScriptedMotionControl_TranslateViaSpline::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x7f4f6e1e); }

void SLdrScriptedMotionControl_TranslateViaSpline::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionControl_TranslateViaSpline::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionControl_TranslateViaSpline > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionControl_TranslateViaSpline >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionControl_TranslateViaSpline::Load(SLdrScriptedMotionControl_TranslateViaSpline& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0a64d00c:
      SLdrScriptedMotionCommonDefiniteData::Load(to.mScriptedMotionCommonDefiniteData, in, context);
      break;
    case 0xa149dcf8:
      SLdrScriptedMotionCoordinateSpaceBundle::Load(to.mScriptedMotionCoordinateSpaceBundle, in, context);
      break;
    case 0xfc1a9b93:
      to.mXSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x6f9c2a55:
      to.mYSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x81562eaf:
      to.mZSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionControl_TranslateViaSpline::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0a64d00c:
      size += SLdrScriptedMotionCommonDefiniteData::CalculateAllocatedMemorySize(in);
      break;
    case 0xa149dcf8:
      size += SLdrScriptedMotionCoordinateSpaceBundle::CalculateAllocatedMemorySize(in);
      break;
    case 0xfc1a9b93:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x6f9c2a55:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x81562eaf:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionControl_TranslateViaSpline::DeepCopyTo(const SLdrScriptedMotionControl_TranslateViaSpline& from, SLdrScriptedMotionControl_TranslateViaSpline& to) {
  SLdrScriptedMotionCommonDefiniteData::DeepCopyTo(from.mScriptedMotionCommonDefiniteData, to.mScriptedMotionCommonDefiniteData);
  SLdrScriptedMotionCoordinateSpaceBundle::DeepCopyTo(from.mScriptedMotionCoordinateSpaceBundle, to.mScriptedMotionCoordinateSpaceBundle);
  to.mXSpline = from.mXSpline;
  to.mYSpline = from.mYSpline;
  to.mZSpline = from.mZSpline;
}

SLdrScriptedMotionControl_TranslateViaSpline SLdrScriptedMotionControl_TranslateViaSpline::MakeCopy(const SLdrScriptedMotionControl_TranslateViaSpline& from) {
  SLdrScriptedMotionControl_TranslateViaSpline copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionControl_TranslateViaSpline);
