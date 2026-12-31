#pragma once

#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "types.h"

// Something with a place that can be drawn.
class CRenderable {
public:
  enum EPassType { kPT_Color = 0 }; // the names are guesses

  CRenderable(const CTransform4f& xf, TDrawFlags flags);
  virtual ~CRenderable();
  virtual const CAABox& GetLocalBounds() const = 0;
  virtual CAABox GetBounds() const;

  // The names are guesses.
  inline const CTransform4f& GetTransform() const { return mTransform; }
  inline TDrawFlags GetDrawFlags() const { return mDrawFlags; }
  inline void SetTransform(const CTransform4f& xf) { mTransform = xf; }
  inline void SetDrawFlags(TDrawFlags flags) { mDrawFlags = flags; }

protected:
  CTransform4f mTransform;
  TDrawFlags mDrawFlags;
};
CHECK_SIZEOF(CRenderable, 0x40);
