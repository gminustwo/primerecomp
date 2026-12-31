#include "Kyoto/Graphics/CRenderSceneCmdHandler.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CRenderJobCommand.hpp"
#include "Kyoto/Graphics/CSceneNodeCommand.hpp"

CRenderSceneCmdHandler::CRenderSceneCmdHandler() : mManager(NEW CRenderManager()) {}

CRenderSceneCmdHandler::~CRenderSceneCmdHandler() {}

bool CRenderSceneCmdHandler::ProcessCommand(const CGraphicsCommand& command) {
  const bool known = CGraphicsServerCmdProc::ProcessCommand(command);
  bool handled = true;
  switch (int(command.GetCommand())) {
  case kGC_BeginFrame: {
    CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
    NRenderUtil::CRenderTimer& timer = mManager->Timer();
    timer.UpdateTimers(context);
    timer.StartTiming(context);
    break;
  }
  case kGC_EndFrame:
    mManager->Timer().StopTiming(CGraphicsServerDevice::DefaultContext());
    break;
  case kGC_CaptureFrame:
  case kGC_PresentFrame:
  case 20: // what it is isn't known
    break;
  case kGC_Scene:
    HandleSceneNodeCommand(static_cast< const CSceneNodeCommand& >(command));
    break;
  case kGC_RenderJob:
    HandleRenderJobCommand(static_cast< const CRenderJobCommand& >(command));
    break;
  default:
    handled = false;
    break;
  }
  return known | handled;
}

void CRenderSceneCmdHandler::HandleSceneNodeCommand(const CSceneNodeCommand& command) {
  switch (command.GetSceneCommand()) {
  case CSceneNodeCommand::kC_CreateScene:
    mManager->BuildScene(*command.GetScene(), command.GetTransferLock(), command.GetBuildGameData());
    break;
  case CSceneNodeCommand::kC_DestroyScene:
    mManager->DestroyScene(*command.GetScene());
    break;
  case CSceneNodeCommand::kC_SyncScene:
    mManager->SyncScene(*command.GetScene(), *command.GetTransitions());
    break;
  case CSceneNodeCommand::kC_SimulateScene:
    mManager->SimulateScene(*command.GetScene(), command.GetTime());
    break;
  case CSceneNodeCommand::kC_CreateSceneNode:
    mManager->AddSceneNode(*command.GetScene(), *command.GetNode(), *command.GetBuilder());
    break;
  case CSceneNodeCommand::kC_DestroySceneNode:
    if (command.GetNode()) {
      mManager->RemoveSceneNode(*command.GetScene(), *command.GetNode());
      break;
    }
    for (const rstl::ncrc_ptr< ISceneNodeHandle >& node : command.GetNodes()) {
      if (node) {
        mManager->RemoveSceneNode(*command.GetScene(), *node);
      }
    }
    break;
  case CSceneNodeCommand::kC_DeliverMsg:
    mManager->DeliverSceneNodeMessage(*command.GetScene(), *command.GetNode(), *command.GetMsg());
    break;
  default:
    break;
  }
}

void CRenderSceneCmdHandler::HandleRenderJobCommand(const CRenderJobCommand& command) {
  switch (command.GetJobCommand()) {
  case CRenderJobCommand::kC_CreateJob:
    mManager->BuildRenderJob(*command.GetJob(), *command.GetBuilder());
    break;
  case CRenderJobCommand::kC_DestroyJob:
    mManager->DestroyRenderJob(*command.GetJob());
    break;
  case CRenderJobCommand::kC_ExecuteJob:
    mManager->ExecuteJob(*command.GetJob(), command.GetScene().get());
    break;
  case CRenderJobCommand::kC_MessageJob:
    mManager->DeliverJobMessage(*command.GetJob(), command.GetMsg());
    break;
  default:
    break;
  }
}

bool CRenderSceneCmdHandler::ShutdownBeforeDevice() {
  const bool done = CGraphicsServerCmdProc::ShutdownBeforeDevice();
  mManager.reset();
  return done;
}

bool CRenderSceneCmdHandler::ProcessDistributedCleanup() {
  return mManager->ProcessSceneNodeGraveyard(0.001f);
}
