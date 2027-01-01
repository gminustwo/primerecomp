#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// The names of the fields aren't known.
class CLightShaftsContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CLightShaftsContextSceneNodeCreateData(const CContextSceneNodeCreateData& data, CVector2f size, float b,
                                         CVector3f position, bool followCamera, uint c, float d, float e,
                                         const CColor4f& color, int storeId, const CObjectId& areaId,
                                         const CObjectId& textureId);

  // The names are guesses.
  inline const CVector2f& GetSize() const { return mSize; }
  inline float GetDistance() const { return mDistance; }
  inline const CVector3f& GetPosition() const { return mPosition; }
  inline bool IsFollowingCamera() const { return mFollowCamera; }
  inline int GetPassCount() const { return mPassCount; }
  inline float GetX28() const { return x28_; }
  inline float GetX2c() const { return x2c_; }
  inline const CColor4f& GetColor() const { return mColor; }
  inline int GetStoreId() const { return mStoreId; }
  inline const CObjectId& GetAreaId() const { return mAreaId; }
  inline const CObjectId& GetTextureId() const { return mTextureId; }

private:
  CVector2f mSize;
  float mDistance; // from the camera, when it follows it
  CVector3f mPosition;
  bool mFollowCamera;
  uint mPassCount;
  float x28_;
  float x2c_;
  CColor4f mColor;
  int mStoreId;
  CObjectId mAreaId;
  CObjectId mTextureId;
};
CHECK_SIZEOF(CLightShaftsContextSceneNodeCreateData, 0x68);

class CLightShaftsContextSceneNodeData;

// Rays of light in a scene.
class CLightShaftsContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CLightShaftsContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                  ushort priority, const CLightShaftsContextSceneNodeCreateData& data);

  CLightShaftsContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                    const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                    const rstl::ncrc_ptr< CLightShaftsContextSceneNodeData >& data, bool active,
                                    ushort priority);
  ~CLightShaftsContextSceneNodeProxy() override;
  void PushTransferData() override;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
};
CHECK_SIZEOF(CLightShaftsContextSceneNodeProxy, 0x68);
