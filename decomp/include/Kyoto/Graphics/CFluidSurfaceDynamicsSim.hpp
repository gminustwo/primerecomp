#pragma once

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/CMaterialInstanceData_PassThrough.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CMaterialTextureData;
class CSceneRenderContext;

namespace NFluidSurfaceDynamicsSim {

struct SFluidDynamicsCollider {
  CVector4f mPosition; // and the radius
  CVector4f mImpulse;
};

// What moves the fluid until the next step.
struct SFluidDynamicsCollisionInfo {
  void Clear();

  SFluidDynamicsCollider mColliders[2];
};

} // namespace NFluidSurfaceDynamicsSim

// The shader's.
struct SFluidDynamicsParams {
  inline SFluidDynamicsParams()
  : mTexelStep(CVector4f::skZeroVector), mSimulation(CVector4f::skZeroVector) {
    for (NFluidSurfaceDynamicsSim::SFluidDynamicsCollider& collider : mCollision.mColliders) {
      collider.mPosition = CVector4f::skZeroVector;
      collider.mImpulse = CVector4f::skZeroVector;
    }
  }

  NFluidSurfaceDynamicsSim::SFluidDynamicsCollisionInfo mCollision;
  CVector4f mTexelStep;
  CVector4f mSimulation;
};
CHECK_SIZEOF(SFluidDynamicsParams, 0x60);

// The surface of a fluid, moved by what collides with it: every step is drawn from the last one's textures.
class CFluidSurfaceDynamicsSim {
public:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
  typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;

  // The names of the fields are guesses.
  struct SSurfaceDynamicsTarget {
    TFrameBuffer mFrameBuffer;
    TTexture mState0;
    TTexture mState1;
    TTexture mState2;
    TTexture mDensity;
  };

  CFluidSurfaceDynamicsSim();

  void BuildDynamicsMaterial(const CMaterialTextureData* flowBoundary, float x0xd8, float x0xdc, float stepsPerSecond,
                             bool keepInitialDensity);
  void UpdateDynamicsMaterial(const CMaterialTextureData* flowBoundary, float x0xdc, float stepsPerSecond);
  void SetSimulationRects(const rstl::reserved_vector< CAABox2i, 8 >& rects, const CVector2i& size);
  void StoreCollision(const CVector4f& position, const CVector4f& impulse);
  void SetTime(float time);
  const TTexture Update(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext, bool initial);
  static const TTexture& GetNeutralDensityTexture();

  // The names are guesses.
  inline bool HasInitialDensity() const { return mInitialDensity.get() != nullptr; }
  inline uint GetWidth() const { return mWidth; }
  inline uint GetHeight() const { return mHeight; }

private:
  void InitSimulationScissorState(rstl::reserved_vector< SScissorTestState, 8 >& scissors,
                                  const rstl::reserved_vector< CAABox2i, 8 >& rects, const CVector2i& size);
  void InitializeSurfaceDynamics(CGraphicsDeviceContext& context);
  static CVector4f ComputeTexelStepSizes(const SSurfaceDynamicsTarget& target);

  inline void DrawSimulationRects(CGraphicsDeviceContext& context);
  inline void BindState(const SSurfaceDynamicsTarget& target);
  inline CVector4f GetSimulationParams() const;

  // Adds the texture that says where the fluid ends. The name is a guess.
  class CDynamicsMaterialInstanceData : public CMaterialInstanceData_PassThrough {
  public:
    inline CDynamicsMaterialInstanceData(const rstl::ncrc_ptr< CMaterialInstanceData >& data,
                                         const CMaterialTextureData* flowBoundary);
    bool IsReady() const override;
    const CMaterialTextureData* GetTextureData(EMaterialDataId id) const override;

    const CMaterialTextureData* mFlowBoundary;
  };
  CHECK_SIZEOF(CDynamicsMaterialInstanceData, 0x38);

  rstl::array< SSurfaceDynamicsTarget, 2 > mTargets; // the last step's and the next one's
  TFrameBuffer mBlendFrameBuffer;
  TTexture mBlendedDensity; // of the last two steps
  TTexture mInitialDensity;
  rstl::single_ptr< CDynamicsMaterialInstanceData > mMaterial;
  float xd8_;
  float xdc_;
  float mStepsPerSecond;
  float mSteps; // that are due
  float mTime;
  float mTimeStep;
  uint mStepCount;
  uint mWidth;
  uint mHeight;
  SFluidDynamicsParams mParams; // only the collisions are used
  uint mColliderCount;
  rstl::reserved_vector< SScissorTestState, 8 > mScissors;
  int mUpdatesUntilReset;
  bool mReset;
};
CHECK_SIZEOF(CFluidSurfaceDynamicsSim, 0x390);
