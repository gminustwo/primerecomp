#pragma once

#include "types.h"

// The names of the values and fields are guesses.
class CGraphicsSyncToken {
public:
  enum EStatus { kS_Pending, kS_Handled };

  CGraphicsSyncToken();

  void SetStatus(EStatus status);
  void WaitUntilHandled() const;

private:
  volatile int mStatus;
};
CHECK_SIZEOF(CGraphicsSyncToken, 0x4);
