#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CAudioObstructionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioObstructionGOC);

  CAudioObstructionGOC(SGOComponentInfo& info);
  ~CAudioObstructionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void TransformChangedCallback(const CEntityGOC& entity);

private:
  void AddObstruction();
  void RemoveObstruction();
  inline void UpdateVolume(const CEntityGOC& entity); // always inlined; the name is a guess

  uint mVolume; // 0: none now
  TTransformSignal::slot mTransformChangedCallbackSlot;
};
CHECK_SIZEOF(CAudioObstructionGOC, 0xc0);
