#pragma once

#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsFrameBufferToken;

// What is drawn into: the last one is the one at hand.
class CRenderTargetStack {
public:
  void Push(const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target);
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > Pop();
  bool IsEmpty() const;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken >& Top();
  // With shading at a variable rate, the picture is smaller than its buffer.
  CVector2i GetTopEffectiveResolution() const;
  CAABox2i GetTopEffectiveViewport() const;

private:
  rstl::growable_reserved_vector< rstl::ncrc_ptr< CGraphicsFrameBufferToken >, 8 > mTargets; // the name is a guess
};
CHECK_SIZEOF(CRenderTargetStack, 0xa8);
