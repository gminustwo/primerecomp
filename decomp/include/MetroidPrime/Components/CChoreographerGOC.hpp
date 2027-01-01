#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrIntActionPayload;
class CMIDIEvent;
class ISlot;
struct SLdrChoreographySequence;

// Plays sequences of steps to the music: each step sets off the objects of one color in one of ten groups.
class CChoreographerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CChoreographerGOC);

  CChoreographerGOC(SGOComponentInfo& info);
  ~CChoreographerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_StartSequence(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_AdvanceSequence(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_ResetSequence(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_StopSequence(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetSequence(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);

private:
  // A sequence as it was made, waiting for the music. The names of the fields are guesses.
  struct SSequenceType {
    inline SSequenceType(CChoreographerGOC& owner, const SLdrChoreographySequence& info)
    : mOwner(&owner)
    , mInfo(&info) {}

    void OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event);
    void OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event);
    void OnMIDIRhythmEvent(CStateManager& mgr, const CMIDIEvent& event);

    CChoreographerGOC* mOwner;
    const SLdrChoreographySequence* mInfo;
    rstl::single_ptr< ISlot > mChannelConnection;
    rstl::single_ptr< ISlot > mSystemConnection;
  };
  CHECK_SIZEOF(SSequenceType, 0x20);
  // One that is being played.
  struct SSequenceInstance {
    inline explicit SSequenceInstance(int type)
    : mType(type)
    , mStep(0)
    , mDone(false) {}

    int mType;
    int mStep;
    bool mDone;
  };

  inline void StartListeningToAll(CStateManager& mgr); // the name is a guess
  void StartListening(CStateManager& mgr, SSequenceType& type);
  void StopListening(CStateManager& mgr, SSequenceType& type);
  void ClearStateAndStopListening(CStateManager& mgr);
  void UpdateSequencesByType(CStateManager& mgr, const SSequenceType& type);
  void ProcessLinkedObjects(CStateManager& mgr, SSequenceInstance& instance);
  bool SequenceIsDone(const SSequenceInstance& instance) const;

  rstl::vector< SSequenceType > mTypes;
  rstl::vector< SSequenceInstance > mInstances;
};
CHECK_SIZEOF(CChoreographerGOC, 0x80);
