#pragma once

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Who listens to a character's events. The names of the fields are guesses.
class CAnimSignalEvent {
public:
  struct CNode {
    typedef void (*TFunction)(void* data, const CSignalNotifyBase& notify); // guess

    CNode(const TFunction& function, void* data);
    ~CNode();

    TFunction mFunction;
    void* mData;
    CNode* mNext; // now owns it
  };

  CAnimSignalEvent();
  ~CAnimSignalEvent();

  bool AddUserSignal(const FAnimUserNotify& function, void* data);
  bool AddScriptSignal(const FAnimScriptNotify& function, void* data);
  void Destroy();
  SSharedNotifyData* AllocSharedData();

  inline bool HasUserSignals() const { return mUser.get() != nullptr; }
  inline bool HasScriptSignals() const { return mScript.get() != nullptr; }
  inline SSharedNotifyData* GetSharedData() const { return mShared; }
  inline void SignalUser(const CAnimUserNotify& notify) const { Signal(mUser.get(), notify); }
  inline void SignalScript(const CAnimScriptNotify& notify) const { Signal(mScript.get(), notify); }

private:
  static inline void Signal(const CNode* node, const CSignalNotifyBase& notify) {
    for (; node != nullptr; node = node->mNext) {
      node->mFunction(node->mData, notify);
    }
  }

  rstl::single_ptr< CNode > mUser;
  rstl::single_ptr< CNode > mScript;
  SSharedNotifyData* mShared;
};
CHECK_SIZEOF(CAnimSignalEvent, 0x18);
