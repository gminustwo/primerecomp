#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrListItem.hpp"
#include "rstl/map.hpp"
#include "rstl/string.hpp"
#include "types.h"

struct SLdrIntActionPayload;
struct SLdrListViewActionPayload;
struct SLdrRealActionPayload;

class CDataEnumValue;

// A list with one selected item, such as the choices of a menu's row. It only knows the items by their ids.
class CUIListViewGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CUIListViewGOC);

  CUIListViewGOC(SGOComponentInfo& info);
  ~CUIListViewGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_DecrementSelection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ChangeToFirstValid(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_IncrementSelection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QuerySelection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearList(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ChangeSelectionInt(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_ChangeSelectionReal(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_AddItem(CStateManager& mgr, const CScriptMsg& msg, const SLdrListViewActionPayload& payload);
  void OnAction_RemoveItem(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_UpdateItem(CStateManager& mgr, const CScriptMsg& msg, const SLdrListViewActionPayload& payload);

  // False when there is one with its id already.
  bool AddItem(const SLdrListItem& item);
  bool RemoveItem(int id);
  // False when there is none with its id.
  bool UpdateItem(const SLdrListItem& item);
  bool ClearList();
  bool IsIDValid(int id) const;
  // False when nothing changes. notify: whether to send the messages for it.
  bool ChangeSelection(CStateManager& mgr, int id, bool notify);
  // To the one before or after, around the ends.
  bool DecrementSelection(CStateManager& mgr, bool notify);
  bool IncrementSelection(CStateManager& mgr, bool notify);
  rstl::string GetCurrentString() const;
  int GetCurrentValue() const;
  inline int GetNumItems() const { return mItems.size(); } // the name is a guess
  bool ProcessInput(CStateManager& mgr, const CDataEnumValue& command);

private:
  void SendSelectedItemEvent(CStateManager& mgr, int id);
  void SendDeselectedItemEvent(CStateManager& mgr, int id);

  rstl::map< int, SLdrListItem > mItems;
  int mCurrentId; // -1 when there is none
};
CHECK_SIZEOF(CUIListViewGOC, 0x80);
