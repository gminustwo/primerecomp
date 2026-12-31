#pragma once

#include "Kyoto/Graphics/IRenderSceneNodeCustomData.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class ISceneNodeHandle;

// One thing that the screens want drawn, and the node that draws it. What the id means is up to the node.
class CGuiRenderCommand : public IRenderSceneNodeCustomData {
public:
  CGuiRenderCommand(int id, const rstl::rc_ptr< ISceneNodeHandle >& node);
  ~CGuiRenderCommand() override;
  int GetId() const override { return mId; }

  inline const rstl::rc_ptr< ISceneNodeHandle >& GetNode() const { return mNode; } // the name is a guess

protected:
  int mId;
  rstl::rc_ptr< ISceneNodeHandle > mNode;
};
CHECK_SIZEOF(CGuiRenderCommand, 0x20);
