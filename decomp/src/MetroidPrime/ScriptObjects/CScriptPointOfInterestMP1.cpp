#include "MetroidPrime/ScriptObjects/CScriptPointOfInterestMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CScriptPointOfInterestMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptPointOfInterestMP1) {
    return const_cast< CScriptPointOfInterestMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CScriptPointOfInterestMP1::CScriptPointOfInterestMP1(const CEntityInfoMP1& info,
                                                     const CTransform4f& xf,
                                                     const CScannableParametersMP1& scannable,
                                                     float pointSize)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Orbit),
            CActorParametersMP1().Scannable(scannable), kInvalidUniqueId)
, mPointSize(pointSize) {
  SetCallTouch(false);
  SetRenderActive(false);
  SetCalculateRenderBoundsWithoutRender(true);
}

CScriptPointOfInterestMP1::~CScriptPointOfInterestMP1() {}

void CScriptPointOfInterestMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                                CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

rstl::optional_object< CAABox > CScriptPointOfInterestMP1::GetTouchBounds() const {
  return CAABox(GetTranslation(), GetTranslation());
}

void CScriptPointOfInterestMP1::Render(const CStateManager& mgr) const {}

void CScriptPointOfInterestMP1::AddToRenderer(const CFrustumPlanes& planes,
                                              const CStateManager& mgr) const {}

void CScriptPointOfInterestMP1::Think(float dt, CStateManager& mgr) {
  SetTargetable(GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() ==
                CPlayerStateMP1::kPV_Scan);
}

void CScriptPointOfInterestMP1::CalculateRenderBounds() {
  if (mPointSize == 0.f) {
    CActorMP1::CalculateRenderBounds();
  } else {
    const CVector3f position = GetTranslation();
    const CVector3f size(mPointSize, mPointSize, mPointSize);
    SetRenderBounds(CAABox(position - size, position + size));
  }
}
