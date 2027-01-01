#include "MetroidPrime/ScriptObjects/CScriptGrapplePointMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptGrapplePointMP1::CScriptGrapplePointMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                               const CGrappleParametersMP1& params)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Orbit), CActorParametersMP1(),
            kInvalidUniqueId)
, mTouchBounds(xf.GetColumn(3) - CVector3f(0.5f, 0.5f, 0.5f),
               xf.GetColumn(3) + CVector3f(0.5f, 0.5f, 0.5f))
, mParameters(params) {}

CScriptGrapplePointMP1::~CScriptGrapplePointMP1() {}

void* CScriptGrapplePointMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptGrapplePointMP1) {
    return const_cast< CScriptGrapplePointMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

void CScriptGrapplePointMP1::AddToRenderer(const CFrustumPlanes& planes,
                                           const CStateManager& mgr) const {
  EnsureRendered(mgr);
}

rstl::optional_object< CAABox > CScriptGrapplePointMP1::GetTouchBounds() const {
  return mTouchBounds;
}

void CScriptGrapplePointMP1::Render(const CStateManager& mgr) const {}

void CScriptGrapplePointMP1::Think(float dt, CStateManager& mgr) {}

float CScriptGrapplePointMP1::GetScanObjectIndicatorOffset(const CStateManager& mgr) const {
  return CActorMP1::GetScanObjectIndicatorOffset(mgr) * 7.0f;
}

void CScriptGrapplePointMP1::CalculateRenderBounds() { SetRenderBounds(mTouchBounds); }

void CScriptGrapplePointMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                             CStateManager& mgr) {
  switch (msg) {
  case kSM_Activate:
    if (!GetActive()) {
      AddMaterial(kMT_Orbit, mgr);
      SetActive(true);
    }
    break;
  case kSM_Deactivate:
    if (GetActive()) {
      RemoveMaterial(kMT_Orbit, mgr);
      SetActive(false);
    }
    break;
  case kSM_Deleted:
    CActorMP1::AcceptScriptMsg(msg, sender, mgr);
    break;
  default:
    break;
  }
}
