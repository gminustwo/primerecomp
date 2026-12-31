#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrVolumetricFog;
struct SVolumetricFogDynamicData;

class CVolumetricFogGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CVolumetricFogGOC);

  CVolumetricFogGOC(SGOComponentInfo& info);
  ~CVolumetricFogGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static SVolumetricFogDynamicData BuildDynamicData(const SLdrVolumetricFog& fog);

  // The game inlines this; the name is a guess.
  const SLdrVolumetricFog* GetData() const {
    return reinterpret_cast< const SLdrVolumetricFog* >(mProperties.get());
  }
};
CHECK_SIZEOF(CVolumetricFogGOC, 0x40);
