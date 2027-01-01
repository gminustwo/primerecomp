#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CTransform4f;
class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptShadowProjectorMP1 : public CEntityMP1 {
public:
  CScriptShadowProjectorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float scale, const CVector3f& offset,
                            float zOffsetAdjust, float opacity, float opacityRecip, bool persistent, int textureSize);
  ~CScriptShadowProjectorMP1() override;

private:
  char x20_[0x220];
};
CHECK_SIZEOF(CScriptShadowProjectorMP1, 0x240);
