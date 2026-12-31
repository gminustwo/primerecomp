#include "MetroidPrime/ScriptObjects/CScriptSpiderBallAttractionSurfaceMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CScriptSpiderBallAttractionSurfaceMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptSpiderBallAttractionSurfaceMP1) {
    return const_cast< CScriptSpiderBallAttractionSurfaceMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CScriptSpiderBallAttractionSurfaceMP1::CScriptSpiderBallAttractionSurfaceMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, const CVector3f& scale)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(),
            kInvalidUniqueId)
, mScale(scale)
, mBounds(CAABox(scale * -0.5f, scale * 0.5f).GetTransformedAABox(xf.GetRotation())) {}

CScriptSpiderBallAttractionSurfaceMP1::~CScriptSpiderBallAttractionSurfaceMP1() {}

void CScriptSpiderBallAttractionSurfaceMP1::Touch(CActorMP1& other, CStateManager& mgr) {}

rstl::optional_object< CAABox > CScriptSpiderBallAttractionSurfaceMP1::GetTouchBounds() const {
  if (GetActive()) {
    return CAABox(GetTranslation() + mBounds.GetMinPoint(), GetTranslation() + mBounds.GetMaxPoint());
  }
  return rstl::optional_object< CAABox >();
}

void CScriptSpiderBallAttractionSurfaceMP1::AcceptScriptMsg(EScriptObjectMessage msg,
                                                            TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptSpiderBallAttractionSurfaceMP1::Think(float dt, CStateManager& mgr) {}
