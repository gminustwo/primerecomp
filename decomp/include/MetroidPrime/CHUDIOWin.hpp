#pragma once

#include "MetroidPrime/CInterfaceIOWin.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CRenderJobProxy;
class CSimpleGeomSceneNodeCreateData;

// The window of the player's display. The names of the fields and of the enum are guesses.
class CHUDIOWin : public CInterfaceIOWin {
public:
  CHUDIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, const rstl::strong_ptr< CStateManager >& mgr,
            EMessageResult defaultResult);
  ~CHUDIOWin() override;

  static CHUDIOWin* Instance();

  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;
  EMessageResult FrameBegin(CArchitectureQueue& queue) override;
  EMessageResult UpdateRenderState(float dt, CArchitectureQueue& queue) override;

  bool RequestToCapturePreUIScreenShot(const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& geometry);
  bool RequestToReleasePreUIScreenShot();
  bool WaitingForRequestComplete() const;
  void UpdateScreenShotState();

private:
  // Of the picture that is taken before the interface is drawn.
  enum EScreenShotState {
    kSSS_None,
    kSSS_CaptureRequested,
    kSSS_Capture,
    kSSS_CaptureWait,
    kSSS_Ready,
    kSSS_ReleaseRequested,
    kSSS_Release,
    kSSS_ReleaseWait,
    kSSS_Error
  };

  rstl::ncrc_ptr< CRenderJobProxy > mScreenShotJob;
  EScreenShotState mScreenShotState;
  rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData > mScreenShotGeometry;
  int mFramesToWait;
  int x7c_; // nobody sets it
  bool x80_;
};
CHECK_SIZEOF(CHUDIOWin, 0x88);
