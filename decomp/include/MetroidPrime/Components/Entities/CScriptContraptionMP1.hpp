#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptContraptionMP1 : public CActorMP1 {
public:
  CScriptContraptionMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                        const CAABox& box, const CMaterialListMP1& materials, float mass, float zMomentum,
                        const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                        const CActorParametersMP1& actor, CObjectId x60, CObjectId x70, CDamageInfoMP1 contactDamage);
  ~CScriptContraptionMP1() override;

private:
  char x200_[0x300];
};
CHECK_SIZEOF(CScriptContraptionMP1, 0x500);
