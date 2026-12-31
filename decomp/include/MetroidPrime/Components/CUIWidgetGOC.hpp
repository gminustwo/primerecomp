#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrBoolActionPayload;
struct SLdrWidgetStateActionPayload;

class CCommandFrame;
class CDataEnumValue;
class CFinalInput;
class CVector2f;

// The names of the values are guesses.
namespace NUIWidgetGOC {
enum EUIWidgetState : int {
  kWS_Invalid = -1,
  kWS_Disabled,
  kWS_Idle,
  kWS_Pressed,
  kWS_Released,
  kWS_Selected,
  kWS_State5 // can be selected too
};
static const int kWS_Count = 6; // the entries of the game's tables by state
} // namespace NUIWidgetGOC

class CUIButtonGOC;
class CUIListViewGOC;
class CUIWidgetGOC : public CGameObjectComponent {
public:
  // The commands a widget reacts to. The names are guesses.
  enum EActionType {
    kAT_Press,
    kAT_UpLeft,
    kAT_UpRight,
    kAT_DownLeft,
    kAT_DownRight,
    kAT_Up,
    kAT_Down,
    kAT_Left,
    kAT_Right,
    kAT_Count
  };
  enum EProcessResult { kPR_Nothing = 0, kPR_Handled = 1, kPR_SelectWidget = 2, kPR_FindSelected = 4 };

  // What one of them does, and to which other widget.
  struct SWidgetActionInfo {
    inline SWidgetActionInfo()
    : mAction(ELdrUIWidgetAction(-1))
    , mWidgetId(kInvalidUniqueId)
    , mCommand(CDataEnumValue::Invalid())
    , mCommand2(CDataEnumValue::Invalid())
    , mBoth(false) {}
    inline SWidgetActionInfo(ELdrUIWidgetAction action, TUniqueId widgetId, const CDataEnumValue& command,
                             const CDataEnumValue& command2 = CDataEnumValue::Invalid(), bool both = false)
    : mAction(action), mWidgetId(widgetId), mCommand(command), mCommand2(command2), mBoth(both) {}

    inline bool IsSameAction(const SWidgetActionInfo& other) const {
      return mAction == other.mAction && mCommand == other.mCommand && mCommand2 == other.mCommand2;
    }

    ELdrUIWidgetAction mAction;
    TUniqueId mWidgetId;
    CDataEnumValue mCommand;
    CDataEnumValue mCommand2;
    bool mBoth; // needs the second command too
  };

  COMPONENT_CASTS(CUIWidgetGOC);

  CUIWidgetGOC(SGOComponentInfo& info);
  ~CUIWidgetGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetState(CStateManager& mgr, const CScriptMsg& msg, const SLdrWidgetStateActionPayload& payload);
  void OnAction_Hibernate(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_ResetToInitialState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Hide(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);

  void SetWidgetState(CStateManager& mgr, NUIWidgetGOC::EUIWidgetState state, bool force);
  static void QueueHideActionIfChanged(CStateManager& mgr, TUniqueId widgetId, TUniqueId sender, bool hide,
                                       bool force);
  static void QueueSetStateAction(CStateManager& mgr, TUniqueId widgetId, TUniqueId sender,
                                  NUIWidgetGOC::EUIWidgetState state);
  static CUIWidgetGOC* UIWidget(CStateManager& mgr, TUniqueId id);
  static NScriptMsg::EScriptAction GetResetToInitialStateAction();
  static NScriptMsg::EScriptAction GetHibernateAction();
  uchar ProcessInput(CStateManager& mgr, float dt); // the flags of EProcessResult
  TUniqueId ProcessDeferredSelection(CStateManager& mgr, TUniqueId id);
  TUniqueId FindNextSelectedWidget(CStateManager& mgr, SWidgetActionInfo action, TUniqueId id) const;
  bool CanBeSelected() const;
  bool FindMatchingAction(SWidgetActionInfo action, SWidgetActionInfo& out) const;
  TUniqueId GetLinkedWidgetFromAction(const CStateManagerObject& objects, EActionType actionType) const;
  bool ShouldProcessInput() const;
  uchar ProcessWidgetTouchScreenInput(CStateManager& mgr, const CFinalInput& input);
  uchar ProcessWidgetControllerInput(CStateManager& mgr, const CCommandFrame& frame, const CFinalInput& input);
  void SetPressActionCommand(const CDataEnumValue& command);
  bool CheckTouchScreen(CStateManager& mgr, const CVector2f& position);
  uchar ProcessWidgetAction(CStateManager& mgr, SWidgetActionInfo action);
  bool ProcessPartnerGOCInput(CStateManager& mgr, SWidgetActionInfo action);
  static CUIListViewGOC* UIListView(CStateManager& mgr, TUniqueId id);
  static CUIButtonGOC* UIButton(CStateManager& mgr, TUniqueId id);

  // The game inlines these; the names are guesses.
  inline bool IsSelected() const { return mState == NUIWidgetGOC::kWS_Selected; }
  inline bool IsIdle() const { return mState == NUIWidgetGOC::kWS_Idle || mState == NUIWidgetGOC::kWS_State5; }

private:
  TFrameSignal::slot mBeforeThinkSlot;
  NUIWidgetGOC::EUIWidgetState mState;
  NUIWidgetGOC::EUIWidgetState mStateWhenActive; // set while it wasn't
  int mHibernating; // these two are 1 or 0
  int mHidden;
  TUniqueId mPartnerId;       // a button, or a list for the actions that are passed on
  CDataEnumValue mHeldCommand; // it stays pressed as long as this is held
  float mPressTime;            // or for this long
  rstl::array< SWidgetActionInfo, kAT_Count > mActions;
  TUniqueId mDeferredSelection;
  rstl::reserved_vector< rstl::vector< TUniqueId >, NUIWidgetGOC::kWS_Count > mStateObjects; // active in that state
};
CHECK_SIZEOF(CUIWidgetGOC, 0x1c0);
