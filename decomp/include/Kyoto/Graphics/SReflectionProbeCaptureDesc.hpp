#pragma once

#include "Kyoto/Basics/CFilePath.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Tells the tools what a reflection probe is to take a picture of. The names of the fields are guesses.
struct SReflectionProbeCaptureDesc {
  SReflectionProbeCaptureDesc();
  SReflectionProbeCaptureDesc(const rstl::rc_ptr< ISceneNodeHandle >& node, const rstl::string& name,
                              const CGuid& guid, const CVector3f& position, uchar a, uint size, float near, float far);

  rstl::rc_ptr< ISceneNodeHandle > mNode;
  rstl::string mName;
  CGuid mGuid;
  CVector3f mPosition;
  uchar x44_;
  uint mSize;
  float mNear;
  float mFar;
};
CHECK_SIZEOF(SReflectionProbeCaptureDesc, 0x58);

// What of them to take, where to put it, and whom to tell. The names of the fields are guesses.
struct SReflectionProbeCaptureParams {
  typedef void (*TCallback)(const SReflectionProbeCaptureParams& params, void* context);

  SReflectionProbeCaptureParams(const rstl::vector< SReflectionProbeCaptureDesc >& probes, const CFilePath& path,
                                const CGuid& id, TCallback callback, void* context);

  rstl::vector< SReflectionProbeCaptureDesc > mProbes;
  CFilePath mPath;
  CGuid mId;
  TCallback mCallback;
  void* mContext;
};
CHECK_SIZEOF(SReflectionProbeCaptureParams, 0x50);
