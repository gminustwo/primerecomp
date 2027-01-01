#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMessageTable;
class COsContext;
class CRenderJobProxy;

// Stops the game while there is an error the player has to know about. Nothing shows it here: Draw is empty. The
// names of the fields are guesses.
class CErrorIOWin : public CIOWin {
public:
  enum EError : int { kE_None = -1 };
  enum EErrorState { kES_None, kES_Shown };
  enum EPendingErrorGoesInFront { kPEGIF_No, kPEGIF_Yes };

  explicit CErrorIOWin(const COsContext& context);
  ~CErrorIOWin() override;

  static int AddExternalError(EError error, uint code, const TFunctorR< void, int >& answered,
                              const TFunctorR< void >& closed);
  static void RemoveExternalError(int id);
  static void LoadExternalErrorMessageTable();

  int AddPendingError(EError error, uint code, const TFunctorR< void, int >& answered,
                      const TFunctorR< void >& closed, EPendingErrorGoesInFront front);
  void RemoveError(int id);

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue, CIOWinUtils& utils) override;
  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;

  void SetErrorState(EErrorState state);
  void ProcessErrorQueue();

private:
  struct SError {
    inline SError() : mError(kE_None), mCode(0), mId(-1), mAnswered(), mClosed() {}
    inline SError(EError error, uint code, int id, const TFunctorR< void, int >& answered,
                  const TFunctorR< void >& closed)
    : mError(error), mCode(code), mId(id), mAnswered(answered), mClosed(closed) {}

    EError mError;
    uint mCode;
    int mId;
    TFunctorR< void, int > mAnswered;
    TFunctorR< void > mClosed;
  };
  CHECK_SIZEOF(SError, 0x50);
  typedef rstl::vector< SError, rstl::tracked_allocator< IAllocator::ECategory(28), IAllocator::EHint(0), 8 > > TErrors;

  rstl::single_ptr< CRenderJobProxy > mRenderJob; // never one
  TErrors mPending;
  CMutex mMutex; // for the queue
  EErrorState mState;
  SError mCurrent;
  int mNextId;
  float mTime; // while an error is shown
  rstl::optional_object< TLockedToken< CMessageTable > > mMessages;

  friend struct SErrorIOWinLayout;
};
CHECK_SIZEOF(CErrorIOWin, 0xd8);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SErrorIOWinLayout {
  CHECK_OFFSETOF(CErrorIOWin, mPending, 0x28);
  CHECK_OFFSETOF(CErrorIOWin, mMutex, 0x38);
  CHECK_OFFSETOF(CErrorIOWin, mCurrent, 0x60);
  CHECK_OFFSETOF(CErrorIOWin, mMessages, 0xb8);
};
#pragma clang diagnostic pop
