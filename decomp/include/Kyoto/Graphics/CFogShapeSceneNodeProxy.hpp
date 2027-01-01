#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColorGradient.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "types.h"

class CFogShapeSceneNodeData;

namespace NFogShape {
enum EMode : int;
} // namespace NFogShape

class CFogShapeSceneNodeCreateData {
public:
  CFogShapeSceneNodeCreateData(const CRenderSceneNodeCreateData& data, NFogShape::EMode mode, const CColor4f& color,
                               const CMayaSpline& density, const CColorGradient& gradient);

  // The names are guesses.
  inline const CRenderSceneNodeCreateData& GetBase() const { return mBase; }
  inline NFogShape::EMode GetMode() const { return mMode; }
  inline const CColor4f& GetColor() const { return mColor; }
  inline const CMayaSpline& GetDensity() const { return mDensity; }
  inline const CColorGradient& GetGradient() const { return mGradient; }

private:
  CRenderSceneNodeCreateData mBase;
  NFogShape::EMode mMode;
  CColor4f mColor;
  CMayaSpline mDensity; // the name is a guess
  CColorGradient mGradient;
};
CHECK_SIZEOF(CFogShapeSceneNodeCreateData, 0x140);

// Fog between two heights. Only what the component for it uses.
class CFogShapeSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CFogShapeSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                        const CFogShapeSceneNodeCreateData& data, const CTransform4f& xf, bool active);
  CFogShapeSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                          const rstl::ncrc_ptr< CFogShapeSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CFogShapeSceneNodeProxy() override;
  void PushTransferData() override;

  // The game inlines it; the name is a guess.
  inline void SetHeightRange(const CVector2f& range) { mHeightRange = range; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CVector2f mHeightRange; // bottom and top
};
CHECK_SIZEOF(CFogShapeSceneNodeProxy, 0xa0);
