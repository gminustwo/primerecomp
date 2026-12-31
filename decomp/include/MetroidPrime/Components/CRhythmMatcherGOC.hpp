#pragma once

#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/deque.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class ISlot;

class CRhythmMatcherGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRhythmMatcherGOC);

  CRhythmMatcherGOC(SGOComponentInfo& info);
  ~CRhythmMatcherGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Press(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Release(CStateManager& mgr, const CScriptMsg& msg);

  void RetronomePreEventCallback(NAxal::EEventType type, uint number, const NAxal::SRetronomeBeatSettings& settings);

  void RetronomePostEventCallback(NAxal::EEventType type, uint number, const NAxal::SRetronomeBeatSettings& settings);

  void OpenTimeWindow(CStateManager& mgr);

  void CloseTimeWindow(CStateManager& mgr);

  float GetMatcherTime(const CStateManager& mgr) const;

  bool IsRelevantEvent(NAxal::EEventType type, uint number) const;

private:
  // While it is open, a press counts.
  struct STimeWindow {
    inline STimeWindow(float start)
    : mStart(start)
    , mPressed(false) {}

    float mStart; // the names are guesses
    bool mPressed;
  };

  CStateManager* mStateManager;
  TUniqueId mSound;
  rstl::single_ptr< ISlot > mPreEventSlot;
  rstl::single_ptr< ISlot > mPostEventSlot;
  bool mListening;
  rstl::deque< STimeWindow > mWindows;
};
CHECK_SIZEOF(CRhythmMatcherGOC, 0xc0);
