#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPrimitiveShapeProviderGOC.hpp"
#include "types.h"

class CAmbientParticleEffectPrimitiveShapeProviderMP1GOC : public IPrimitiveShapeProviderGOC {
public:
  COMPONENT_CASTS(CAmbientParticleEffectPrimitiveShapeProviderMP1GOC);

  CAmbientParticleEffectPrimitiveShapeProviderMP1GOC(SGOComponentInfo& info);
  ~CAmbientParticleEffectPrimitiveShapeProviderMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  const TPrimitiveShapeList* GetPrimitiveShapeList(const CStateManager& mgr) const override;
  NTouchableUtils::SShapeTransformData GetPrimitiveShapeTransformData(const CStateManager& mgr) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  TUniqueId mEffect; // the name is a guess
};
CHECK_SIZEOF(CAmbientParticleEffectPrimitiveShapeProviderMP1GOC, 0x80);
