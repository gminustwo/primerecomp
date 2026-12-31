#pragma once

#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

// What a camera's node is made from: nothing, the name isn't kept.
class CCameraSceneNodeCreateData {
public:
  CCameraSceneNodeCreateData(const char* name);
};

// What goes from a camera's proxy to its node.
class CCameraSceneNodeData {
public:
  // The names are guesses from the constant with both.
  enum EFlag { kF_Cull, kF_Draw, kF_Count = 3 };
  typedef rstl::enum_bit_field< EFlag, uchar, kF_Count > TFlags;

  CCameraSceneNodeData();

  static const TFlags skCullAndDrawFlags;

  bool mActive;
  CTransform4f mCameraToWorld;
  SProjectionState mProjectionState;
  TFlags mFlags;
};
CHECK_SIZEOF(CCameraSceneNodeData, 0x5c);
CHECK_OFFSETOF(CCameraSceneNodeData, mFlags, 0x58);
