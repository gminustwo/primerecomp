#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionResponse.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrFactionPayload;
struct SLdrFactionResponsePayload;

class CFSMProperties;
class CFiniteStateMachineInstance;

class CFactionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFactionGOC);

  CFactionGOC(SGOComponentInfo& info);
  ~CFactionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AddFaction(CStateManager& mgr, const CScriptMsg& msg, const SLdrFactionPayload& payload);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetFaction(CStateManager& mgr, const CScriptMsg& msg, const SLdrFactionPayload& payload);
  void OnAction_SetFactionResponse(CStateManager& mgr, const CScriptMsg& msg, const SLdrFactionResponsePayload& payload);

  void SetFaction(const CDataEnumValue& faction);
  void AddFaction(const CDataEnumValue& faction);
  void RestoreDefaultFaction();
  void SetFactionResponse(const CDataEnumValue& faction, NFaction::EResponse response);
  void RestoreDefaultFactionResponses();
  NFaction::EResponse GetResponseToFaction(CDataEnumValue faction) const;
  inline const CDataEnumBitField& GetFactions() const { return mFactions; } // the name is a guess
  inline const rstl::vector< SLdrFactionResponse >& GetFactionResponses() const { return mResponses; } // a guess

private:
  void ConnectFunctors(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool IsTargetFaction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsMyFaction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsResponseToTargetFaction(CStateManager& mgr, const CFSMProperties& properties) const;

  CDataEnumBitField mFactions;
  rstl::vector< SLdrFactionResponse > mResponses;
};
CHECK_SIZEOF(CFactionGOC, 0xc0);
