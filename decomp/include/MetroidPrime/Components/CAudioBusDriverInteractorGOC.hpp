#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "types.h"

// Tells the audio bus drivers around it how far away they are. The names of the fields are guesses.
class CAudioBusDriverInteractorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioBusDriverInteractorGOC);

  CAudioBusDriverInteractorGOC(SGOComponentInfo& info);
  ~CAudioBusDriverInteractorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void UpdateCurrentDrivers(CStateManager& mgr);
  void GetAudioBusDriversInRange(CStateManager& mgr, rstl::growable_reserved_vector< TUniqueId, 128 >& out) const;

private:
  TFrameSignal::slot mThinkSlot;
  TPrimitiveShapeList mShapes;
  bool mEnabled;
  rstl::growable_reserved_vector< TUniqueId, 128 > mDrivers;
};
CHECK_SIZEOF(CAudioBusDriverInteractorGOC, 0x300);
