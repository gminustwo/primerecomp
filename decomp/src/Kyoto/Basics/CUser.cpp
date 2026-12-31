#include "Kyoto/Basics/CUser.hpp"

#include "Kyoto/FileSystem/NFSUtility.hpp"

CUser::CUser(ESelection selection)
: mMutex(CMutex::kR_No), mId(), mHandle(), mSelection(selection), mState(kST_Closed) {}

CUser::~CUser() { Close(); }

void CUser::Close() {
  mMutex.Lock();
  if (mState == kST_Open) {
    nn::account::CloseUser(mHandle);
    mState = kST_Closed;
  }
  mMutex.Unlock();
}

nn::Result CUser::GetId(nn::account::Uid& id) {
  if (mState != kST_Open) {
    nn::Result result = Open(mSelection);
    if (result.IsFailure()) {
      return result;
    }
  }
  id = mId;
  return nn::Result();
}

nn::Result CUser::Open(ESelection selection) {
  mMutex.Lock();
  nn::Result result;
  if (mState != kST_Open) {
    switch (selection) {
    case kS_Ask: {
      static const nn::account::UserSelectionSettings skSettings = {};
      result = nn::account::ShowUserSelector(&mId, skSettings);
      if (result.IsSuccess()) {
        result = nn::account::OpenUser(&mHandle, mId);
        if (result.IsSuccess()) {
          mState = kST_Open;
        }
      }
      break;
    }
    case kS_Preselected:
      if (nn::account::TryOpenPreselectedUser(&mHandle)) {
        result = nn::account::GetUserId(&mId, mHandle);
        if (result.IsSuccess()) {
          mState = kST_Open;
        }
      }
      break;
    case kS_First: {
      int count;
      nn::account::Uid users[8];
      result = nn::account::ListAllUsers(&count, users, 8);
      if (result.IsSuccess()) {
        mId = users[0];
        result = nn::account::OpenUser(&mHandle, mId);
        if (result.IsSuccess()) {
          mState = kST_Open;
        }
      }
      break;
    }
    }
  }
  mMutex.Unlock();
  return result;
}

nn::Result CUser::GetHandle(nn::account::UserHandle& handle) {
  if (mState != kST_Open) {
    nn::Result result = Open(mSelection);
    if (result.IsFailure()) {
      return result;
    }
  }
  handle = mHandle;
  return nn::Result();
}

CUser::ESelection CUser::GetDefaultSelectionMode() {
  return NFSUtility::is_rom_mounted() ? kS_Preselected : kS_Ask;
}
