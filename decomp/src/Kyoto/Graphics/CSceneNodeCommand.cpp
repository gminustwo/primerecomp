#include "Kyoto/Graphics/CSceneNodeCommand.hpp"

#include "Kyoto/Graphics/CSceneHandle.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CSceneNodeTransitions.hpp"
#include "Kyoto/Graphics/CSceneTransferLock.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"

CSceneNodeCommand::CSceneNodeCommand()
: CGraphicsCommand(kGC_Scene), mSceneCommand(kC_Invalid), mBuildGameData(nullptr), mTime(0.0f) {}

CSceneNodeCommand::~CSceneNodeCommand() {}

CSceneNodeCommand*
CSceneNodeCommand::BuildCreateSceneCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                           const rstl::ncrc_ptr< CSceneTransferLock >& lock,
                                           ISceneGameData* (*buildGameData)(CScene&)) {
  CSceneNodeCommand* command = NEW CSceneNodeCommand();
  command->mSceneCommand = kC_CreateScene;
  command->mScene = scene;
  command->mTransferLock = lock;
  command->mBuildGameData = buildGameData;
  return command;
}

CSceneNodeCommand* CSceneNodeCommand::BuildDestroySceneCommand(const rstl::ncrc_ptr< ISceneHandle >& scene) {
  CSceneNodeCommand* command = NEW CSceneNodeCommand();
  command->mSceneCommand = kC_DestroyScene;
  command->mScene = scene;
  return command;
}

CSceneNodeCommand*
CSceneNodeCommand::BuildSyncSceneCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                         const rstl::ncrc_ptr< CSceneNodeTransitions >& transitions) {
  CSceneNodeCommand* command = NEW CSceneNodeCommand();
  command->mSceneCommand = kC_SyncScene;
  command->mScene = scene;
  command->mTransitions = transitions;
  return command;
}

CSceneNodeCommand* CSceneNodeCommand::BuildSimulateSceneCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                                float dt) {
  CSceneNodeCommand* command = NEW CSceneNodeCommand();
  command->mSceneCommand = kC_SimulateScene;
  command->mScene = scene;
  command->mTime = dt;
  return command;
}

CSceneNodeCommand*
CSceneNodeCommand::BuildCreateSceneNodeCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                               const rstl::ncrc_ptr< ISceneNodeHandle >& node,
                                               const rstl::auto_ptr< ISceneNodeBuilder >& builder) {
  CSceneNodeCommand* command = NEW CSceneNodeCommand();
  command->mSceneCommand = kC_CreateSceneNode;
  command->mScene = scene;
  command->mNode = node;
  command->mBuilder = builder;
  return command;
}

CSceneNodeCommand*
CSceneNodeCommand::BuildDestroySceneNodeCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                const rstl::ncrc_ptr< ISceneNodeHandle >& node) {
  CSceneNodeCommand* command = NEW CSceneNodeCommand();
  command->mSceneCommand = kC_DestroySceneNode;
  command->mScene = scene;
  command->mNode = node;
  return command;
}

CSceneNodeCommand* CSceneNodeCommand::BuildBatchDestroySceneNodeCommand(
    const rstl::ncrc_ptr< ISceneHandle >& scene, const rstl::vector< rstl::ncrc_ptr< ISceneNodeHandle > >& nodes) {
  CSceneNodeCommand* command = NEW CSceneNodeCommand();
  command->mSceneCommand = kC_DestroySceneNode;
  command->mScene = scene;
  command->mNodes = nodes;
  return command;
}

CSceneNodeCommand*
CSceneNodeCommand::BuildDeliverMsgSceneNodeCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                   const rstl::ncrc_ptr< ISceneNodeHandle >& node,
                                                   const CSceneNodeMsg& msg) {
  CSceneNodeCommand* command = NEW CSceneNodeCommand();
  command->mSceneCommand = kC_DeliverMsg;
  command->mScene = scene;
  command->mNode = node;
  command->mMsg = msg;
  return command;
}
