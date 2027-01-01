#include "Collision/CCollisionMaterial.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CCollisionFilterList::CCollisionFilterList(CInputStream& in) : mValue(in.ReadUint32()) {}

void CCollisionFilterList::PutTo(COutputStream& out) const { out.WriteUint32(mValue); }
