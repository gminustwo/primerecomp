#pragma once

#include "Kyoto/Graphics/CSkinnedModelSceneNodeData.hpp"
#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// What the game passes on to the node, with what Prime 1 adds. The names of the fields are guesses.
class CSkinnedModelSceneNodeDataMP1 : public CSkinnedModelSceneNodeData {
public:
  CSkinnedModelSceneNodeDataMP1();
  ~CSkinnedModelSceneNodeDataMP1() override;

  rstl::optional_object< CVector3f > mProbePosition;
  bool xdc_;
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > mSurfaceData;
  signed char mSurfaceState;
};
CHECK_SIZEOF(CSkinnedModelSceneNodeDataMP1, 0xf8);
