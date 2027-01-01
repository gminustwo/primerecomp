#pragma once

#include "Kyoto/Graphics/IRenderSceneNodeCustomData.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CFourCC;
class ISceneNodeHandle;

// One thing that the game wants drawn, and the node that draws it. What the id means is up to the node.
class CGameRenderCommand : public IRenderSceneNodeCustomData {
public:
  CGameRenderCommand(int id, const rstl::rc_ptr< ISceneNodeHandle >& node);
  // Commands that are sorted by it are drawn in that order.
  CGameRenderCommand(int id, const rstl::rc_ptr< ISceneNodeHandle >& node, int priority);
  ~CGameRenderCommand() override;
  int GetId() const override { return mId; }
  // Whether it is of the class with that id.
  virtual bool GetCastsTo(const CFourCC& id) const { return false; }

  // The names are guesses.
  inline const rstl::rc_ptr< ISceneNodeHandle >& GetNode() const { return mNode; }
  inline int GetPriority() const { return mPriority; }

protected:
  int mId;
  rstl::rc_ptr< ISceneNodeHandle > mNode;
  int mPriority;
};
CHECK_SIZEOF(CGameRenderCommand, 0x28);
