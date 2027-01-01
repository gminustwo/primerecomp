#pragma once

#include "types.h"

class IObj;

// Where a loader puts the object it makes, and how far it is.
class CObjectContainer {
public:
  // How far the loading is; the names are guesses.
  enum ELoadStatus : signed char {
    kLS_None = 0,
    kLS_Queued = 1,
    kLS_Unloading = 7,
    kLS_Done = 8,
  };
  // The names are guesses.
  enum ELoadResult : signed char { kLR_None, kLR_Success, kLR_Failure };
  enum EObjectFailureCause : signed char {
    kOFC_None,
    kOFC_NoStore = 1,
    kOFC_NoReader = 4,
    kOFC_NoLoader = 5,
    kOFC_LoaderFailed = 6,
  };

  explicit CObjectContainer(IObj* object);
  ~CObjectContainer();

  void SetSuccess();
  // These two return what it was before.
  ELoadStatus SetLoadStatus(ELoadStatus status);
  ELoadResult SetLoadResult(ELoadResult result);
  void SetFailure(EObjectFailureCause cause);

  // The names of these are guesses.
  inline IObj* GetObject() const { return mObject; }
  inline void SetObject(IObj* object) { mObject = object; }
  inline ELoadStatus GetLoadStatus() const { return ELoadStatus(mLoadStatus); }
  inline ELoadResult GetLoadResult() const { return ELoadResult(mLoadResult); }
  inline EObjectFailureCause GetFailureCause() const { return EObjectFailureCause(mFailureCause); }

private:
  IObj* mObject;
  short mLoadStatus;
  signed char mLoadResult;
  signed char mFailureCause;
};
CHECK_SIZEOF(CObjectContainer, 0x10);
