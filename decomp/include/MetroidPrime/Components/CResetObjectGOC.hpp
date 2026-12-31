#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NResetObject {
class SResetContext;
class STeleportOptions;
} // namespace NResetObject

// Tells the other components of an object when it starts over or is put elsewhere.
class CResetObjectGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CResetObjectGOC);

  CResetObjectGOC(SGOComponentInfo& info);
  ~CResetObjectGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void NotifyResetObject(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectReset(const TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >& callback);
  void ConnectOnTeleport(const TFunctorR< void, CStateManager&, const NResetObject::STeleportOptions& >& callback);

  void DisconnectReset(const TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >& callback);

  void
  DisconnectConnectOnTeleport(const TFunctorR< void, CStateManager&, const NResetObject::STeleportOptions& >& callback);

  void NotifyTeleportObject(CStateManager& mgr, const NResetObject::STeleportOptions& options);

private:
  typedef TFunctorR< void, CStateManager&, const NResetObject::SResetContext& > TResetCallback;
  typedef TFunctorR< void, CStateManager&, const NResetObject::STeleportOptions& > TTeleportCallback;

  rstl::vector< TResetCallback > mResetCallbacks;
  rstl::vector< TTeleportCallback > mTeleportCallbacks;
};
CHECK_SIZEOF(CResetObjectGOC, 0x80);
