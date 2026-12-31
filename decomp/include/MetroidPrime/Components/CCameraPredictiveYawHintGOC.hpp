#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraPredictiveYawHint.hpp"
#include "types.h"

class CCameraPredictiveYawHintGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraPredictiveYawHintGOC);

  CCameraPredictiveYawHintGOC(SGOComponentInfo& info);
  ~CCameraPredictiveYawHintGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // Where it points.
  CAbsAngle GetYaw() const;

  // The game inlines this; the name is a guess.
  inline const SLdrCameraPredictiveYawHint& GetData() const { return Properties< SLdrCameraPredictiveYawHint >(); }
};
CHECK_SIZEOF(CCameraPredictiveYawHintGOC, 0x40);
