#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDataEnumValue;
class CTransform4f;

// // Shows an effect when the player gets an item, for some kinds of items.
class CPlayerInventoryEffectsGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerInventoryEffectsGOC);

  CPlayerInventoryEffectsGOC(SGOComponentInfo& info);
  ~CPlayerInventoryEffectsGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void PlayEffectsForAcquiredItemType(CStateManager& mgr, const CDataEnumValue& type, const CTransform4f& xf);

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< float > mWaitTimes; // until each may be shown again
};
CHECK_SIZEOF(CPlayerInventoryEffectsGOC, 0xc0);
