#pragma once

#include "Kyoto/Graphics/CGraphicsCommand.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CScene;
class CSceneNodeTransitions;
class CSceneTransferLock;
class ISceneGameData;
class ISceneHandle;
class ISceneNodeBuilder;
class ISceneNodeHandle;

// What the game's thread wants done with a scene. The names of the values and fields are guesses.
class CSceneNodeCommand : public CGraphicsCommand {
public:
  enum ECommand {
    kC_Invalid = -1,
    kC_CreateScene,
    kC_DestroyScene,
    kC_SyncScene,
    kC_SimulateScene,
    kC_CreateSceneNode,
    kC_DestroySceneNode, // one, or all of a list
    kC_DeliverMsg,
  };

  static CSceneNodeCommand* BuildCreateSceneCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                    const rstl::ncrc_ptr< CSceneTransferLock >& lock,
                                                    ISceneGameData* (*buildGameData)(CScene&));
  static CSceneNodeCommand* BuildDestroySceneCommand(const rstl::ncrc_ptr< ISceneHandle >& scene);
  static CSceneNodeCommand* BuildSyncSceneCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                  const rstl::ncrc_ptr< CSceneNodeTransitions >& transitions);
  static CSceneNodeCommand* BuildSimulateSceneCommand(const rstl::ncrc_ptr< ISceneHandle >& scene, float dt);
  static CSceneNodeCommand* BuildCreateSceneNodeCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                        const rstl::ncrc_ptr< ISceneNodeHandle >& node,
                                                        const rstl::auto_ptr< ISceneNodeBuilder >& builder);
  static CSceneNodeCommand* BuildDestroySceneNodeCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                         const rstl::ncrc_ptr< ISceneNodeHandle >& node);
  static CSceneNodeCommand*
  BuildBatchDestroySceneNodeCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                    const rstl::vector< rstl::ncrc_ptr< ISceneNodeHandle > >& nodes);
  static CSceneNodeCommand* BuildDeliverMsgSceneNodeCommand(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                            const rstl::ncrc_ptr< ISceneNodeHandle >& node,
                                                            const CSceneNodeMsg& msg);
  CSceneNodeCommand();
  ~CSceneNodeCommand() override;

  // The names are guesses.
  inline ECommand GetSceneCommand() const { return mSceneCommand; }
  inline const rstl::ncrc_ptr< ISceneHandle >& GetScene() const { return mScene; }
  inline const rstl::ncrc_ptr< ISceneNodeHandle >& GetNode() const { return mNode; }
  inline const rstl::optional_object< CSceneNodeMsg >& GetMsg() const { return mMsg; }
  inline const rstl::vector< rstl::ncrc_ptr< ISceneNodeHandle > >& GetNodes() const { return mNodes; }
  inline const rstl::auto_ptr< ISceneNodeBuilder >& GetBuilder() const { return mBuilder; }
  inline const rstl::ncrc_ptr< CSceneTransferLock >& GetTransferLock() const { return mTransferLock; }
  inline ISceneGameData* (*GetBuildGameData() const)(CScene&) { return mBuildGameData; }
  inline const rstl::ncrc_ptr< CSceneNodeTransitions >& GetTransitions() const { return mTransitions; }
  inline float GetTime() const { return mTime; }

private:
  ECommand mSceneCommand;
  rstl::ncrc_ptr< ISceneHandle > mScene;
  rstl::ncrc_ptr< ISceneNodeHandle > mNode;
  rstl::optional_object< CSceneNodeMsg > mMsg;
  rstl::vector< rstl::ncrc_ptr< ISceneNodeHandle > > mNodes;
  rstl::auto_ptr< ISceneNodeBuilder > mBuilder;
  rstl::ncrc_ptr< CSceneTransferLock > mTransferLock;
  ISceneGameData* (*mBuildGameData)(CScene&);
  rstl::ncrc_ptr< CSceneNodeTransitions > mTransitions;
  float mTime;
};
CHECK_SIZEOF(CSceneNodeCommand, 0xa0);
