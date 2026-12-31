#include "Kyoto/Graphics/CRenderMesh.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CRenderMesh::CRenderMesh(ushort material, uchar vertexBuffer, uchar indexBuffer, uint firstIndex, uint indexCount,
                         TMeshFlags flags)
: mMaterial(material)
, mVertexBuffer(vertexBuffer)
, mIndexBuffer(indexBuffer)
, mFirstIndex(firstIndex)
, mIndexCount(indexCount)
, mFlags(flags) {}

CRenderMesh::CRenderMesh(CInputStream& in)
: mMaterial(in.Get< ushort >())
, mVertexBuffer(in.Get< uchar >())
, mIndexBuffer(in.Get< uchar >())
, mFirstIndex(in.Get< uint >())
, mIndexCount(in.Get< uint >())
, mFlags(in.Get< uint >()) {}

void CRenderMesh::PutTo(COutputStream& out) const {
  out.WriteUint16(mMaterial);
  out.WriteUint8(mVertexBuffer);
  out.WriteUint8(mIndexBuffer);
  out.WriteUint32(mFirstIndex);
  out.WriteUint32(mIndexCount);
  out.WriteUint32(mFlags.GetBits());
}

uint CRenderMesh::GetDynamicLightCount() const { return 1 << ((mFlags.GetBits() >> 3) & 3); }
