// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingNode.hpp"

SLdrControlCommandMappingNode::SLdrControlCommandMappingNode()
: x8_(CDataEnumValue::Invalid()) {}

SLdrControlCommandMappingNode::~SLdrControlCommandMappingNode() {}

void SLdrControlCommandMappingNode::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingNode::Load(SLdrControlCommandMappingNode& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf0fc4be4:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingNode::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingNode::DeepCopyTo(const SLdrControlCommandMappingNode& from, SLdrControlCommandMappingNode& to) {
  to.x8_ = from.x8_;
}

SLdrControlCommandMappingNode SLdrControlCommandMappingNode::MakeCopy(const SLdrControlCommandMappingNode& from) {
  SLdrControlCommandMappingNode copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingNode);
