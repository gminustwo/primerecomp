#pragma once

#include "MetroidPrime/CCreatureAnimRemapper.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CEntityGOC;
struct SLdrActionPayload;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureBaseGOC : public ICreatureGOC {
public:
  COMPONENT_CASTS(CCreatureBaseGOC);

  CCreatureBaseGOC(SGOComponentInfo& info);
  ~CCreatureBaseGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines these; the names are guesses.
  inline const CCreatureBaseGOC* GetNextCreature() const { return mLinkCreature.mNext; }
  inline const CCreatureAnimRemapper& GetAnimRemapper() const { return mAnimRemapper; }
  inline float GetCollisionRadius() const { return mCollisionRadius; }

  // The lists of the objects name it, and the name is the game's.
  rstl::intrusive_list_hook< CCreatureBaseGOC, 0, true > mLinkCreature;
  typedef TGOCMemFunSignal< CGameObjectComponent, CStateManager&, const NScriptMsg::EScriptEvent, const CEntityGOC&,
                            const rstl::rc_ptr< const SLdrActionPayload >& >
      TScriptEventSignal;
  void ConfigureCreatureInteractionAdapter(CStateManager& mgr);
  void ConfigureAnimationRemapper(CStateManager& mgr);
  void CachePhysicalRadius(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void SetFunctorsActive(CStateManager& mgr, bool active);
  void ConnectScriptEventCallback(TScriptEventSignal::slot& slot);
  void NotifyScriptEvent(NScriptMsg::EScriptEvent event, CStateManager& mgr);
  void NotifyScriptEvent(NScriptMsg::EScriptEvent event, CStateManager& mgr,
                         const rstl::rc_ptr< const SLdrActionPayload >& payload);
  bool ShouldBeInCinematicIdle(CStateManager& mgr, const CFSMProperties& properties) const;

private:
  TScriptEventSignal mScriptEventSignal;
  CCreatureAnimRemapper mAnimRemapper;
  float mCollisionRadius;
};
CHECK_SIZEOF(CCreatureBaseGOC, 0x240);
