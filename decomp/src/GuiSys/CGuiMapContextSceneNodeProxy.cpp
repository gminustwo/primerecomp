#include "GuiSys/CGuiMapContextSceneNodeProxy.hpp"

#include "GuiSys/CGuiMapContextSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/NContainerUtils.hpp"

typedef CTemplatedContextNodeBuilder< CGuiMapContextSceneNode, CGuiMapContextSceneNodeCreateData,
                                      CGuiMapContextSceneNodeData >
    CGuiMapContextSceneNodeBuilder;

CGuiMapContextSceneNodeCreateData::CGuiMapContextSceneNodeCreateData(const char* name, IObjectStore* store,
                                                                     const TIcons& icons, const char* texture,
                                                                     const CColor4f& xc0, const CColor4f& xd0,
                                                                     const CVector3f& xe0)
: CContextSceneNodeCreateData(name)
, mStore(store)
, mIcons(icons)
, mTexture(texture)
, xc0_(xc0)
, xd0_(xd0)
, xe0_(xe0) {}

CGuiMapContextSceneNodeData::CGuiMapContextSceneNodeData() {}

CGuiMapContextSceneNodeProxy*
CGuiMapContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                    const CGuiMapContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CGuiMapContextSceneNodeData > data = rstl::make_ncrc_ptr< CGuiMapContextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CGuiMapContextSceneNodeBuilder(createData, data));
  return new CGuiMapContextSceneNodeProxy(scene, builder, data, active, priority);
}

CGuiMapContextSceneNodeProxy::~CGuiMapContextSceneNodeProxy() {}

CGuiMapContextSceneNodeProxy::CGuiMapContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                           const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                           const rstl::ncrc_ptr< CGuiMapContextSceneNodeData >& data,
                                                           bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CGuiMapContextSceneNodeProxy::ResetWorldCount(int count) {
  mRenderData.mWorldsVisited.resize(ulong(long(count)), false);
}

void CGuiMapContextSceneNodeProxy::ResetAreaCount(int count) {
  if (count <= 0) {
    return;
  }
  mRenderData.mAreasVisible.resize(ulong(long(count)), true);
  mRenderData.mAreasVisited.resize(ulong(long(count)), false);
  if (NGuiMapFormat::CMappableObjectData* objects = mRenderData.mObjectData.get()) {
    const ulong doors = ulong(long(objects->ReleaseDoorInstanceData().size()));
    mRenderData.mDoorsVisible.resize(doors, false);
    mRenderData.mDoorsVisited.resize(doors, false);
    mRenderData.mDoorsMissile.resize(doors, false);
  }
}

void CGuiMapContextSceneNodeProxy::ClearVisibleAreas() { mRenderData.mAreasVisible.fill(false); }

void CGuiMapContextSceneNodeProxy::SetAreaVisible(int area, bool visible) {
  if (area >= 0) {
    mRenderData.mAreasVisible.set(ulong(area), visible);
  }
}

void CGuiMapContextSceneNodeProxy::SetAreaVisited(int area, bool visited) {
  if (area >= 0) {
    mRenderData.mAreasVisited.set(ulong(area), visited);
  }
}

void CGuiMapContextSceneNodeProxy::SetWorldVisited(int world, bool visited) {
  if (world >= 0) {
    mRenderData.mWorldsVisited.set(ulong(world), visited);
  }
}

void CGuiMapContextSceneNodeProxy::SetDoorVisible(int door, bool visible) {
  if (door >= 0) {
    mRenderData.mDoorsVisible.set(ulong(door), visible);
  }
}

void CGuiMapContextSceneNodeProxy::SetDoorVisited(int door, bool visited) {
  if (door >= 0) {
    mRenderData.mDoorsVisited.set(ulong(door), visited);
  }
}

void CGuiMapContextSceneNodeProxy::SetDoorMissile(int door, bool missile) {
  if (door >= 0) {
    mRenderData.mDoorsMissile.set(ulong(door), missile);
  }
}

void CGuiMapContextSceneNodeProxy::SetVisible(bool visible) { mRenderData.mVisible = visible; }

bool CGuiMapContextSceneNodeProxy::IsVisible() const { return mRenderData.mVisible; }

void CGuiMapContextSceneNodeProxy::AddHint(int area, const CVector3f& position, float alpha) {
  NContainerUtils::make_room(mRenderData.mHints, mRenderData.mHints.size() + 1);
  mRenderData.mHints.push_back(SGuiMapHintData(area, position, alpha));
}

SGuiMapRenderData& CGuiMapContextSceneNodeProxy::Data() { return mRenderData; }

void CGuiMapContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    SGuiMapRenderData& out = static_cast< CGuiMapContextSceneNodeData* >(mData.get())->mRenderData;
    out.TakeFrom(mRenderData);
    out.mChanged = mRenderData.mChanged;
    mRenderData.mChanged = 0;
  }
}

CGuiMapContextSceneNode::CGuiMapContextSceneNode(CScene&, TNodeId id,
                                                 const CGuiMapContextSceneNodeCreateData& createData,
                                                 const rstl::ncrc_ptr< CGuiMapContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data)
, mStore(createData.mStore)
, mIcons(createData.mIcons)
, mTexture(createData.mTexture)
, xf0_(createData.xc0_)
, x100_(createData.xd0_)
, x110_(createData.xe0_) {}

CGuiMapContextSceneNode::~CGuiMapContextSceneNode() {}

void CGuiMapContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    SGuiMapRenderData& in = static_cast< CGuiMapContextSceneNodeData* >(mData.get())->mRenderData;
    mRenderData.TakeFrom(in);
    mRenderData.mChanged = in.mChanged;
  }
}
