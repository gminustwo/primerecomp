#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Graphics/IRenderSceneNodeCustomData.hpp"
#include "Kyoto/Graphics/NGraphicsPerf.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CGraphicsStorageBufferToken;
class CMaterialInstance;
class CMaterialInstanceData;

// How a decal has a node drawn again, with the decal's material. The names of the fields are guesses.
namespace NRenderDecal {
class CDecalForwardRenderCommand : public IRenderSceneNodeCustomData {
public:
  enum { kId = 0xffffc00 };

  CDecalForwardRenderCommand();
  ~CDecalForwardRenderCommand() override;
  int GetId() const override;

  rstl::rc_ptr< CMaterialInstanceData > mMaterial;
  CAABox mBounds;
  bool mSetFrontFace : 1;
};
CHECK_SIZEOF(CDecalForwardRenderCommand, 0x38);

// Writes the triangles that are in a decal's box into a vertex buffer.
class CDecalStreamOutCommand : public CDecalForwardRenderCommand {
public:
  CDecalStreamOutCommand();
  ~CDecalStreamOutCommand() override;

  COBBox mBox;
  CVector4f mPlanes[6]; // of the box, with the normals to the outside
  CVector4f mBasePlane; // the face that the decal is projected from
  CVector4f mOrigin;
  CVector4f mAxisU;
  CVector4f mAxisV;
  uint mDecal; // whose it is, -1 for none
  CRelAngle mAngle; // of the decal around its normal
  rstl::rc_ptr< CMaterialInstanceData > mGeometryMaterial;
  rstl::rc_ptr< CMaterialInstanceData > mGpuParamsMaterial;
};
CHECK_SIZEOF(CDecalStreamOutCommand, 0x138);

// How long finding a decal's place took, in milliseconds. The names are guesses, except the struct's.
struct SDecalTraceStats {
  SDecalTraceStats(float cpuTime, float gpuTime);

  float mCpuTime;
  float mGpuTime;
};

enum EDecalTracePhase { kDTP_Phase0, kDTP_Phase1, kDTP_Count }; // the names are guesses

// Draws the nodes around a line, to find where the graphics processor has a surface for a decal.
class CDecalTraceCommand : public CDecalForwardRenderCommand {
public:
  CDecalTraceCommand();
  ~CDecalTraceCommand() override;

  void BeginStatTracking(CGraphicsDeviceContext& context, EDecalTracePhase phase);
  void EndStatTracking(CGraphicsDeviceContext& context, EDecalTracePhase phase);
  rstl::optional_object< SDecalTraceStats > GetCompletedStats(CGraphicsDeviceContext& context,
                                                              EDecalTracePhase phase) const;

  struct SStatsCollection {
    SStatsCollection();

    float mCpuTime;
    CStopwatch mStopwatch;
    rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile > mProfile;
  };

  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mTarget; // a single pixel
  rstl::single_ptr< CMaterialInstanceData > mParams;   // for the shader that fills the buffer from it
  rstl::ncrc_ptr< CGraphicsStorageBufferToken > mResult;
  CTransform4f mViewToWorld;
  SProjectionState mProjection;
  COBBox mBox;
  SStatsCollection mStats[kDTP_Count];
};
CHECK_SIZEOF(CDecalTraceCommand, 0x130);

class CDecalDynamicForwardRenderCommand : public IRenderSceneNodeCustomData {
public:
  enum { kId = 0xffffc01 };

  CDecalDynamicForwardRenderCommand();
  ~CDecalDynamicForwardRenderCommand() override;
  int GetId() const override;

  const CMaterialInstance* mMaterial;
  CAABox mBounds;
};
CHECK_SIZEOF(CDecalDynamicForwardRenderCommand, 0x28);
} // namespace NRenderDecal
