#include "Kyoto/Graphics/CLavaSurfaceSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CLavaSurfaceSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

CLavaSurfaceSceneNodeProxy::FBuilder CLavaSurfaceSceneNodeProxy::spBuilder = &CLavaSurfaceSceneNodeProxy::Build;

CLavaSurfaceSceneNodeCreateData::CLavaSurfaceSceneNodeCreateData(
    const CRenderSceneNodeCreateData& data, IObjectStore* store, const CObjectId& areaId, const CObjectId& model,
    float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11,
    const rstl::reserved_vector< CAABox2i, 8 >& simulationRects)
: mBase(data)
, mStore(store)
, mAreaId(areaId)
, mModel(model)
, x30_(f1)
, x34_(f2)
, mStepsPerSecond(f3)
, x3c_(f4)
, x40_(f5)
, x44_(f6)
, x48_(f7)
, x4c_(f8)
, x50_(f9)
, x54_(f10)
, x58_(f11)
, mSimulationRects(simulationRects) {}

CLavaSurfaceSceneNodeData::CLavaSurfaceSceneNodeData() {}

CLavaSurfaceSceneNodeProxy* CLavaSurfaceSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                              const CLavaSurfaceSceneNodeCreateData& createData,
                                                              const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CLavaSurfaceSceneNode, CLavaSurfaceSceneNodeCreateData,
                                            CLavaSurfaceSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData > data = rstl::make_ncrc_ptr< CLavaSurfaceSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CLavaSurfaceSceneNodeProxy(scene, builder, data, xf, active);
}

CLavaSurfaceSceneNodeProxy::~CLavaSurfaceSceneNodeProxy() {}

CLavaSurfaceSceneNodeProxy::CLavaSurfaceSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                       const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                       const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData >& data,
                                                       const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active) {}

void CLavaSurfaceSceneNodeProxy::AddCollider(const CVector3f& position, float radius) {
  int index;
  if (mSurface.mColliderCount == 0) {
    index = 0;
    mSurface.mColliderCount = 1;
  } else if (mSurface.mColliderCount == 1) {
    index = 1;
    mSurface.mColliderCount = 2;
  } else if (mSurface.mColliders[0].mPosition.GetW() < radius) {
    index = 0;
  } else if (mSurface.mColliders[1].mPosition.GetW() < radius) {
    index = 1;
  } else {
    return;
  }
  mSurface.mColliders[index].mPosition = CVector4f(position.GetX(), position.GetY(), position.GetZ(), radius);
}

void CLavaSurfaceSceneNodeProxy::ClearColliders() { mSurface.ClearColliders(); }

void CLavaSurfaceSceneNodeProxy::SetSurfaceHighlightInfo(const CVector3f& position, float radius, float falloff,
                                                         float strength) {
  mSurface.mHighlightPosition = position;
  mSurface.mHighlightRadius = radius;
  mSurface.mHighlightFalloff = falloff;
  mSurface.mHighlightStrength = strength;
}

const CVector3f& CLavaSurfaceSceneNodeProxy::GetSurfaceHighlightPosition() const {
  return mSurface.mHighlightPosition;
}

void CLavaSurfaceSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CLavaSurfaceSceneNodeData* >(GetSharedData())->mSurface = mSurface;
    mSurface.ClearColliders();
  }
}
