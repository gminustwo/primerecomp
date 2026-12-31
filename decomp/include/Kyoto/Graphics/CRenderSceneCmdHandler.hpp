#pragma once

#include "Kyoto/Graphics/CGraphicsServerCmdProc.hpp"
#include "Kyoto/Graphics/CRenderManager.hpp"
#include "rstl/single_ptr.hpp"

class CRenderJobCommand;
class CSceneNodeCommand;

// What the graphics thread does with commands, those for scenes and render jobs included.
class CRenderSceneCmdHandler : public CGraphicsServerCmdProc {
public:
  CRenderSceneCmdHandler();
  ~CRenderSceneCmdHandler() override;

  bool ProcessCommand(const CGraphicsCommand& command) override;
  bool ShutdownBeforeDevice() override;
  bool ProcessDistributedCleanup() override;

private:
  void HandleSceneNodeCommand(const CSceneNodeCommand& command);
  void HandleRenderJobCommand(const CRenderJobCommand& command);

  rstl::single_ptr< CRenderManager > mManager;
};
CHECK_SIZEOF(CRenderSceneCmdHandler, 0x68);
