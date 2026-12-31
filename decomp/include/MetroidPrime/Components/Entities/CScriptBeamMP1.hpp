#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CBeamInfoMP1;
class CDamageInfoMP1;
class CTransform4f;
class CWeaponDescription;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptBeamMP1 : public CEntityMP1 {
public:
  CScriptBeamMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const TToken< CWeaponDescription >& weapon,
                 const CBeamInfoMP1& beamInfo, const CDamageInfoMP1& damage, const CObjectId& id);
  ~CScriptBeamMP1() override;

private:
  char x20_[0x2e0];
};
CHECK_SIZEOF(CScriptBeamMP1, 0x300);
