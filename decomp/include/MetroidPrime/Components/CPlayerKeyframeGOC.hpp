#pragma once

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrPlayerKeyframeAnimationInfo;

class CPlayerKeyframeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerKeyframeGOC);

  CPlayerKeyframeGOC(SGOComponentInfo& info);
  ~CPlayerKeyframeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_StartAnim(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void StartAnimation(CStateManager& mgr, const CScriptMsg& msg);
  void StartAnimation(CStateManager& mgr, CEntityGOC& entity);
  rstl::optional_object< CAnimPlaybackParms > BuildAnimPlaybackParms(const CStateManager& mgr, const CEntityGOC& entity,
                                                                     const SLdrPlayerKeyframeAnimationInfo& info) const;

private:
  int x40_;
  int x44_;
  bool x48_;
};
CHECK_SIZEOF(CPlayerKeyframeGOC, 0x80);
