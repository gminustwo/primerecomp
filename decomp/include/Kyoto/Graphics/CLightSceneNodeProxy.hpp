#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A light in a scene, on the game's side. The names of the fields are guesses.
class CLightSceneNodeProxy : public CSceneNodeProxy {
public:
  static CLightSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                     const CLightSceneNodeCreateData& createData, const CLight& light,
                                     const CTransform4f& xf, bool active);
  CLightSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                       const rstl::ncrc_ptr< CLightSceneNodeData >& data, const CTransform4f& xf,
                       const CLightSceneNodeData& initial);
  ~CLightSceneNodeProxy() override;
  void PushTransferData() override;

  void SetLightColors(const SLightColors& colors);
  void SetTranslation(const CVector3f& translation);
  void SetTransform(const CTransform4f& xf);
  inline void SetAngleAttn(const SLightAngleAttenuation& attenuation) { mOwn.mChanged = true; mOwn.mLight.SetAngleAttn(attenuation); }
  inline void SetDistanceAttn(const SLightDistanceAttenuation& attenuation) { mOwn.mChanged = true; mOwn.mLight.SetDistanceAttn(attenuation); }
  inline void SetLightIntensity(const SLightIntensity& intensity) { mOwn.mChanged = true; mOwn.mLight.SetLightIntensity(intensity); }

  // The game inlines these; the names are guesses.
  inline const CLight& GetLight() const { return mOwn.mLight; }
  inline bool GetCastsShadows() const { return mOwn.xd8_; }
  inline void SetCastsShadows(bool casts) {
    mOwn.mChanged = true;
    mOwn.xd8_ = casts;
  }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  void UpdateLightFromTransform(const CTransform4f& xf);

  rstl::ncrc_ptr< CLightSceneNodeData > mData; // the node's
  CLightSceneNodeData mOwn;                    // goes there with the next picture
};
CHECK_SIZEOF(CLightSceneNodeProxy, 0x140);
