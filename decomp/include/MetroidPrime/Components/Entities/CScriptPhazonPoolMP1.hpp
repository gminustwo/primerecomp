#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CDamageInfoMP1;
class CEntityInfoMP1;
class CObjectId;
class CTransform4f;
class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptPhazonPoolMP1 : public CEntityMP1 {
public:
  enum EPhazonType { kPT_Unknown0 }; // its values are not known yet

  CScriptPhazonPoolMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CVector3f& scale,
                       const CObjectId& model1, const CObjectId& model2, const CObjectId& particle1,
                       const CObjectId& particle2, EPhazonType type, const CDamageInfoMP1& damageInfo,
                       const CVector3f& orientedForce, uint triggerFlags, float a, float b, float c, bool d, float e);
  ~CScriptPhazonPoolMP1() override;

private:
  char x20_[0x360];
};
CHECK_SIZEOF(CScriptPhazonPoolMP1, 0x380);
