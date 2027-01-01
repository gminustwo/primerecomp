// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHUDMemoMP1.hpp"

SLdrHUDMemoMP1::SLdrHUDMemoMP1()
: mMessage(CObjectId::Invalid())
, mDisplayTime(3.0f)
, mDisplayType(0)
, x20_(0)
, mClearMemoWindow(true) {}

SLdrHUDMemoMP1::~SLdrHUDMemoMP1() {}

void SLdrHUDMemoMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHUDMemoMP1::Load(SLdrHUDMemoMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd786d118:
      to.mMessage = CObjectId(in);
      break;
    case 0xf429b4d0:
      to.mDisplayTime = in.ReadReal32();
      break;
    case 0x1e1f3dfd:
      to.mDisplayType = in.ReadInt32();
      break;
    case 0x56e17395:
      to.x20_ = in.ReadUint32();
      break;
    case 0xe73cc9cf:
      to.mClearMemoWindow = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHUDMemoMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHUDMemoMP1::DeepCopyTo(const SLdrHUDMemoMP1& from, SLdrHUDMemoMP1& to) {
  to.mMessage = from.mMessage;
  to.mDisplayTime = from.mDisplayTime;
  to.mDisplayType = from.mDisplayType;
  to.x20_ = from.x20_;
  to.mClearMemoWindow = from.mClearMemoWindow;
}

SLdrHUDMemoMP1 SLdrHUDMemoMP1::MakeCopy(const SLdrHUDMemoMP1& from) {
  SLdrHUDMemoMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHUDMemoMP1);
