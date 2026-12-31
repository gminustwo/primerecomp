#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// A picture over the whole faceplate, such as the slime of a creature.
class CFaceplateDecorationMP1 {
public:
  CFaceplateDecorationMP1();

  void SetVisorOverlay(const CObjectTag& texture, const CColor4f& color);
  bool ShouldRenderVisorOverlay() const;
  const CToken& GetOverlayTexture() const;
  const CColor4f& GetOverlayColor() const;

private:
  CObjectTag mTextureTag;
  rstl::optional_object< CToken > mTexture;
  CColor4f mColor;
};
CHECK_SIZEOF(CFaceplateDecorationMP1, 0x58);
