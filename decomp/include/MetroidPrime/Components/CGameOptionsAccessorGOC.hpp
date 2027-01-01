#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Player/CGameOptions.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
struct SLdrGameOptionBoolActionPayload;
struct SLdrGameOptionEnumActionPayload;
struct SLdrGameOptionIntActionPayload;
struct SLdrGameOptionRealActionPayload;

// Tells its connections when one of the player's game options changes, and changes them.
class CGameOptionsAccessorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGameOptionsAccessorGOC);

  CGameOptionsAccessorGOC(SGOComponentInfo& info);
  ~CGameOptionsAccessorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryGameOptionReal(CStateManager& mgr, const CScriptMsg& msg,
                                    const SLdrDataEnumValueActionPayload& payload);
  void OnAction_QueryAllGameOptions(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestoreGameOptionDefaults(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestoreGameOptionRealDefault(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetGameOptionReal(CStateManager& mgr, const CScriptMsg& msg,
                                  const SLdrGameOptionRealActionPayload& payload);
  void OnAction_RestoreGameOptionEnumDefault(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrDataEnumValueActionPayload& payload);
  void OnAction_RestoreGameOptionIntDefault(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrDataEnumValueActionPayload& payload);
  void OnAction_QueryGameOptionBool(CStateManager& mgr, const CScriptMsg& msg,
                                    const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetGameOptionInt(CStateManager& mgr, const CScriptMsg& msg,
                                 const SLdrGameOptionIntActionPayload& payload);
  void OnAction_QueryGameOptionInt(CStateManager& mgr, const CScriptMsg& msg,
                                   const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetGameOptionEnum(CStateManager& mgr, const CScriptMsg& msg,
                                  const SLdrGameOptionEnumActionPayload& payload);
  void OnAction_RestoreGameOptionBoolDefault(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrDataEnumValueActionPayload& payload);
  void OnAction_QueryGameOptionEnum(CStateManager& mgr, const CScriptMsg& msg,
                                    const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetGameOptionBool(CStateManager& mgr, const CScriptMsg& msg,
                                  const SLdrGameOptionBoolActionPayload& payload);

  void BeginFrame(CStateManager& mgr, float dt);
  void OnActivation(CStateManager& mgr);
  void OnGameOptionRealChanged(const CDataEnumValue& option, float value);
  void OnGameOptionBoolChanged(const CDataEnumValue& option, bool value);
  void OnGameOptionIntChanged(const CDataEnumValue& option, int value);
  void OnGameOptionEnumChanged(const CDataEnumValue& option, const CDataEnumValue& value);

private:
  // The option that a connection is about: the one of its criteria, or the component's.
  inline const CDataEnumValue& OptionOf(const SConnection& connection) const;
  inline bool IsAbout(const SConnection& connection, const CDataEnumValue& option) const;
  template < typename TPayload >
  inline void QueueOption(CStateManager& mgr, NScriptMsg::EScriptEvent event, const CDataEnumValue& option,
                          TPayload& payload, const NScriptMsg::SOriginator& originator);
  inline void DisconnectFromOptions();

  TFrameSignal::slot mBeginFrameSlot;
  bool mQueryAll;
  rstl::single_ptr< ISlot > mRealChangedSlot;
  rstl::single_ptr< ISlot > mBoolChangedSlot;
  rstl::single_ptr< ISlot > mIntChangedSlot;
  rstl::single_ptr< ISlot > mEnumChangedSlot;
  // Changed since the last frame.
  rstl::key_value_vector< CDataEnumValue, float > mReals;
  rstl::key_value_vector< CDataEnumValue, bool > mBools;
  rstl::key_value_vector< CDataEnumValue, int > mInts;
  rstl::key_value_vector< CDataEnumValue, CDataEnumValue > mEnums;
  char x148_[0x38];
};
CHECK_SIZEOF(CGameOptionsAccessorGOC, 0x180);
