#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CDecalContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CDecalMaterialOverride.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "MetroidPrime/CDecalContextSceneNodeMPTProxy.hpp"
#include "MetroidPrime/CDecalMaterialDataCacheMPT.hpp"
#include "rstl/array.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CScene;
namespace NMaterialInstance {
class CMaterialInstanceResource;
}
namespace NRenderDecalMPT {
class CDecalRenderGen;
}

// A mark to put on what a ray hits. The names of the fields are guesses.
struct SCollisionDecalDesc {
  SCollisionDecalDesc(const CTransform4f& xf, const CVector3f& size, const CRelAngle& rotation,
                      const CFixedLengthRay& ray, int storeId, const CObjectId& area, const CObjectId& material1,
                      const CObjectId& material2, bool xa8);

  CTransform4f mTransform;
  CVector3f mSize;
  CRelAngle mRotation;
  CFixedLengthRay mRay;
  int mStoreId;
  CObjectId mArea;
  CObjectId mMaterial1; // of both layers
  CObjectId mMaterial2;
  bool xa8_; // whether it is drawn
};
CHECK_SIZEOF(SCollisionDecalDesc, 0xac);

// The marks of shots on walls, on the renderer's side. The names of the fields are guesses.
class CDecalContextSceneNodeMPT : public CContextSceneNode {
public:
  typedef rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > TAllocator;

  struct SMtrlLayer {
    inline SMtrlLayer() {}
    SMtrlLayer(const SMtrlLayer& other) = default;
    SMtrlLayer(SMtrlLayer&& other) = default;
    inline SMtrlLayer& operator=(SMtrlLayer&& other) {
      if (other.mMaterial.valid()) {
        mMaterial.assign(rstl::move(*other.mMaterial));
      } else {
        mMaterial.clear();
      }
      mOverride = rstl::move(other.mOverride);
      return *this;
    }

    rstl::optional_object< TToken< NMaterialInstance::CMaterialInstanceResource > > mMaterial;
    rstl::ncrc_ptr< CDecalMaterialOverride > mOverride;
  };
  CHECK_SIZEOF(SMtrlLayer, 0x28);

  struct SCollisionDecalInfo {
    SCollisionDecalInfo();

    CTransform4f mBoxToWorld;
    CTransform4f mWorldToBox;
    CAABox mBounds;
    COBBox mBox;
    bool xb4_;
    CFixedLengthRay mRay;
    CColor4f mColor;
    CVector4f xfc_;
    CVector4f x10c_;
    CRelAngle mRotation;
    uint mDecal;
    int mStoreId;
    bool mHasTriangles; // the four below say where they are
    uint mBuffer;
    uint mFirstVertex;
    uint mEndVertex;
    uint mFlags; // when it is drawn, see SDecalRenderParams
    rstl::array< SMtrlLayer, 2 > mLayers;
  };
  CHECK_SIZEOF(SCollisionDecalInfo, 0x190);
  CHECK_OFFSETOF(SCollisionDecalInfo, mRay, 0xb8);
  CHECK_OFFSETOF(SCollisionDecalInfo, mRotation, 0x11c);
  CHECK_OFFSETOF(SCollisionDecalInfo, mFlags, 0x138);

  CDecalContextSceneNodeMPT(CScene& scene, TNodeId id, const CDecalContextSceneNodeCreateData& createData,
                            const rstl::ncrc_ptr< CCollisionDecalContextSceneNodeData >& data);
  ~CDecalContextSceneNodeMPT() override;
  void RemovedFromScene(CScene& scene) override;
  void HandleMsg(CScene& scene, const CSceneNodeMsg& msg) override;
  void PullTransferData(CScene& scene) override;
  void PostPullTransferData(CScene& scene) override;

  static CSceneNodeMsg BuildAddCollisionDecalMsg(uint decal, const SCollisionDecalDesc& desc);
  static CSceneNodeMsg BuildDeleteCollisionDecalMsg(uint decal);

  void CleanupGeometryBufferIdx();
  SCollisionDecalInfo* DecalInfo(uint decal); // null when there is none
  CMaterialInstanceData* MaterialData(uint material);

private:
  friend class NRenderDecalMPT::CDecalRenderGen;

  void ProcessPendingDecalData();
  void AddCollisionDecal(uint decal, const SCollisionDecalDesc& desc);
  void RemoveCollisionDecal(uint decal);

  CCollisionDecalTransferData mTransferData;
  CDecalMaterialDataCacheMPT mMaterials;
  rstl::single_ptr< CMaterialInstanceData > x88_;
  rstl::bit_vector< rstl::vector< uint, TAllocator > > mActiveDecals;
  rstl::vector< SCollisionDecalInfo, TAllocator > mInfos;
  uint mCount;
  rstl::vector< uint, TAllocator > mWaiting;         // the decals that need triangles
  rstl::vector< uint, TAllocator > mReleasedBuffers; // of the decals that are gone
  float mRenderTime;
};
CHECK_SIZEOF(CDecalContextSceneNodeMPT, 0xe8);
