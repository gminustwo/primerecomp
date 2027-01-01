#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CCameraSceneNodeData.hpp"
#include "Kyoto/Graphics/CSceneNode.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A camera as the graphics thread sees it.
class CCameraSceneNode : public CSceneNode {
public:
  CCameraSceneNode(const CCameraSceneNodeCreateData& createData,
                   const rstl::ncrc_ptr< CCameraSceneNodeData >& data);
  ~CCameraSceneNode() override;
  void PullTransferData(CScene& scene) override;

  void SetCameraToWorldAndProjectionState(const CTransform4f& xf, const SProjectionState& state);

  // The names are guesses.
  inline const CTransform4f& GetCameraToWorld() const { return mCameraToWorld; }
  inline const SProjectionState& GetProjectionState() const { return mProjectionState; }
  inline const CFrustumPlanes& GetFrustum() const { return mFrustum; }
  inline CCameraSceneNodeData::TFlags GetFlags() const { return mFlags; }
  inline bool IsActive() const { return mActive; }

private:
  rstl::ncrc_ptr< CCameraSceneNodeData > mData;
  CTransform4f mCameraToWorld;
  SProjectionState mProjectionState;
  CFrustumPlanes mFrustum;
  CCameraSceneNodeData::TFlags mFlags;
  bool mActive;
};
CHECK_SIZEOF(CCameraSceneNode, 0x140);

class CCameraSceneNodeBuilder : public ISceneNodeBuilder {
public:
  CCameraSceneNodeBuilder(const CCameraSceneNodeCreateData& createData,
                          const rstl::ncrc_ptr< CCameraSceneNodeData >& data);
  ~CCameraSceneNodeBuilder() override;
  ISceneNode::EType GetBuilderType() const override;
  virtual CCameraSceneNode* Build() const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CCameraSceneNodeCreateData mCreateData;
  rstl::ncrc_ptr< CCameraSceneNodeData > mData;
};
CHECK_SIZEOF(CCameraSceneNodeBuilder, 0x20);
