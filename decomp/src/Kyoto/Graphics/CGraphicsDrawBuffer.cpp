#include "Kyoto/Graphics/CGraphicsDrawBuffer.hpp"

#include "Kyoto/Math/CTransform4f.hpp"

namespace {
const float kFar = 1e12f;

template < typename T >
inline void reserve_by_doubling(rstl::vector< T >& items, ulong extra) {
  const ulong needed = ulong(items.size()) + extra;
  if (ulong(items.capacity()) < needed) {
    ulong capacity = ulong(items.capacity() * 2);
    if (capacity < extra) {
      capacity = extra;
    }
    while (capacity < needed) {
      capacity <<= 1;
    }
    items.reserve(capacity);
  }
}
} // namespace

CGraphicsDrawBuffer::SVertex::SVertex(const CVector3f& position, const CColor4f& color)
: mPosition(position), mColor(color) {}

CGraphicsDrawBuffer::CGraphicsDrawBuffer()
: mCurrentPrimitive(kBP_Invalid)
, mBounds(CVector3f(kFar, kFar, kFar), CVector3f(-kFar, -kFar, -kFar))
, mVertexCount(0)
, mVerticesInBatch(0)
, mChangeCount(0)
, mTranslucent(false) {}

CGraphicsDrawBuffer::~CGraphicsDrawBuffer() {}

void CGraphicsDrawBuffer::ReserveBatchSpace(EBatchPrimitive primitive, uint count) {
  mBatchBins[primitive].reserve_back(count);
}

void CGraphicsDrawBuffer::ReserveBatchSpaceByDoubling(EBatchPrimitive primitive, uint count) {
  reserve_by_doubling(mBatchBins[primitive], count);
}

void CGraphicsDrawBuffer::ReserveSpaceInCurrentBatch(uint count) {
  mBatchBins[mCurrentPrimitive].back().reserve_back(count);
}

void CGraphicsDrawBuffer::BeginBatch(EBatchPrimitive primitive) {
  mCurrentPrimitive = primitive;
  mVerticesInBatch = 0;
  ++mChangeCount;
  switch (primitive) {
  case kBP_Triangles:
  case kBP_Lines: {
    TBatchBin& bin = mBatchBins[primitive];
    if (bin.empty()) {
      bin.reserve(1);
      bin.push_back(TBatch());
    }
    break;
  }
  case kBP_TriangleStrip: {
    TBatchBin& bin = mBatchBins[primitive];
    reserve_by_doubling(bin, 1);
    bin.push_back(TBatch());
    break;
  }
  case kBP_LineStrip: {
    TBatchBin& bin = mBatchBins[primitive];
    if (bin.empty() || !bin.back().empty()) {
      reserve_by_doubling(bin, 1);
      bin.push_back(TBatch());
    }
    TBatchBin& lines = mBatchBins[kBP_Lines];
    if (lines.empty()) {
      lines.reserve(1);
      lines.push_back(TBatch());
    }
    break;
  }
  default:
    break;
  }
}

template void CGraphicsDrawBuffer::TBatchBin::push_back(CGraphicsDrawBuffer::TBatch&& item);

void CGraphicsDrawBuffer::SubmitVertex(const CVector3f& position, const CColor4f& color) {
  if (mCurrentPrimitive == kBP_LineStrip) {
    TBatch& batch = mBatchBins[kBP_Lines].back();
    if (mVerticesInBatch < 2) {
      reserve_by_doubling(batch, 1);
      batch.push_back(SVertex(position, color));
      ++mVertexCount;
    } else {
      reserve_by_doubling(batch, 2);
      batch.push_back(batch.back());
      batch.push_back(SVertex(position, color));
      mVertexCount += 2;
    }
  } else {
    TBatch& batch = mBatchBins[mCurrentPrimitive].back();
    reserve_by_doubling(batch, 1);
    batch.push_back(SVertex(position, color));
    ++mVertexCount;
  }
  ++mVerticesInBatch;
  mBounds.AccumulateBounds(position);
  mTranslucent = mTranslucent || color.GetAlpha() < 1.0f;
}

void CGraphicsDrawBuffer::EndBatch() {
  TBatchBin& bin = mBatchBins[mCurrentPrimitive];
  if (bin.back().empty()) {
    bin.pop_back();
  }
  mCurrentPrimitive = kBP_Invalid;
}

void CGraphicsDrawBuffer::TransformAndSubmitBatch(EBatchPrimitive primitive,
                                                  const CTransform4f& xf,
                                                  const rstl::vector< CVector3f >& points,
                                                  const CColor4f& color) {
  BeginBatch(primitive);
  TBatch& batch = mBatchBins[mCurrentPrimitive].back();
  batch.reserve_back(ulong(points.size()));
  for (const CVector3f& point : points) {
    const CVector3f position = xf * point;
    batch.push_back(SVertex(position, color));
    mBounds.AccumulateBounds(position);
  }
  mVertexCount += uint(points.size());
  mTranslucent = mTranslucent || color.GetAlpha() < 1.0f;
  EndBatch();
}

void CGraphicsDrawBuffer::Insert(const CGraphicsDrawBuffer& other) {
  if (other.mVertexCount == 0) {
    return;
  }
  ++mChangeCount;
  mVertexCount += other.mVertexCount;
  for (int i = 0; i < kBP_Count; ++i) {
    TBatchBin& bin = mBatchBins[i];
    const TBatchBin& from = other.mBatchBins[i];
    bin.reserve_back(ulong(from.size()));
    for (const TBatch& batch : from) {
      if (!batch.empty()) {
        bin.push_back(batch);
      }
    }
  }
  mBounds.AccumulateBounds(other.mBounds.GetMinPoint());
  mBounds.AccumulateBounds(other.mBounds.GetMaxPoint());
  mTranslucent = mTranslucent || other.mTranslucent;
}

template void CGraphicsDrawBuffer::TBatchBin::push_back(const CGraphicsDrawBuffer::TBatch& item);

void CGraphicsDrawBuffer::Clear() {
  if (mVertexCount == 0) {
    return;
  }
  mVertexCount = 0;
  ++mChangeCount;
  mBounds = CAABox(CVector3f(kFar, kFar, kFar), CVector3f(-kFar, -kFar, -kFar));
  mTranslucent = false;
  for (int i = 0; i < kBP_Count; ++i) {
    mBatchBins[i].clear();
  }
}

const CGraphicsDrawBuffer::TBatchBin&
CGraphicsDrawBuffer::GetBatchBin(EBatchPrimitive primitive) const {
  return mBatchBins[primitive];
}
