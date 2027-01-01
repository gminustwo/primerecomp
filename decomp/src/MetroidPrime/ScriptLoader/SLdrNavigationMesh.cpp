// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationMesh.hpp"

SLdrNavigationMesh::SLdrNavigationMesh()
: x8_(CObjectId::Invalid())
, x18_(false) {}

SLdrNavigationMesh::~SLdrNavigationMesh() {}

void SLdrNavigationMesh::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationMesh::Load(SLdrNavigationMesh& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe4cb587e:
      to.x8_ = CObjectId(in);
      break;
    case 0xa2e3558f:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationMesh::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrNavigationMesh::DeepCopyTo(const SLdrNavigationMesh& from, SLdrNavigationMesh& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
}

SLdrNavigationMesh SLdrNavigationMesh::MakeCopy(const SLdrNavigationMesh& from) {
  SLdrNavigationMesh copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationMesh);
