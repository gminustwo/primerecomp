#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEnvFxManagerGrid.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class IObjectStore;
struct SLdrEnvFxLooseData;

// What the renderer needs of the snow, the rain or what floats in water. The names of the fields are guesses.
struct SEnvFxRenderData {
  inline SEnvFxRenderData()
  : mType(NGameAreaMP1::kEFX_None), mOpacity(1.f), mColorIntensity(1.f), mModelToWorld(CTransform4f::skIdentity) {}
  SEnvFxRenderData& operator=(const SEnvFxRenderData& other);

  NGameAreaMP1::EEnvFxType mType;
  float mOpacity;
  float mColorIntensity;
  rstl::vector< CEnvFxManagerGrid > mGrids;
  CEnvFxManagerGridVisibility mVisibility;
  CTransform4f mModelToWorld;
};
CHECK_SIZEOF(SEnvFxRenderData, 0x78);

class CEnvFxContextSceneNodeMPTCreateData {
public:
  CEnvFxContextSceneNodeMPTCreateData(const CContextSceneNodeCreateData& base, IObjectStore* store,
                                      const rstl::ncrc_ptr< SLdrEnvFxLooseData >& data);

  CContextSceneNodeCreateData mBase;
  IObjectStore* mStore;
  rstl::ncrc_ptr< SLdrEnvFxLooseData > mData;
};
CHECK_SIZEOF(CEnvFxContextSceneNodeMPTCreateData, 0x20);

class CEnvFxContextSceneNodeMPTData final : public CContextSceneNodeData {
public:
  CEnvFxContextSceneNodeMPTData();

  SEnvFxRenderData mRenderData;
};
CHECK_SIZEOF(CEnvFxContextSceneNodeMPTData, 0x88);

// The effect in a scene, on the game's side.
class CEnvFxContextSceneNodeMPTProxy : public CContextSceneNodeProxy {
public:
  static CEnvFxContextSceneNodeMPTProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                               const CEnvFxContextSceneNodeMPTCreateData& createData);
  CEnvFxContextSceneNodeMPTProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                 const rstl::ncrc_ptr< CEnvFxContextSceneNodeMPTData >& data, bool active,
                                 ushort priority);
  ~CEnvFxContextSceneNodeMPTProxy() override;
  void PushTransferData() override;

  inline SEnvFxRenderData& RenderData() { return mRenderData; } // the name is a guess

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SEnvFxRenderData mRenderData;
};
CHECK_SIZEOF(CEnvFxContextSceneNodeMPTProxy, 0xe0);
