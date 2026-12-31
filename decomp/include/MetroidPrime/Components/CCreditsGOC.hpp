#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTextPaneGOC;

// Moves the lines of the credits up the screen, each in a text pane of its style.
class CCreditsGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCreditsGOC);

  CCreditsGOC(SGOComponentInfo& info);
  ~CCreditsGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

private:
  // A line on its way. The names of the fields are guesses.
  struct SEntry {
    inline SEntry() = default;
    inline SEntry(int entry, TUniqueId textPane, float delay)
    : mEntry(entry)
    , mTextPaneId(textPane)
    , mTime(0.f)
    , mDelay(delay)
    , mShown(false)
    , mFullyShown(false) {}

    int mEntry = -1; // -1: none
    TUniqueId mTextPaneId = kInvalidUniqueId;
    float mTime = 0.f;
    float mDelay = 0.f;
    bool mShown = false;
    bool mFullyShown = false; // the next one could start
  };
  enum { kEntryCount = 16, kStyleCount = 3 };

  void StartNextEntry(CStateManager& mgr);
  void DeactivateTextPanes(CStateManager& mgr);
  CTextPaneGOC* TextPane(CStateManager& mgr, TUniqueId id) const;
  void SendEntryEvent(CStateManager& mgr, NScriptMsg::EScriptEvent event, int entry);
  void SetTextPaneTranslation(CTextPaneGOC* textPane, float top, float time);

  TFrameSignal::slot mThinkSlot;
  int mNextEntry;
  SEntry mEntries[kEntryCount];
  int mNextPlace; // in mEntries
  rstl::vector< TUniqueId > mTextPanes[kStyleCount];
  int mNextTextPane[kStyleCount];
  float mSpeed;
};
CHECK_SIZEOF(CCreditsGOC, 0x240);
