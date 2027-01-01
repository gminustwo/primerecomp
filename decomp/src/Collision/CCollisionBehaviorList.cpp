#include "Collision/CCollisionMaterial.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CCollisionBehaviorList::CCollisionBehaviorList(CInputStream& in) : mValue(in.ReadUint32()) {}

void CCollisionBehaviorList::PutTo(COutputStream& out) const { out.WriteUint32(mValue); }
