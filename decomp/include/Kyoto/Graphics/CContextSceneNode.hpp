#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneNode.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CContextSceneNodeCreateData;

// What the game's side leaves for a node that changes how the scene around it is drawn. The fields' names are guesses.
class CContextSceneNodeData {
public:
  CContextSceneNodeData();
  virtual ~CContextSceneNodeData();

  ushort mListId;
  bool mActive;
  uchar xb_;
};
CHECK_SIZEOF(CContextSceneNodeData, 0x10);

// A node that isn't drawn itself. The names of the fields are guesses, except the hook's, which is like that of the
// nodes that are drawn.
class CContextSceneNode : public CSceneNode {
public:
  typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TNodeId;

  CContextSceneNode(TNodeId id, const CContextSceneNodeCreateData& createData,
                    const rstl::ncrc_ptr< CContextSceneNodeData >& data);
  ~CContextSceneNode() override;
  void PullTransferData(CScene& scene) override;
  virtual void Simulate(CScene& scene, float dt);
  virtual void PostPullTransferData(CScene& scene);

  // The names are guesses.
  inline bool IsActive() const { return mActive; }
  inline TNodeId GetId() const { return mId; }
  inline uchar GetGroup() const { return x2d_; } // the name is a guess

  rstl::intrusive_list_hook< CContextSceneNode, 0, true > mSceneListHook;

protected:
  friend class CScene;

  rstl::ncrc_ptr< CContextSceneNodeData > mData;
  TNodeId mId;
  bool mActive;
  uchar x2d_;
  ushort mListId;
  ushort mListIndex; // the scene's
};
CHECK_SIZEOF(CContextSceneNode, 0x38);

namespace NScene {
extern const CContextSceneNode::TNodeId kInvalidContextUniqueId;
}
