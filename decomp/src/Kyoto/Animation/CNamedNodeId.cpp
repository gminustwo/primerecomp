#include "Kyoto/Animation/CNamedNodeId.hpp"

#include "Kyoto/Streams/COutputStream.hpp"

void CVarNodeId::PutTo(COutputStream& out) const { out.WriteUint32(mNode); }

CResolvableNamedNodeId::CResolvableNamedNodeId(const CStringHashedCase& name) : mName(name), mNode(0x7fffffff) {}

CResolvableNamedNodeId::~CResolvableNamedNodeId() {}

void CResolvableNamedNodeId::SolveNodeId(const CChar& chr, NAnim::EAttrSpace space) const {
  mNode = chr.GetNodeIdByName(mName, space);
}

SCharNodeInfo::SCharNodeInfo(const CStringHashedCase& name, uint node) : mName(name), mNode(node) {}

SCharNodeInfo::~SCharNodeInfo() {}
