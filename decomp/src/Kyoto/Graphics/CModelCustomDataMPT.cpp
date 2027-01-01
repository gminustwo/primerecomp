#include "Kyoto/Graphics/CModelCustomDataMPT.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

static rstl::single_ptr< IModelCustomData > LoadCustomData(CInputStream& in, void* context) {
  return rstl::single_ptr< IModelCustomData >(NEW CModelCustomDataMPT(in));
}

CModelCustomDataMPT::CModelCustomDataMPT(const rstl::vector< STriangleMetaDataMPT >& triangles)
: mMagic('M', 'C', 'D', 'M')
, mFlags(kF_SurfaceMetaData)
, mSurfaceMetaData(rstl::make_ncrc_ptr< CModelSurfaceMetaDataMPT >(triangles)) {}

CModelCustomDataMPT::CModelCustomDataMPT(CInputStream& in) : mMagic(in), mFlags(in.ReadUint8()) {
  if ((mFlags & kF_SurfaceMetaData) != 0) {
    mSurfaceMetaData = rstl::make_ncrc_ptr< CModelSurfaceMetaDataMPT >(in);
  }
}

CModelCustomDataMPT::~CModelCustomDataMPT() {}

void CModelCustomDataMPT::PutTo(COutputStream& out) const {
  mMagic.PutTo(out);
  out.WriteUint8(mFlags);
  if ((mFlags & kF_SurfaceMetaData) != 0) {
    mSurfaceMetaData->PutTo(out);
  }
}

rstl::rc_ptr< CModelSurfaceMetaDataMPT > CModelCustomDataMPT::GetModelSurfaceMetaData() const {
  return mSurfaceMetaData;
}

NModelCustomData::SLoader CModelCustomDataMPT::GetLoader() {
  const NModelCustomData::SLoader loader = {LoadCustomData, nullptr};
  return loader;
}

CModelSurfaceMetaDataMPT::CModelSurfaceMetaDataMPT(const rstl::vector< STriangleMetaDataMPT >& triangles) {
  const int count = triangles.size();
  mProbabilities.reserve(count);
  mVertices.reserve(count);
  mVertexBuffers.reserve(count);
  float total = 0.f;
  for (const STriangleMetaDataMPT& triangle : triangles) {
    total += triangle.mArea;
    mVertices.push_back(triangle.mVertices);
    mVertexBuffers.push_back(triangle.mVertexBuffer);
  }
  float sum = 0.f;
  for (const STriangleMetaDataMPT& triangle : triangles) {
    sum += triangle.mArea / total;
    mProbabilities.push_back(sum);
  }
  mProbabilities[count - 1] = 1.f; // whatever the sum came to
}

CModelSurfaceMetaDataMPT::CModelSurfaceMetaDataMPT(CInputStream& in)
: mProbabilities(in), mVertices(in), mVertexBuffers(in) {}

CModelSurfaceMetaDataMPT::~CModelSurfaceMetaDataMPT() {}

void CModelSurfaceMetaDataMPT::PutTo(COutputStream& out) const {
  mProbabilities.PutTo(out);
  mVertices.PutTo(out);
  mVertexBuffers.PutTo(out);
}

uint CModelSurfaceMetaDataMPT::GetTriangleCount() const { return mProbabilities.size(); }

void CModelSurfaceMetaDataMPT::SelectTriangleByProbability(float probability, uchar& vertexBuffer,
                                                           CVector3i& vertices) const {
  const float* first = mProbabilities.data();
  const long index = rstl::lower_bound(first, first + mProbabilities.size(), probability, rstl::less< float >()) - first;
  vertexBuffer = mVertexBuffers[index];
  vertices = mVertices[index];
}

STriangleMetaDataMPT::STriangleMetaDataMPT() : mArea(0.f), mVertices(0, 0, 0), mVertexBuffer(0) {}

STriangleMetaDataMPT::STriangleMetaDataMPT(CInputStream& in)
: mArea(in.Get< float >()), mVertices(in), mVertexBuffer(in.ReadUint8()) {}

void STriangleMetaDataMPT::PutTo(COutputStream& out) const {
  out.WriteReal32(mArea);
  mVertices.PutTo(out);
  out.WriteUint8(mVertexBuffer);
}
