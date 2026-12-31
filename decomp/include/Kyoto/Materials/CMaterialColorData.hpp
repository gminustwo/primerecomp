#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

// A color.
class CMaterialColorData : public CMaterialData {
public:
  CMaterialColorData(EMaterialDataId id, const CColor4f& color);
  inline CMaterialColorData(CMaterialColorData&& other) = default;
  inline CMaterialColorData& operator=(CMaterialColorData&& other) = default;
  ~CMaterialColorData() override;

  inline const CColor4f& GetColor() const { return mColor; } // the name is a guess
  inline CColor4f& Color() { return mColor; }

private:
  CColor4f mColor;
};
CHECK_SIZEOF(CMaterialColorData, 0x20);
