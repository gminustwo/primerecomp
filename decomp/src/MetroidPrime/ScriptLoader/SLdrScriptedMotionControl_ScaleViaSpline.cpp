// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionControl_ScaleViaSpline.hpp"

SLdrScriptedMotionControl_ScaleViaSpline::SLdrScriptedMotionControl_ScaleViaSpline()
: mUniform(true) {}

SLdrScriptedMotionControl_ScaleViaSpline::~SLdrScriptedMotionControl_ScaleViaSpline() {}

ETypedefInterfaceType SLdrScriptedMotionControl_ScaleViaSpline::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x87a0ea3c); }

void SLdrScriptedMotionControl_ScaleViaSpline::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionControl_ScaleViaSpline::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionControl_ScaleViaSpline > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionControl_ScaleViaSpline >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionControl_ScaleViaSpline::Load(SLdrScriptedMotionControl_ScaleViaSpline& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x26deeeb2:
      SLdrScriptedMotionCommonDefiniteData::Load(to.mScriptedMotionCommonDefiniteData, in, context);
      break;
    case 0xe2160383:
      to.mUniformSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x86733c7a:
      SLdrScriptedMotionCoordinateSpaceBundle::Load(to.mScriptedMotionCoordinateSpaceBundle, in, context);
      break;
    case 0x90091033:
      to.mXSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x7d0303c8:
      to.mYSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x28d1f9cb:
      to.mZSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x4af3f287:
      to.mUniform = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionControl_ScaleViaSpline::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x26deeeb2:
      size += SLdrScriptedMotionCommonDefiniteData::CalculateAllocatedMemorySize(in);
      break;
    case 0xe2160383:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x86733c7a:
      size += SLdrScriptedMotionCoordinateSpaceBundle::CalculateAllocatedMemorySize(in);
      break;
    case 0x90091033:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x7d0303c8:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x28d1f9cb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionControl_ScaleViaSpline::DeepCopyTo(const SLdrScriptedMotionControl_ScaleViaSpline& from, SLdrScriptedMotionControl_ScaleViaSpline& to) {
  SLdrScriptedMotionCommonDefiniteData::DeepCopyTo(from.mScriptedMotionCommonDefiniteData, to.mScriptedMotionCommonDefiniteData);
  to.mUniformSpline = from.mUniformSpline;
  SLdrScriptedMotionCoordinateSpaceBundle::DeepCopyTo(from.mScriptedMotionCoordinateSpaceBundle, to.mScriptedMotionCoordinateSpaceBundle);
  to.mXSpline = from.mXSpline;
  to.mYSpline = from.mYSpline;
  to.mZSpline = from.mZSpline;
  to.mUniform = from.mUniform;
}

SLdrScriptedMotionControl_ScaleViaSpline SLdrScriptedMotionControl_ScaleViaSpline::MakeCopy(const SLdrScriptedMotionControl_ScaleViaSpline& from) {
  SLdrScriptedMotionControl_ScaleViaSpline copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionControl_ScaleViaSpline);
