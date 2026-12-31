#pragma once

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "MetroidPrime/NGameAuxRenderJob.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Draws tasks over the picture that goes to the screen.
class CGameAuxRenderJob : public IRenderJob {
public:
  enum EMsg { kM_ClearTasks, kM_AddTask, kM_ExecTask }; // the names are guesses

  CGameAuxRenderJob();
  ~CGameAuxRenderJob() override;
  void Execute(CRenderManager& manager, CScene* scene) override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;

private:
  rstl::vector< rstl::ncrc_ptr< NGameAuxRenderJob::ITask > > mTasks;
};
CHECK_SIZEOF(CGameAuxRenderJob, 0x18);
