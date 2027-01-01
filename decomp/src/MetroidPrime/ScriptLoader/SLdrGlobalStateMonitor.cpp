// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGlobalStateMonitor.hpp"

SLdrGlobalStateMonitor::SLdrGlobalStateMonitor()
: mGlobalStateMonitorType(ELdrGlobalStateMonitorType(0)) {}

SLdrGlobalStateMonitor::~SLdrGlobalStateMonitor() {}

void SLdrGlobalStateMonitor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGlobalStateMonitor::Load(SLdrGlobalStateMonitor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x15db5e71:
      to.mGlobalStateMonitorType = LdrToEnum_GlobalStateMonitorType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGlobalStateMonitor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGlobalStateMonitor::DeepCopyTo(const SLdrGlobalStateMonitor& from, SLdrGlobalStateMonitor& to) {
  to.mGlobalStateMonitorType = from.mGlobalStateMonitorType;
}

SLdrGlobalStateMonitor SLdrGlobalStateMonitor::MakeCopy(const SLdrGlobalStateMonitor& from) {
  SLdrGlobalStateMonitor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGlobalStateMonitor);
