#include "Collision/CIndexedTriangle.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

CIndexedTriangle::CIndexedTriangle(CInputStream& in)
: mVertexA(in.ReadInt32())
, mVertexB(in.ReadInt32())
, mVertexC(in.ReadInt32())
, mMaterialIndex(in.ReadInt16())
, xe_(in.ReadInt16()) {}

CIndexedTriangle::CIndexedTriangle(int a, int b, int c, short material, short e)
: mVertexA(a), mVertexB(b), mVertexC(c), mMaterialIndex(material), xe_(e) {}

CIndexedTriangle& CIndexedTriangle::FlipTriangleWindingOrder() {
  const int b = mVertexB;
  mVertexB = mVertexC;
  mVertexC = b;
  return *this;
}
