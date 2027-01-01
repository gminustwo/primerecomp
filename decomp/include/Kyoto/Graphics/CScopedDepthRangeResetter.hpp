#pragma once

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Another depth range for as long as it lives.
class CScopedDepthRangeResetter {
public:
  inline CScopedDepthRangeResetter(CGraphicsDeviceContext& context, float zNear, float zFar)
  : mContext(&context)
  , mPrevious(context.GetDepthRanges(), context.GetDepthRanges() + context.GetDepthRangesCount()) {
    const CVector2f range(zNear, zFar);
    context.SetDepthRanges(&range, 1);
  }
  inline CScopedDepthRangeResetter(CGraphicsDeviceContext& context, const CVector2f* ranges, uint count)
  : mContext(&context)
  , mPrevious(context.GetDepthRanges(), context.GetDepthRanges() + context.GetDepthRangesCount()) {
    context.SetDepthRanges(ranges, count);
  }
  inline ~CScopedDepthRangeResetter() { mContext->SetDepthRanges(mPrevious.data(), mPrevious.size()); }

private:
  CGraphicsDeviceContext* mContext;
  rstl::reserved_vector< CVector2f, 4 > mPrevious;
};
CHECK_SIZEOF(CScopedDepthRangeResetter, 0x30);
