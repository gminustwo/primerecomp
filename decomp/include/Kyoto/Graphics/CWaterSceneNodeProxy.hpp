#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/SWaterialMaterialCreateData.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CSceneProxy;
class CTransform4f;
class CVector3f;
class CWaterSceneNodeData;
class IObjectStore;
class ISceneNodeBuilder;

// The names of the fields are guesses.
class CWaterSceneNodeCreateData {
public:
  // The names are guesses from what each one does.
  enum EFeatureFlag {
    kFF_Surface,
    kFF_Waves,
    kFF_CullFront = 4,
    kFF_CullBack,
    kFF_RainDrops,
    kFF_SortDepthFx,
    kFF_ReadsScene,
    kFF_Dynamics,
    kFF_10,
    kFF_BakedLightProbes,
    kFF_Count
  };
  typedef rstl::enum_bit_field< EFeatureFlag, ushort, kFF_Count > TFeatureFlags;

  CWaterSceneNodeCreateData(const CRenderSceneNodeCreateData& base, IObjectStore& store, const CObjectId& model,
                            const CObjectId& requester, const SWaterialMaterialCreateData& material,
                            const NBakedLighting::SAtlasLookup& atlas,
                            const rstl::reserved_vector< CAABox2i, 8 >& simulationRects, TFeatureFlags features);

  CRenderSceneNodeCreateData mBase;
  IObjectStore* mStore;
  CObjectId mModel;
  CObjectId mRequester;
  SWaterialMaterialCreateData mMaterial;
  NBakedLighting::SAtlasLookup mAtlas;
  rstl::reserved_vector< CAABox2i, 8 > mSimulationRects;
  TFeatureFlags mFeatures;
};
CHECK_SIZEOF(CWaterSceneNodeCreateData, 0x1d8);
CHECK_OFFSETOF(CWaterSceneNodeCreateData, mAtlas, 0x140);
CHECK_OFFSETOF(CWaterSceneNodeCreateData, mFeatures, 0x1d4);

// Another texture for the way the water flows. The names of the fields are guesses.
struct SFlowMapUpdateData {
  SFlowMapUpdateData(const CObjectId& texture, float force, float strength, float stepsPerSecond, float duration,
                     const CObjectId& requester, int storeId);

  CObjectId mTexture;
  float mForce;
  float mStrength;
  float mStepsPerSecond;
  float mDuration;
  CObjectId mRequester;
  int mStoreId;
};
CHECK_SIZEOF(SFlowMapUpdateData, 0x34);

struct SWaterTransitionState {
  rstl::optional_object< CColor4f > mColor;
  rstl::optional_object< CColor4f > mFogColor;
};
CHECK_SIZEOF(SWaterTransitionState, 0x28);

// What is in the water since the last frame. The names are guesses.
struct SWaterColliders {
  struct SCollider {
    inline SCollider() : mPosition(CVector4f::skZeroVector), mImpulse(CVector4f::skZeroVector) {}

    CVector4f mPosition; // and the radius
    CVector4f mImpulse;
  };

  inline SWaterColliders() : mCount(0) {}

  uint mCount;
  SCollider mColliders[2];
};
CHECK_SIZEOF(SWaterColliders, 0x44);

// The surface of water. The names of the fields are guesses.
class CWaterSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CWaterSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                     const CWaterSceneNodeCreateData& createData, const CTransform4f& xf, bool active);
  CWaterSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                       const CWaterSceneNodeCreateData& createData, const rstl::ncrc_ptr< CWaterSceneNodeData >& data,
                       const CTransform4f& xf, bool active);
  ~CWaterSceneNodeProxy() override;
  void PushTransferData() override;

  void ClearColliders();
  void AddCollider(const CVector3f& position, float radius); // the two largest ones count
  void SetFlowMapData(const SFlowMapUpdateData& data);
  void SetTransitionState(const SWaterTransitionState& state);
  SWaterTransitionState GetTransitionState() const;
  void SetOpacityMultiplier(float multiplier);
  void ResetOpacityMultiplier();

  // The names are guesses.
  inline void SetTime(float time) { mTime = time; }
  inline void SetUseAsSortPlane(bool use) { mUseAsSortPlane = use; }
  inline void SetCameraClamp(bool clamp) { x9c_ = clamp; } // of a curtain of water

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  float mTime;
  bool x9c_;
  bool mUseAsSortPlane;
  SWaterColliders mColliders;
  CColor4f mColor;
  float mOpacityMultiplier;
  CColor4f mFogColor;
};
CHECK_SIZEOF(CWaterSceneNodeProxy, 0x108);
