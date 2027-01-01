#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CSamplerVoiceBankDataGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSamplerVoiceBankDataGOC);

  CSamplerVoiceBankDataGOC(SGOComponentInfo& info);
  ~CSamplerVoiceBankDataGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void CreateBankTag();
  void EnsureBankInstallation();
  void RemoveBank();
  void InstallBank();

private:
  CObjectId mBankId;
  CObjectTag mBankTag;
  uint mChannel;
  bool mInstalled;
};
CHECK_SIZEOF(CSamplerVoiceBankDataGOC, 0xc0);
