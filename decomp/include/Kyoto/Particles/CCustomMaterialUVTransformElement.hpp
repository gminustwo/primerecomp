#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

// How a custom material's texture is moved, scaled and turned, packed for its shader.
class CCustomMaterialUVTransformElement : public IElement_Sub6 {
public:
  CCustomMaterialUVTransformElement(CElementTypeReal& offsetX, CElementTypeReal& offsetY,
                                    CElementTypeReal& scaleX, CElementTypeReal& scaleY,
                                    CElementTypeReal& rotation, CElementTypeReal& mode);

  static CCustomMaterialUVTransformElement* LoadFromStream(CBuildContext& ctx, CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector4f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CCustomMaterialUVTransformElement, 0x48);
