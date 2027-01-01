#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCreatureTargetableGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureTargetableGOC);

  CCreatureTargetableGOC(SGOComponentInfo& info);
  ~CCreatureTargetableGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableTargetable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableTargetable(CStateManager& mgr, const CScriptMsg& msg);

  typedef TFunctorR< const bool > TIsTargetableCallback;
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectIsTargetable(const TIsTargetableCallback& callback);
  const bool IsTargetable() const;

private:
  bool mTargetable;
  rstl::vector< TIsTargetableCallback > mIsTargetable;
};
CHECK_SIZEOF(CCreatureTargetableGOC, 0x80);
