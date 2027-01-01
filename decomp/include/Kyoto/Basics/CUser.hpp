#pragma once

#include "Kyoto/Threads/CMutex.hpp"
#include "nn/account.hpp"
#include "types.h"

// The console's user who plays; opened when first asked for.
class CUser {
public:
  enum ESelection {
    kS_Ask,
    kS_Preselected, // the one chosen when the game was started
    kS_First,
  };

  CUser(ESelection selection);
  ~CUser();
  void Close();
  nn::Result GetId(nn::account::Uid& id);
  nn::Result Open(ESelection selection);
  nn::Result GetHandle(nn::account::UserHandle& handle);

  static ESelection GetDefaultSelectionMode();

private:
  enum EState { kST_Open, kST_Closed };

  CMutex mMutex;
  nn::account::Uid mId;
  nn::account::UserHandle mHandle;
  ESelection mSelection;
  EState mState;
};
CHECK_SIZEOF(CUser, 0x50);
