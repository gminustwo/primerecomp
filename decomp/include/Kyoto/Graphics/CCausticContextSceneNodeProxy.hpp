#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class IObjectStore;

// The names of the fields are guesses.
class CCausticContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CCausticContextSceneNodeCreateData(const CContextSceneNodeCreateData& data, IObjectStore* store,
                                     const CObjectId& textureId, const CObjectId& areaId, const CAABox& box,
                                     const CVector3f& fadeStart, const CVector3f& fadeEnd, const CColor4f& color,
                                     const CVector3f& axisX, const CVector3f& axisY, const CVector2f& scroll);

  IObjectStore* mStore;
  CObjectId mTextureId;
  CObjectId mAreaId;
  CAABox mBox;
  CVector3f mFadeStart;
  CVector3f mFadeEnd;
  CColor4f mColor;
  CVector3f mAxisX;
  CVector3f mAxisY;
  CVector2f mScroll;
};
CHECK_SIZEOF(CCausticContextSceneNodeCreateData, 0x90);

// Light that moves as if water was above.
class CCausticContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CCausticContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                              const CCausticContextSceneNodeCreateData& data, bool active,
                                              ushort priority);
  CCausticContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                const rstl::ncrc_ptr< CContextSceneNodeData >& data, bool active, ushort priority);
  ~CCausticContextSceneNodeProxy() override;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
};
CHECK_SIZEOF(CCausticContextSceneNodeProxy, 0x68);
