#pragma once

#include "Kyoto/Graphics/CFluidSurfaceDynamicsSim.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/CWaterSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CWorldModelRenderable.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMaterialColorData;
class CMaterialIntData;

// The names of the fields are guesses, as are those of the structures without a function of the game's.
class CWaterSceneNodeData : public CRenderSceneNodeData {
public:
  CWaterSceneNodeData(const CWaterSceneNodeCreateData& createData);

  float mTime;
  bool x44_; // nothing here reads it
  bool mUseAsSortPlane;
  SWaterColliders mColliders;
  CColor4f mColor;
  CColor4f mFogColor;
};
CHECK_SIZEOF(CWaterSceneNodeData, 0xb0);

// The shader's data.
struct SWaterSurfaceParams {
  float mTime;
  float mGloss;
  float x8_;
  float mNormalMapRepeats; // over the longer side of the surface
  CVector2f mNormalMapVelocity;
  float x18_;
  float mGloss2;
  CColor4f mColor;
  float x30_;
  float x34_;
  CVector2f mFlowTexelSize;
  CVector2f x40_;
  float x48_;
  float mFlowStrength;
  CVector4f mViewspacePlane;
  CVector3f x60_;
  float x6c_;
  CVector3f mFogColor;
  float mFogDensity;
};
CHECK_SIZEOF(SWaterSurfaceParams, 0x80);

struct SWaterWaveParams {
  struct SWave {
    float x0_;
    float mHeight;
    float mPhase;
    float mFrequency;
  };

  CVector2f mDirections[2]; // the second wave's first
  SWave mWaves[2];
};
CHECK_SIZEOF(SWaterWaveParams, 0x30);

// What changes in the shader's data of the surface.
class CWaterSurfaceData {
public:
  CWaterSurfaceData();
  void SetTime(float time);
  void SetWaterSurfaceDimensions(const CVector2f& size);
  void SetViewspaceWaterPlane(const CVector4f& plane);

  float mNormalMapScale;
  SWaterSurfaceParams* mParams;
};
CHECK_SIZEOF(CWaterSurfaceData, 0x10);

class CWaterWaveSim {
public:
  CWaterWaveSim();
  void SetTime(float time);

  float mSpeeds[2];
  SWaterWaveParams* mParams;
};
CHECK_SIZEOF(CWaterWaveSim, 0x10);

// From one flow map to another: the flow dies down, then the next one starts.
struct SWaterTransitionData {
  SWaterTransitionData(float strength, const SFlowMapUpdateData& update);

  float mTime;
  float mStartStrength;
  SFlowMapUpdateData mUpdate;
};
CHECK_SIZEOF(SWaterTransitionData, 0x3c);

// The surface of water.
class CWaterSceneNode : public CRenderSceneNode {
public:
  CWaterSceneNode(CScene& scene, TNodeId id, const CWaterSceneNodeCreateData& createData,
                  const rstl::ncrc_ptr< CWaterSceneNodeData >& data);
  ~CWaterSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void HandleMsg(CScene& scene, const CSceneNodeMsg& msg) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  static CSceneNodeMsg BuildUpdateFlowTextureMsg(const SFlowMapUpdateData& data);

private:
  typedef rstl::vector< CMaterialData* > TMaterialData;
  class CWaterMaterialInstanceData;

  enum EShaderFlag {
    kSF_Surface = 1 << 0,
    kSF_CameraAbove = 1 << 1,
    kSF_Waves = 1 << 2,
    kSF_FourthPass = 1 << 3,
    kSF_ProjectedLightmap = 1 << 4,
    kSF_RainDrops = 1 << 5,
    kSF_6 = 1 << 6,
    kSF_BakedLightProbes = 1 << 7
  };
  enum ETransition { kT_None, kT_Out, kT_In };

  void ModelReadyCallback(const CWorldModelRenderable& renderable);
  void SetupMaterialData(const CWaterSceneNodeCreateData& createData);
  bool SetupWaveSimMaterialData(const CWaterSceneNodeCreateData& createData, TMaterialData& data);
  void SetupSurfaceParamsData(const SWaterialMaterialCreateData& material, TMaterialData& data);
  void SetupRainDropRippleMaterialData(const CWaterSceneNodeCreateData& createData, TMaterialData& data);
  void SetTime(float time);
  float ColliderFlowImpulse(const CVector4f& impulse);
  CVector4f PlaceColliderInFlowSpace(const CVector4f& collider);
  void UpdateWaterTransition(float dt);
  void UpdateFlowMap(const SFlowMapUpdateData& update);
  void CheckMaterialReadiness();
  void UpdateSurfaceDynamics(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext);
  bool CheckCameraOutsideSimulationUpdateBounds(const NModelLod::CPickParams& params) const;
  CAABox GetWorldBounds() const;
  void SetupViewspacePlaneParams(const CGraphicsDeviceContext& context) const;
  static const CMaterialInstance* GetFogParamsOverride(const CSceneRenderContext& renderContext);

  inline SWaterSurfaceParams* GetSurfaceParams() const;
  inline void StoreCollider(const SWaterColliders::SCollider& collider);

  CAABox mBounds;
  CPlane mPlane; // of the surface, in the model's space
  rstl::single_ptr< CMaterialInstanceData > mFogParams;
  rstl::single_ptr< CWaterMaterialInstanceData > mMaterial;
  CWaterSurfaceData mSurfaceData;
  CWaterWaveSim mWaveSim;
  uint mShaderFlags;
  CMaterialIntData* mShaderFlagsData;
  CMaterialColorData* mProjectedLightmapParams;
  CWorldModelRenderable mRenderable;
  float mCameraHeight; // over the surface
  rstl::optional_object< CVector3f > mUpdateDistances;
  bool mMaterialReady;
  bool mIsSurface;
  bool mReadsScene;
  bool mUseAsSortPlane;
  bool mSortDepthFx;
  uchar mCullMode;
  ETransition mTransitionState;
  rstl::optional_object< SWaterTransitionData > mTransition;
  rstl::optional_object< CFluidSurfaceDynamicsSim > mDynamics;
};
CHECK_SIZEOF(CWaterSceneNode, 0x610);
