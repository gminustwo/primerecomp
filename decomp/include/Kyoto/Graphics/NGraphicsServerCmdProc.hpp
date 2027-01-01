#pragma once

#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

// Tells who wants to know when the graphics server's state changes.
namespace NGraphicsServerCmdProc {
enum EDeviceStatus : uchar { kDS_Unknown0, kDS_Unknown1, kDS_EndFrame, kDS_Shutdown }; // the names are guesses

// The names of the types and fields are guesses, except those of the struct and the hook.
struct SStatusChangedCallback {
  typedef bool (*TCallback)(EDeviceStatus status);

  inline explicit SStatusChangedCallback(TCallback callback) : mCallback(callback) {}
  inline ~SStatusChangedCallback() {}

  rstl::intrusive_list_hook< SStatusChangedCallback, 0, true > mListHook;
  TCallback mCallback;
};
CHECK_SIZEOF(SStatusChangedCallback, 0x18);

void add_status_changed_callback(SStatusChangedCallback* callback);
void remove_status_changed_callback(SStatusChangedCallback* callback);
bool execute_callback(EDeviceStatus status); // whether all of them said yes
} // namespace NGraphicsServerCmdProc
