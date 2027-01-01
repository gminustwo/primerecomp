#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrGameHintData;

// Asks one of the hint managers for something as long as it is requested; the one of the highest
// priority gets its way.
class IGameHintGOC : public CGameObjectComponent {
public:
  // The game inlines these; the name is a guess.
  static inline IGameHintGOC* CastInterface(CGameObjectComponent* component) {
    if (component != nullptr && component->GetInterfaceType() != EComponentInterfaceType(0x79e2181)) {
      return nullptr;
    }
    return static_cast< IGameHintGOC* >(component);
  }
  static inline const IGameHintGOC* CastInterface(const CGameObjectComponent* component) {
    if (component != nullptr && component->GetInterfaceType() != EComponentInterfaceType(0x79e2181)) {
      return nullptr;
    }
    return static_cast< const IGameHintGOC* >(component);
  }

  IGameHintGOC(SGOComponentInfo& info);
  ~IGameHintGOC() override = 0;
  EComponentInterfaceType GetInterfaceType() const override;
  virtual const SLdrGameHintData& GetHintData() const = 0;
  virtual void NotifyHintAdded(CStateManager& mgr);
  virtual void NotifyHintRemoved(CStateManager& mgr);
  virtual void NotifyHintActive(CStateManager& mgr);
  virtual void NotifyHintInactive(CStateManager& mgr);
};

// What most of the hints are: requests to a manager, and events for what comes of them.
#define HINT_COMPONENT                                                                                                 \
  const SLdrGameHintData& GetHintData() const override;                                                                \
  void NotifyHintAdded(CStateManager& mgr) override;                                                                   \
  void NotifyHintRemoved(CStateManager& mgr) override;                                                                 \
  void NotifyHintActive(CStateManager& mgr) override;                                                                  \
  void NotifyHintInactive(CStateManager& mgr) override

#define HINT_COMPONENT_SOURCE(Class, Manager, Add, Remove, ReallyRemove, GetCurrentId)                                 \
  Class::~Class() {}                                                                                                   \
  const SLdrGameHintData& Class::GetHintData() const { return GetData().mGameHintData; }                               \
  void Class::NotifyHintAdded(CStateManager& mgr) { QueueScriptMsgs(kAdded, mgr); }                                    \
  void Class::NotifyHintRemoved(CStateManager& mgr) { QueueScriptMsgs(kRemoved, mgr); }                                \
  void Class::NotifyHintActive(CStateManager& mgr) { QueueScriptMsgs(kActive, mgr); }                                  \
  void Class::NotifyHintInactive(CStateManager& mgr) { QueueScriptMsgs(kInactive, mgr); }                              \
  void Class::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {                                     \
    if (!IsReallyActive()) {                                                                                           \
      (Manager).ReallyRemove(mgr, *this, msg.GetOriginator().mId);                                                  \
    }                                                                                                                  \
  }                                                                                                                    \
  void Class::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {                                             \
    (Manager).ReallyRemove(mgr, *this, msg.GetOriginator().mId);                                                    \
  }                                                                                                                    \
  void Class::OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg) {                                          \
    if (IsReallyActive()) {                                                                                            \
      (Manager).Add(mgr, *this, msg.GetOriginator().mId);                                                           \
    }                                                                                                                  \
  }                                                                                                                    \
  void Class::OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg) {                                         \
    if (IsReallyActive()) {                                                                                            \
      (Manager).Remove(mgr, *this, msg.GetOriginator().mId);                                                        \
    }                                                                                                                  \
  }                                                                                                                    \
  void Class::OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg) {                                             \
    if (IsReallyActive()) {                                                                                            \
      (Manager).ReallyRemove(mgr, *this, msg.GetOriginator().mId);                                                  \
    }                                                                                                                  \
  }                                                                                                                    \
  void Class::OnAction_QueryHintState(CStateManager& mgr, const CScriptMsg& msg) {                                     \
    if (IsReallyActive()) {                                                                                            \
      const bool current = (Manager).GetCurrentId() == GetUniqueId();                                                  \
      QueueScriptMsgs(current ? kActive : kInactive, mgr, msg.GetOriginator());                                        \
    }                                                                                                                  \
  }
