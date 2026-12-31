#include "MetroidPrime/ScriptObjects/CScriptVisorFlareMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptVisorFlareMP1::CScriptVisorFlareMP1(const CObjectId& area, const CEntityInfoMP1& info,
                                           const CVector3f& pos, CVisorFlareMP1::EBlendMode blendMode,
                                           bool distanceScaled, float fadeTime, float angularFalloff,
                                           float rotationScale, CVisorFlareMP1::EThermalMode thermalMode,
                                           CVisorFlareMP1::ECombatMode combatMode,
                                           const rstl::vector< CVisorFlareMP1::CFlareDefMP1 >& flares)
: CActorMP1(info, CTransform4f::Translate(pos), CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic),
            CActorParametersMP1(), kInvalidUniqueId)
, mNotInRenderLast(true) {
  mFlare = CVisorFlareMP1(area, blendMode, distanceScaled, fadeTime, angularFalloff, rotationScale, thermalMode,
                          combatMode, flares);
  SetThermalFlags(kTF_Hot);
}

CScriptVisorFlareMP1::~CScriptVisorFlareMP1() {}

void* CScriptVisorFlareMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptVisorFlareMP1) {
    return const_cast< CScriptVisorFlareMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

void CScriptVisorFlareMP1::Think(float dt, CStateManager& mgr) {
  if (GetActive()) {
    mFlare->Update(dt, GetTranslation(), this, mgr);
  }
}

void CScriptVisorFlareMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);

  switch (msg) {
  case kSM_Deleted:
    mFlare.clear();
  case kSM_Deactivate:
    GameLogicMP1(mgr).SetXc08(1.f);
    break;
  default:
    break;
  }
}

void CScriptVisorFlareMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  mNotInRenderLast = !GameLogicMP1(mgr).RenderLast(GetUniqueId());
}

void CScriptVisorFlareMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  if (mNotInRenderLast) {
    EnsureRendered(mgr, GameLogicMP1(mgr).GetPlayer()->GetTranslation(), GetSortingBounds(mgr));
  }
}

void CScriptVisorFlareMP1::Render(const CStateManager& mgr) const { mFlare->Render(GetTranslation(), mgr); }
