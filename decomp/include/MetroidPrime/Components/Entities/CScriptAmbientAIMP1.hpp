#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptAmbientAIMP1 : public CActorMP1 {
public:
  CScriptAmbientAIMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model, const CAABox& box,
                      const CMaterialListMP1& materials, float mass, const CHealthInfoMP1& health,
                      const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& actor, float alertRange,
                      float impactRange, int alertAnim, int impactAnim);
  ~CScriptAmbientAIMP1() override;

private:
  char x200_[0x280];
};
CHECK_SIZEOF(CScriptAmbientAIMP1, 0x480);
