#include "MetroidPrime/Components/CResetObjectGOC.hpp"

#include "MetroidPrime/NContainerUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"

// The name is a guess.
static const NScriptMsg::EScriptEvent skSE_Reset = {0x2dee9742};

// These three are inlined; the names are guesses.
template < typename Callback >
static inline void Connect(rstl::vector< Callback >& callbacks, const Callback& callback) {
  NContainerUtils::make_room(callbacks, callbacks.size() + 1);
  callbacks.push_back(callback);
}

template < typename Callback >
static inline void Disconnect(rstl::vector< Callback >& callbacks, const Callback& callback) {
  const typename rstl::vector< Callback >::iterator found = rstl::find(callbacks.begin(), callbacks.end(), callback);
  if (found != callbacks.end()) {
    callbacks.erase(found);
  }
}

// Calls copies: whoever is called can disconnect.
template < typename Callback, typename Info >
static inline void Notify(const rstl::vector< Callback >& callbacks, CStateManager& mgr, const Info& info) {
  rstl::growable_reserved_vector< Callback, 32 > copies;
  copies.reserve(ulong(long(callbacks.size())));
  for (const Callback& callback : callbacks) {
    copies.push_back(callback);
  }
  for (const Callback& callback : copies) {
    callback(mgr, info);
  }
}

COMPONENT_CASTS_SOURCE(CResetObjectGOC, 0x7db10f4c)

CResetObjectGOC::CResetObjectGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CResetObjectGOC, 0x7db10f4c)

COMPONENT_INTERFACE_SOURCE(CResetObjectGOC, 0x7db10f4c)

void CResetObjectGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CResetObjectGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CResetObjectGOC::~CResetObjectGOC() {}

void CResetObjectGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mResetCallbacks.clear();
  mTeleportCallbacks.clear();
}

NGeneration::EResetResult CResetObjectGOC::ResetForGeneration(CStateManager& mgr,
                                                              const NGeneration::SGenerateOptions& options) {
  return NGeneration::kRR_Ready;
}

void CResetObjectGOC::ConnectReset(
    const TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >& callback) {
  Connect(mResetCallbacks, callback);
}

void CResetObjectGOC::ConnectOnTeleport(
    const TFunctorR< void, CStateManager&, const NResetObject::STeleportOptions& >& callback) {
  Connect(mTeleportCallbacks, callback);
}

void CResetObjectGOC::DisconnectReset(
    const TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >& callback) {
  Disconnect(mResetCallbacks, callback);
}

void CResetObjectGOC::DisconnectConnectOnTeleport(
    const TFunctorR< void, CStateManager&, const NResetObject::STeleportOptions& >& callback) {
  Disconnect(mTeleportCallbacks, callback);
}

void CResetObjectGOC::NotifyResetObject(CStateManager& mgr, const NResetObject::SResetContext& context) {
  // Calls copies: whoever is called can disconnect.
  rstl::growable_reserved_vector< TResetCallback, 32 > copies;
  copies.reserve(ulong(long(mResetCallbacks.size())));
  for (const TResetCallback& callback : mResetCallbacks) {
    copies.push_back(callback);
  }
  for (const TResetCallback& callback : copies) {
    callback(mgr, context);
  }
  QueueScriptMsgs(skSE_Reset, mgr);
}

void CResetObjectGOC::NotifyTeleportObject(CStateManager& mgr, const NResetObject::STeleportOptions& options) {
  Notify(mTeleportCallbacks, mgr, options);
}

COMPONENT_CONSTRUCT(CResetObjectGOC)
COMPONENT_SIZE(CResetObjectGOC)
