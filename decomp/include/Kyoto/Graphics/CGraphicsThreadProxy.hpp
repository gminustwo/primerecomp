#pragma once

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Graphics/CGraphicsCommand.hpp"
#include "Kyoto/Graphics/IGraphicsCmdHandler.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsSyncToken;
class IGraphicsContext;

// The graphics thread, for the others.
class CGraphicsThreadProxy {
public:
  // Starts it, once. False when there is no handler or the thread can't start.
  static bool Startup(rstl::single_ptr< IGraphicsCmdHandler >&& handler);
  static bool Shutdown();

  static void AddGraphicsCommand(rstl::single_ptr< CGraphicsCommand >&& command);

  static bool IsRenderThreadReady();
  static bool IsThisRenderThread();
  static bool IsThisMainThread();
  static bool IsRunning();

  static void CreateContext(const rstl::ncrc_ptr< IGraphicsContext >& context);
  static void DeleteContext(const rstl::ncrc_ptr< IGraphicsContext >& context);
  static void UseContext(const rstl::ncrc_ptr< IGraphicsContext >& context);
  static void ResizeContext(const rstl::ncrc_ptr< IGraphicsContext >& context, const CAABox2i& bounds);
  static void SetContextStatus(const rstl::ncrc_ptr< IGraphicsContext >& context, uint status);
  static void SetHardwareState(NHardwareContext::EMode mode, const NHardwareContext::SClockRates& clockRates);

  // Waits until the thread has done everything so far.
  static void FlushRenderQueue();
  static void TickMainThreadMaintenance();
  static void ProcessSyncToken(const rstl::ncrc_ptr< CGraphicsSyncToken >& token);
  static void AddReleaseToBackgroundCommand();
};
