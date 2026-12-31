#pragma once

#include "MetroidPrime/CStateManagerIOWin.hpp"
#include "rstl/single_ptr.hpp"

class CRenderJobProxy;

// The window of a user interface: what is flat first, then what has depth.
class CInterfaceIOWin : public CStateManagerIOWin {
public:
  CInterfaceIOWin(const rstl::string& name, const rstl::ncrc_ptr< CGameStateManager >& gameState,
                  const rstl::strong_ptr< CStateManager >& mgr, EMessageResult defaultResult);
  ~CInterfaceIOWin() override;

  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;

protected:
  rstl::single_ptr< CRenderJobProxy > mRenderJob; // the name is a guess
};
CHECK_SIZEOF(CInterfaceIOWin, 0x50);
