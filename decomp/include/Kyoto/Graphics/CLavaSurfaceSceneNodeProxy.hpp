#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class IObjectStore;

// What the scene is told about the surface of lava. The names of the fields are guesses.
class CLavaSurfaceSceneNodeCreateData {
public:
  CLavaSurfaceSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore* store,
                                  const CObjectId& areaId, const CObjectId& model, float f1, float f2, float f3,
                                  float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11,
                                  const rstl::reserved_vector< CAABox2i, 8 >& simulationRects);

  CRenderSceneNodeCreateData mBase;
  IObjectStore* mStore;
  CObjectId mAreaId;
  CObjectId mModel;
  float x30_;
  float x34_;
  float mStepsPerSecond;
  float x3c_;
  float x40_;
  float x44_;
  float x48_;
  float x4c_;
  float x50_;
  float x54_;
  float x58_;
  rstl::reserved_vector< CAABox2i, 8 > mSimulationRects;
};
CHECK_SIZEOF(CLavaSurfaceSceneNodeCreateData, 0xe0);

// What moves and lights the surface. The names of the fields are guesses.
struct SLavaSurfaceDynamicData {
  struct SCollider {
    CVector4f mPosition; // and the radius
    CVector4f mImpulse;
  };

  inline SLavaSurfaceDynamicData()
  : mTime(0.f)
  , mColliderCount(0)
  , mHighlightPosition(0.f, 0.f, 0.f)
  , mHighlightStrength(0.f)
  , mHighlightRadius(4.f)
  , mHighlightFalloff(0.f) {
    ClearColliders();
  }

  inline void ClearColliders() {
    mColliderCount = 0;
    for (SCollider& collider : mColliders) {
      collider.mPosition = CVector4f(0.f, 0.f, 0.f, 0.f);
      collider.mImpulse = CVector4f(0.f, 0.f, 0.f, 0.f);
    }
  }

  float mTime;
  int mColliderCount;
  SCollider mColliders[2];
  CVector3f mHighlightPosition;
  float mHighlightStrength;
  float mHighlightRadius;
  float mHighlightFalloff;
};
CHECK_SIZEOF(SLavaSurfaceDynamicData, 0x60);

// What the game's side leaves for the node.
class CLavaSurfaceSceneNodeData : public CRenderSceneNodeData {
public:
  CLavaSurfaceSceneNodeData();

  SLavaSurfaceDynamicData mSurface;
};
CHECK_SIZEOF(CLavaSurfaceSceneNodeData, 0xa0);

// The surface of lava, for the game's side.
class CLavaSurfaceSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  typedef CLavaSurfaceSceneNodeProxy* (*FBuilder)(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                  const CLavaSurfaceSceneNodeCreateData& createData,
                                                  const CTransform4f& xf, bool active);

  static CLavaSurfaceSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                           const CLavaSurfaceSceneNodeCreateData& createData, const CTransform4f& xf,
                                           bool active);
  CLavaSurfaceSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                             const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData >& data, const CTransform4f& xf,
                             bool active);
  ~CLavaSurfaceSceneNodeProxy() override;
  void PushTransferData() override;

  // The two largest are kept until the next picture.
  void AddCollider(const CVector3f& position, float radius);
  void ClearColliders();
  void SetSurfaceHighlightInfo(const CVector3f& position, float radius, float falloff, float strength);
  const CVector3f& GetSurfaceHighlightPosition() const;
  inline void SetTime(float time) { mSurface.mTime = time; } // the name is a guess

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  static FBuilder spBuilder;

private:
  SLavaSurfaceDynamicData mSurface;
};
CHECK_SIZEOF(CLavaSurfaceSceneNodeProxy, 0xf8);
