#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDeleteMySetAfterOneShotsActionPayload.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGeneratorDeleterGOC final : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGeneratorDeleterGOC);

  CGeneratorDeleterGOC(SGOComponentInfo& info, const rstl::memory_array< const TUniqueId >& set, ushort generation);
  ~CGeneratorDeleterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DeleteMySetAfterOneShots(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrDeleteMySetAfterOneShotsActionPayload& payload);
  void OnAction_RemoveSenderAsOneShot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DeleteMySet(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AddSenderAsOneShot(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptAction GetDeleteMySetAction();
  static NScriptMsg::EScriptAction GetDeleteMySetAfterOneShotsAction();
  static NScriptMsg::EScriptAction GetAddSenderAsOneShotAction();
  static NScriptMsg::EScriptAction GetRemoveSenderAsOneShotAction();
  static NScriptMsg::EScriptEvent GetSetDeletedEvent();
  void Think(CStateManager& mgr, float dt);
  void SetPooledObjects(const rstl::memory_array< const TUniqueId >& objects);
  void AssignSet(CStateManager& mgr, const rstl::memory_array< const TUniqueId >& set);
  void ConfigureFromAttachedObjects(CStateManager& mgr);
  bool ShouldThink() const;
  void DeleteSetInternal(CStateManager& mgr);
  void RequestDeleteSet(CStateManager& mgr);
  void DeleteMySetAfterOneShots_PostPumpScriptMsgs(CStateManager& mgr);
  bool ShouldWaitForGeneratedGenerators(const CStateManager& mgr) const;

  // The game inlines these; the names are guesses.
  inline void SetGeneratorId(TUniqueId id) { mGeneratorId = id; }
  inline ushort GetGeneration() const { return mGeneration; }
  inline const rstl::vector< TUniqueId >& GetPooledObjects() const { return mPooledObjects; }

private:
  // The name is a guess.
  inline void WaitForOneShots();

  TFrameSignal::slot mThinkSlot;
  rstl::vector< TUniqueId > mSet;
  rstl::vector< TUniqueId > mPooledObjects;
  rstl::vector< TUniqueId > mOneShots;
  rstl::vector< TUniqueId > mOneShotEntities;
  rstl::vector< TUniqueId > xc0_;
  rstl::vector< TUniqueId > xd0_;
  TUniqueId mGeneratorId; // whose objects wait in a pool, invalid: it goes with its set
  float mDelay;
  ushort mGeneration;
  bool xea_;
  bool xeb_;
  SLdrDeleteMySetAfterOneShotsActionPayload xf0_;
};
CHECK_SIZEOF(CGeneratorDeleterGOC, 0x100);
