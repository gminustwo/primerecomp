#pragma once

#include "Kyoto/Graphics/CGraphicsCommand.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CSceneHandle.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// What the game's thread wants done with a job. The names of the values and fields are guesses.
class CRenderJobCommand : public CGraphicsCommand {
public:
  enum ECommand { kC_Invalid = -1, kC_CreateJob, kC_DestroyJob, kC_ExecuteJob, kC_MessageJob };

  static CRenderJobCommand* BuildCreateJobCommand(const rstl::ncrc_ptr< IRenderJobHandle >& job,
                                                  const rstl::ncrc_ptr< IRenderJobBuilder >& builder);
  static CRenderJobCommand* BuildDestroyJobCommand(const rstl::ncrc_ptr< IRenderJobHandle >& job);
  static CRenderJobCommand* BuildExecuteJobCommand(const rstl::ncrc_ptr< IRenderJobHandle >& job,
                                                   const rstl::ncrc_ptr< ISceneHandle >& scene);
  static CRenderJobCommand* BuildMessageJobCommand(const rstl::ncrc_ptr< IRenderJobHandle >& job,
                                                   const CRenderJobMsg& msg);
  CRenderJobCommand();
  ~CRenderJobCommand() override;

  // The names are guesses.
  inline ECommand GetJobCommand() const { return mJobCommand; }
  inline const rstl::ncrc_ptr< IRenderJobHandle >& GetJob() const { return mJob; }
  inline const rstl::ncrc_ptr< IRenderJobBuilder >& GetBuilder() const { return mBuilder; }
  inline const rstl::ncrc_ptr< ISceneHandle >& GetScene() const { return mScene; }
  inline const CRenderJobMsg& GetMsg() const { return mMsg; }

private:
  ECommand mJobCommand;
  rstl::ncrc_ptr< IRenderJobHandle > mJob;
  rstl::ncrc_ptr< IRenderJobBuilder > mBuilder;
  rstl::ncrc_ptr< ISceneHandle > mScene;
  CRenderJobMsg mMsg;
};
CHECK_SIZEOF(CRenderJobCommand, 0x58);
