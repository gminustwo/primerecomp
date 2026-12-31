#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAABox;

class CNearVisibleGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNearVisibleGOC);

  CNearVisibleGOC(SGOComponentInfo& info);
  ~CNearVisibleGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryNearVisibleState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryVisibleState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Update(CStateManager& mgr, float dt);
  void RemoveAllVisibility(CStateManager& mgr);

  void BuildVisibleBounds(const CStateManager& mgr, CAABox& bounds, CAABox& nearBounds) const;

  void UpdateVisibility(CStateManager& mgr, const CAABox& bounds, const CAABox& nearBounds);

  bool CheckForPlayerInBounds(const CStateManager& mgr, const CAABox& bounds);

private:
  inline bool ShouldUpdate() const { return IsReallyActive() && !GetConnections().empty(); }

  TFrameSignal::slot mUpdateSlot;
  TUniqueId mTouchable;
  int mOcclusionId;
  rstl::optional_object< bool > mVisible;
  rstl::optional_object< bool > mNearVisible;
};
CHECK_SIZEOF(CNearVisibleGOC, 0xc0);
