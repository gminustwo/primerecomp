#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

class CEntityGOC;
struct SLdrWanderPoint;

class CWanderPointGOC : public IAIPostGOC {
public:
  COMPONENT_CASTS(CWanderPointGOC);

  CWanderPointGOC(SGOComponentInfo& info);
  ~CWanderPointGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool TryReserve(CStateManager& mgr, const CEntityGOC& entity) override;
  bool IsReserved() const override;
  void Release(TUniqueId id) override;
  bool IsReservedBy(TUniqueId id) const override;
  float RecalculateUsageTime(CStateManager& mgr) const;
  inline const SLdrWanderPoint* GetProperties() const { // the name is a guess
    return reinterpret_cast< const SLdrWanderPoint* >(mProperties.get());
  }
  TUniqueId GetOwnerEntityId() const override;
  const SLdrAIPostCommonData& GetCommonData() const override;

private:
  TUniqueId mReservedBy;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CWanderPointGOC, 0, true > mLinkWanderPoint;
};
CHECK_SIZEOF(CWanderPointGOC, 0x80);
