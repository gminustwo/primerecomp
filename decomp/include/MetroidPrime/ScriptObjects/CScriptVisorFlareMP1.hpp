#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CVisorFlareMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The flares of a light.
class CScriptVisorFlareMP1 : public CActorMP1 {
public:
  CScriptVisorFlareMP1(const CObjectId& area, const CEntityInfoMP1& info, const CVector3f& pos,
                       CVisorFlareMP1::EBlendMode blendMode, bool distanceScaled, float fadeTime,
                       float angularFalloff, float rotationScale, CVisorFlareMP1::EThermalMode thermalMode,
                       CVisorFlareMP1::ECombatMode combatMode,
                       const rstl::vector< CVisorFlareMP1::CFlareDefMP1 >& flares);
  ~CScriptVisorFlareMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;

private:
  rstl::optional_object< CVisorFlareMP1 > mFlare;
  bool mNotInRenderLast;
};
CHECK_SIZEOF(CScriptVisorFlareMP1, 0x240);
