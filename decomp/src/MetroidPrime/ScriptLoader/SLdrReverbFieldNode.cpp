// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrReverbFieldNode.hpp"

SLdrReverbFieldNode::SLdrReverbFieldNode()
: x2a0_(true) {}

SLdrReverbFieldNode::~SLdrReverbFieldNode() {}

void SLdrReverbFieldNode::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrReverbFieldNode::Load(SLdrReverbFieldNode& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3615a67f:
      SLdrReverbI3DL2Settings::Load(to.mReverbI3DL2Settings, in, context);
      break;
    case 0x897ef2fe:
      to.x2a0_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrReverbFieldNode::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3615a67f:
      size += SLdrReverbI3DL2Settings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrReverbFieldNode::DeepCopyTo(const SLdrReverbFieldNode& from, SLdrReverbFieldNode& to) {
  SLdrReverbI3DL2Settings::DeepCopyTo(from.mReverbI3DL2Settings, to.mReverbI3DL2Settings);
  to.x2a0_ = from.x2a0_;
}

SLdrReverbFieldNode SLdrReverbFieldNode::MakeCopy(const SLdrReverbFieldNode& from) {
  SLdrReverbFieldNode copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrReverbFieldNode);
