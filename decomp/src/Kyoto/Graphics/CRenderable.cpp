#include "Kyoto/Graphics/CRenderable.hpp"

CRenderable::CRenderable(const CTransform4f& xf, TDrawFlags flags) : mTransform(xf), mDrawFlags(flags) {}

CRenderable::~CRenderable() {}

CAABox CRenderable::GetBounds() const {
  const CAABox& bounds = GetLocalBounds();
  if (bounds.Invalid()) {
    return bounds;
  }
  return bounds.GetTransformedAABox(mTransform);
}
