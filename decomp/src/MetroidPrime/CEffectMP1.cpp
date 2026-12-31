#include "MetroidPrime/CEffectMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CEffectMP1::TypesMatch(int type) const {
  if (type == kTI_CEffectMP1) {
    return const_cast< CEffectMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CEffectMP1::CEffectMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(),
            kInvalidUniqueId)
, mParticleData(mgr) {}

void CEffectMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  if (msg == kSM_Registered) {
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CEffectMP1::Render(const CStateManager& mgr) const {}

void CEffectMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {}
