#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/FSM/CFSMHotSwapInfo.hpp"
#include "MetroidPrime/NContextInteraction.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrContextInteractionStatePayload;
struct SLdrDataEnumValueActionPayload;
class CTransform4f;
class CCreatureContextInteractionBehaviorGOC;
class CDataEnumValue;
class CEntityGOC;
struct SLdrCreatureContextInteractionDefinition;

class CCreatureContextInteractionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCreatureContextInteractionGOC);

  CCreatureContextInteractionGOC(SGOComponentInfo& info);
  ~CCreatureContextInteractionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetInteractionState(CStateManager& mgr, const CScriptMsg& msg,
                                    const SLdrContextInteractionStatePayload& payload);
  void OnAction_RequestEndContextInteraction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetInteractionPart(CStateManager& mgr, const CScriptMsg& msg,
                                   const SLdrDataEnumValueActionPayload& payload);
  void OnAction_RequestInteractionPart(CStateManager& mgr, const CScriptMsg& msg,
                                       const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  typedef TFunctorR< const bool, const CStateManager& > TShouldDisableInteractionCallback;

  inline const CDataEnumValue& GetPart() const { return mPart; }

  inline NContextInteraction::EInteractionState GetInteractionState() const { return mState; }

  inline bool IsUsedUp() const { return mUsedUp; } // out of use until it is activated again

  inline void SetUsedUp() { mUsedUp = true; }
  void SetFunctorsActive(CStateManager& mgr, bool active);
  void SetInteractionState(CStateManager& mgr, NContextInteraction::EInteractionState state);
  void StartPart(CStateManager& mgr, const CDataEnumValue& part);
  void ConnectShouldDisableInteraction(const TShouldDisableInteractionCallback& callback);
  bool AreCreatureInteractionsAllowed(const CStateManager& mgr, const CEntityGOC& source) const;
  bool ShouldAbortInteraction(const CStateManager& mgr) const;
  CEntityGOC* GetInteractionSource(const CStateManager& mgr) const;
  void StartInteraction(CStateManager& mgr, CEntityGOC& source, int index);
  void HotSwapInteractionSubFlows(CStateManager& mgr, CEntityGOC& source, CEntityGOC* entity, int index);
  int FindAllValidContextInteractions(CStateManager& mgr, const CEntityGOC& source, int priority,
                                      rstl::vector< NContextInteraction::SInteractionInfo >& found) const;
  bool EnoughTimeHasPassedSinceLastInteraction(const CStateManager& mgr, const CEntityGOC& source, int index) const;
  bool AreFSMAssetsReady(int index) const;
  bool IsValidContextInteraction(const CStateManager& mgr, const CEntityGOC& source, int index) const;
  bool ReadyToStartSynchronization(const CStateManager& mgr) const;
  CCreatureContextInteractionGOC* CreatureContextInteractionGOC(CStateManager& mgr, CEntityGOC& entity) const;
  const CCreatureContextInteractionGOC* GetCreatureContextInteractionGOC(const CStateManager& mgr,
                                                                         const CEntityGOC& entity) const;
  void EndInteraction(CStateManager& mgr);
  CEntityGOC* InteractionSource(CStateManager& mgr) const;
  bool GetSynchronizationTransform(const CStateManager& mgr, CTransform4f& xf) const;
  bool ShouldStartInteractionAtSpawn() const;
  int GetInterruptType() const;
  inline CCreatureContextInteractionBehaviorGOC* SourceBehavior(CStateManager& mgr) const;
  inline bool ShouldDisableInteraction(const CStateManager& mgr) const;
  inline const SLdrCreatureContextInteractionDefinition* Definition() const;

private:
  // The names of all these are guesses.
  struct SLastInteraction {
    inline SLastInteraction(TUniqueId source, int index, uint frame)
    : mSource(source)
    , mIndex(index)
    , mFrame(frame)
    , mTime(0.f) {}

    TUniqueId mSource;
    int mIndex;
    uint mFrame; // when it ended
    float mTime; // since then
  };

  TFrameSignal::slot mThinkSlot;
  rstl::vector< CFSMHotSwapInfo > mSourceSubFlows; // for the one who starts it
  rstl::vector< CFSMHotSwapInfo > mSubFlows;       // for this one
  rstl::vector< TShouldDisableInteractionCallback > mShouldDisableCallbacks;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mStartConditions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mAbortConditions;
  NContextInteraction::EInteractionState mState;
  int mIndex; // of the interaction going on
  CDataEnumValue mPart;
  TUniqueId mSource;
  rstl::optional_object< SLastInteraction > mLast;
  bool mUsedUp;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CCreatureContextInteractionGOC, 0, true > mLinkCreatureContextInteraction;
};
CHECK_SIZEOF(CCreatureContextInteractionGOC, 0x140);
