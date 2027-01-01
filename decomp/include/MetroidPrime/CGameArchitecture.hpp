#pragma once

#include "Kyoto/Graphics/CFrameTimingRenderJob.hpp"
#include "Kyoto/Graphics/CGraphicsContextProxy.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "MetroidPrime/CGameArchitectureOptions.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameDrawState.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NProductionMetrics.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class COsContext;

// The program from its start to its end. The names of the fields are guesses.
class CGameArchitecture {
public:
  explicit CGameArchitecture(COsContext& context);
  ~CGameArchitecture();

  void Run();

private:
  bool CreateGraphicsContexts();
  static void MemoryErrorCallback(int error, void* context);
  void Update();
  void Render();
  void MemoryThink();
  void RenderContent(const CGameDrawState& state);

  COsContext& mContext;
  CGameArchitectureOptions mOptions;
  rstl::ncrc_ptr< CGameGlobalObjects > mGlobals;
  rstl::ncrc_ptr< CGraphicsContextProxy > mGraphics;
  rstl::single_ptr< CGameArchitectureSupport > mSupport;
  rstl::reserved_vector< CGameDrawState, 1 > mDrawStates;
  bool x94_;
  rstl::single_ptr< CRenderJobProxy > mTimingJob;
  rstl::ncrc_ptr< CFrameTimingRenderJob::STimingData > mTiming;
  rstl::single_ptr< NProductionMetrics::CContainer > mMetrics;
  rstl::single_ptr< CRenderJobProxy > mSimpleJob;
};
CHECK_SIZEOF(CGameArchitecture, 0xc0);
