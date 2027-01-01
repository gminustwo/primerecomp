#include "MetroidPrime/CDecalContextSceneNodeMPT.hpp"

#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneDecalManager.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/shared_ptr.hpp"

typedef TSceneNodeMsg1< NSceneNode::kM_2, uint, 0x44454c43 > TDeleteCollisionDecalMsg; // DELC
typedef TSceneNodeMsg1< NSceneNode::kM_3, rstl::pair< uint, SCollisionDecalDesc >, 0x41444443 >
    TAddCollisionDecalMsg; // ADDC

CDecalContextSceneNodeMPT::SCollisionDecalInfo::SCollisionDecalInfo()
: mBoxToWorld(CTransform4f::skIdentity)
, mWorldToBox(CTransform4f::skIdentity)
, mBounds(CAABox::skInvertedBox)
, mBox(CTransform4f::skIdentity, CVector3f::skOneVector)
, xb4_(false)
, mRay(CVector3f::skZeroVector, CVector3f::skUpVector)
, mColor(1.f, 1.f, 1.f, 1.f)
, xfc_(CVector4f::skOneVector)
, x10c_(0.f, 0.f, 0.f, 0.f)
, mRotation(CRelAngle::FromRadians(0.f))
, mDecal(uint(-1))
, mStoreId(0)
, mHasTriangles(false)
, mBuffer(0)
, mFirstVertex(0)
, mEndVertex(0)
, mFlags(0) {}

CDecalMaterialDataCacheMPT::CDecalMaterialDataCacheMPT() {}

CDecalMaterialDataCacheMPT::~CDecalMaterialDataCacheMPT() {}

uint CDecalMaterialDataCacheMPT::AddDataReference(TBuildFn build, uint storeId, const CObjectId& id,
                                                  const SDecalMaterialTextures& textures) {
  for (int i = 0; i < mTextures.size(); ++i) {
    if (mReferences[i] != 0 && mIds[i] == id && mTextures[i] == textures) {
      ++mReferences[i];
      return uint(i);
    }
  }

  rstl::single_ptr< CMaterialInstanceData > data = build(int(storeId), textures);
  if (data.get() == nullptr) {
    return uint(-1);
  }
  for (int i = 0; i < mReferences.size(); ++i) {
    if (mReferences[i] == 0) {
      mIds[i] = id;
      mTextures[i] = textures;
      mData[i] = rstl::move(data);
      mReferences[i] = 1;
      return uint(i);
    }
  }
  rstl::reserve_by_doubling_for_push_back(mIds);
  rstl::reserve_by_doubling_for_push_back(mTextures);
  rstl::reserve_by_doubling_for_push_back(mData);
  rstl::reserve_by_doubling_for_push_back(mReferences);
  mIds.push_back(id);
  mTextures.push_back(textures);
  mData.push_back(rstl::move(data));
  mReferences.push_back(1);
  return uint(mTextures.size() - 1);
}

void CDecalMaterialDataCacheMPT::RemoveDataReference(uint material) {
  if (material != uint(-1) && material < uint(mTextures.size())) {
    if (--mReferences[int(material)] == 0) {
      mData[int(material)].reset();
      mTextures[int(material)] = SDecalMaterialTextures::Invalid();
      mIds[int(material)] = CObjectId::Invalid();
    }
  }
}

bool CDecalMaterialDataCacheMPT::HandleIsValid(uint material) const {
  return material != uint(-1) && material < uint(mData.size());
}

CDecalContextSceneNodeMPT::CDecalContextSceneNodeMPT(
    CScene& scene, TNodeId id, const CDecalContextSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CCollisionDecalContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data), mCount(0), mRenderTime(0.f) {
  scene.ShotDecalManager().AddDecalNode(mId);
}

CDecalContextSceneNodeMPT::~CDecalContextSceneNodeMPT() {}

CSceneNodeMsg CDecalContextSceneNodeMPT::BuildAddCollisionDecalMsg(uint decal, const SCollisionDecalDesc& desc) {
  return TAddCollisionDecalMsg::Build(rstl::pair< uint, SCollisionDecalDesc >(decal, desc));
}

CSceneNodeMsg CDecalContextSceneNodeMPT::BuildDeleteCollisionDecalMsg(uint decal) {
  return TDeleteCollisionDecalMsg::Build(decal);
}

void CDecalContextSceneNodeMPT::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    CCollisionDecalContextSceneNodeData& data = static_cast< CCollisionDecalContextSceneNodeData& >(*mData);
    data.mTransferData.TransferTo(mTransferData);
    data.mRenderTime = mRenderTime;
  }
}

void CDecalContextSceneNodeMPT::PostPullTransferData(CScene& scene) {
  CContextSceneNode::PostPullTransferData(scene);
  ProcessPendingDecalData();
}

void CDecalContextSceneNodeMPT::ProcessPendingDecalData() {
  for (CCollisionDecalTransferData::TItem& item : mTransferData.Items()) {
    SCollisionDecalInfo& info = mInfos.data()[item.first];
    info.mFlags = item.second.mFlags;
    info.mLayers[0].mOverride = rstl::move(item.second.mOverride1);
    info.mLayers[1].mOverride = rstl::move(item.second.mOverride2);
  }
  mTransferData.Items().clear();
}

void CDecalContextSceneNodeMPT::CleanupGeometryBufferIdx() { mReleasedBuffers.clear(); }

CDecalContextSceneNodeMPT::SCollisionDecalInfo* CDecalContextSceneNodeMPT::DecalInfo(uint decal) {
  if (decal < uint(mInfos.size())) {
    return mInfos.data() + decal;
  }
  return nullptr;
}

CMaterialInstanceData* CDecalContextSceneNodeMPT::MaterialData(uint material) { return mMaterials.GetData(material); }

void CDecalContextSceneNodeMPT::RemovedFromScene(CScene& scene) { scene.ShotDecalManager().RemoveDecalNode(mId); }

void CDecalContextSceneNodeMPT::HandleMsg(CScene&, const CSceneNodeMsg& msg) {
  switch (msg.GetMsg()) {
  case NSceneNode::kM_2:
    RemoveCollisionDecal(TDeleteCollisionDecalMsg::Get(msg));
    break;
  case NSceneNode::kM_3: {
    const rstl::pair< uint, SCollisionDecalDesc >& added = TAddCollisionDecalMsg::Get(msg);
    AddCollisionDecal(added.first, added.second);
    break;
  }
  default:
    break;
  }
}

void CDecalContextSceneNodeMPT::AddCollisionDecal(uint decal, const SCollisionDecalDesc& desc) {
  if (ulong(decal + 1) > mActiveDecals.size()) {
    mActiveDecals.resize(decal + 1, false);
    mInfos.resize(decal + 1, SCollisionDecalInfo());
  }
  mActiveDecals.set(decal, desc.xa8_);

  SCollisionDecalInfo& info = mInfos.data()[decal];
  info.mBoxToWorld = desc.mTransform * CTransform4f::Scale(desc.mSize);
  info.mWorldToBox = info.mBoxToWorld.GetInverse();
  info.mBounds = CAABox(-desc.mSize, desc.mSize).GetTransformedAABox(desc.mTransform);
  info.mBox = COBBox(desc.mTransform, desc.mSize);
  info.mColor = CColor4f(1.f, 1.f, 1.f, 1.f);
  info.x10c_ = CVector4f(0.f, 0.f, 0.f, 0.f);
  info.mDecal = decal;
  info.mRotation = desc.mRotation;
  info.mStoreId = desc.mStoreId;
  info.mRay = desc.mRay;
  for (int i = 0; i < 2; ++i) {
    const CObjectId& id = i == 0 ? desc.mMaterial1 : desc.mMaterial2;
    if (id == CObjectId::Invalid()) {
      continue;
    }
    const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(desc.mStoreId).lock();
    if (store.get() != nullptr) {
      info.mLayers[i].mMaterial.assign(TToken< NMaterialInstance::CMaterialInstanceResource >(
          store->GetObj(NMaterialInstanceFormat::build_tag(id, desc.mArea))));
      info.mLayers[i].mMaterial->Lock();
    }
  }
  ++mCount;
  rstl::reserve_by_doubling_for_push_back(mWaiting);
  mWaiting.push_back(decal);
}

void CDecalContextSceneNodeMPT::RemoveCollisionDecal(uint decal) {
  SCollisionDecalInfo& info = mInfos.data()[decal];
  if (info.mHasTriangles) {
    rstl::reserve_by_doubling_for_push_back(mReleasedBuffers);
    mReleasedBuffers.push_back(info.mBuffer);
  }
  const auto waiting = rstl::find(mWaiting.begin(), mWaiting.end(), decal);
  if (waiting != mWaiting.end()) {
    mWaiting.erase(waiting);
  }
  mActiveDecals.set(decal, false);
  info = SCollisionDecalInfo();
  --mCount;
}
