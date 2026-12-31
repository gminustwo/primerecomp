#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/CSaveGameInterfaceMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrIntActionPayload;

class CTextPaneGOC;

class CHUDManagerMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHUDManagerMP1GOC);

  CHUDManagerMP1GOC(SGOComponentInfo& info);
  ~CHUDManagerMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CreateSaveInterface(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ChoiceMade(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Quit(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Continue(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  CTextPaneGOC* TextPane(CStateManager& mgr, TUniqueId id) const;

private:
  TFrameSignal::slot mThinkSlot;
  int mGameResult; // the last one that was told, CHUDIOWinMP1's
  TUniqueId mPercentageTextId;
  TUniqueId mTimeTextId;
  rstl::single_ptr< CSaveGameInterfaceMP1 > mSaveInterface;
  int mCardMenu; // the last one that was told
  int mChoice;   // -1: none
};
CHECK_SIZEOF(CHUDManagerMP1GOC, 0xc0);
