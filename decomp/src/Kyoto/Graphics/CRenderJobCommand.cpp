#include "Kyoto/Graphics/CRenderJobCommand.hpp"

CRenderJobCommand::CRenderJobCommand() : CGraphicsCommand(kGC_RenderJob), mJobCommand(kC_Invalid) {}

CRenderJobCommand::~CRenderJobCommand() {}

CRenderJobCommand*
CRenderJobCommand::BuildCreateJobCommand(const rstl::ncrc_ptr< IRenderJobHandle >& job,
                                         const rstl::ncrc_ptr< IRenderJobBuilder >& builder) {
  CRenderJobCommand* command = NEW CRenderJobCommand();
  command->mJobCommand = kC_CreateJob;
  command->mJob = job;
  command->mBuilder = builder;
  return command;
}

CRenderJobCommand* CRenderJobCommand::BuildDestroyJobCommand(const rstl::ncrc_ptr< IRenderJobHandle >& job) {
  CRenderJobCommand* command = NEW CRenderJobCommand();
  command->mJobCommand = kC_DestroyJob;
  command->mJob = job;
  return command;
}

CRenderJobCommand* CRenderJobCommand::BuildExecuteJobCommand(const rstl::ncrc_ptr< IRenderJobHandle >& job,
                                                             const rstl::ncrc_ptr< ISceneHandle >& scene) {
  CRenderJobCommand* command = NEW CRenderJobCommand();
  command->mJobCommand = kC_ExecuteJob;
  command->mJob = job;
  command->mScene = scene;
  return command;
}

CRenderJobCommand* CRenderJobCommand::BuildMessageJobCommand(const rstl::ncrc_ptr< IRenderJobHandle >& job,
                                                             const CRenderJobMsg& msg) {
  CRenderJobCommand* command = NEW CRenderJobCommand();
  command->mJobCommand = kC_MessageJob;
  command->mJob = job;
  command->mMsg = msg;
  return command;
}
