#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CAudioEmitterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioEmitterGOC);

  CAudioEmitterGOC(SGOComponentInfo& info);
  ~CAudioEmitterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void TransformChangedCallback(const CEntityGOC& entity);
  void RegisterEmitter();
  void UnregisterEmitter();

private:
  TTransformSignal::slot mTransformChangedCallbackSlot;
};
CHECK_SIZEOF(CAudioEmitterGOC, 0x80);
