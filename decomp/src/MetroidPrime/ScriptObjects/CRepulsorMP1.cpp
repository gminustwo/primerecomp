#include "MetroidPrime/ScriptObjects/CRepulsorMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CRepulsorMP1::CRepulsorMP1(const CEntityInfoMP1& info, const CVector3f& position, float radius)
: CActorMP1(info, CTransform4f::Translate(position), CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic))
, mAffectRadius(radius) {}

void* CRepulsorMP1::TypesMatch(int type) const {
  if (type == kTI_CRepulsorMP1) {
    return const_cast< CRepulsorMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

void CRepulsorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}
