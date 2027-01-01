#pragma once
#include "Kyoto/Graphics/CShadowDecalSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameObjectComponent;
class CGameRenderCommandState;
class CMaterialListMP1;
class CModelDataMP1;
class COBBox;
class CShadowDecalSceneNodeProxy;
class CStateManager;
class ISceneNodeHandle;

namespace NSceneNodeProxy {
struct graveyard_traits;
} // namespace NSceneNodeProxy

namespace NSimpleShadow {
enum EMode { kM_Sampled, kM_ExplicitHeight, kM_SampledAnchor }; // the names are guesses
enum EDecalMode { kDM_Unknown0, kDM_Unknown1 };

// What casts the shadow.
struct SModelInfo {
  inline SModelInfo(const CModelDataMP1* model, const CTransform4f& xf)
  : mModel(model)
  , mTransform(xf) {}

  const CModelDataMP1* mModel;
  CTransform4f mTransform;
};
CHECK_SIZEOF(SModelInfo, 0x38);

uint default_shadow_map_resolution();
float default_shadow_strength();
float default_shadow_depth_bias_push_meters();
const CMaterialListMP1& get_invalid_materials();
NCustomRender::SShadowMapLodParams resolve_global_shadow_map_lod_params();
} // namespace NSimpleShadow

// The shadow of an actor: a decal that shows the actor from above.
class CSimpleShadowMP1 {
public:
  typedef rstl::reserved_vector< rstl::rc_ptr< ISceneNodeHandle >, 2 > TCasters;

  CSimpleShadowMP1(NSimpleShadow::EDecalMode mode, uint resolution, float userScale, float userAlpha,
                   float maxObjectHeight);
  ~CSimpleShadowMP1();

  void SetMode(NSimpleShadow::EMode mode);
  void SetFadeOutStartPercentFromTop(float percent);
  void SetExplicitHeightOffsets(const CVector2f* offsets);
  void SetDecalMode(NSimpleShadow::EDecalMode mode);
  void SetIsAutoResize(bool resize);
  void SetUserScale(float scale);
  void SetUserAlpha(float alpha);
  void SetDepthBiasPushMeters(float push);
  void SetLodParams(const NCustomRender::SShadowMapLodParams& params);
  void SetMaxObjectHeight(float height);
  void SetIgnoreHeightOpacity(bool ignore);
  void SetOverrideCasterBounds(const CAABox* bounds);
  void SetOverrideLocalAnchorSamplePoint(const CVector3f* point);
  void Calculate(const CGameObjectComponent& component, const CModelDataMP1& model, const CTransform4f& xf,
                 const CStateManager& mgr, bool a, bool b);
  void Calculate(const CGameObjectComponent& component,
                 const rstl::memory_array< const NSimpleShadow::SModelInfo >& models, const CStateManager& mgr, bool a,
                 bool b);
  void AddToRenderer(CGameRenderCommandState& state) const;
  const CAABox& GetBounds() const;
  CAABox GetMaxShadowBox(const CAABox& bounds) const;
  bool Valid() const;

private:
  // What the rays found below the caster's middle and corners, one ray each time. The names are guesses.
  struct SSamples {
    uint mNext;
    rstl::optional_object< float > mHeights[5];
    uchar mFilterBits; // one for each height whose surface has the filter's second bit
  };

  inline bool HasSamples() const;
  inline void SetShadowBelow(TCasters&& casters, const CGameObjectComponent& component, const CVector3f& pos,
                             const CAABox& a, const COBBox& b, const CAABox& c, bool d, bool e);
  void UpdateShadowSampled(TCasters&& casters, const CGameObjectComponent& component, const CAABox& a, const COBBox& b,
                           const CAABox& c, const CStateManager& mgr, bool d, bool e);
  void UpdateShadowExplicitHeight(TCasters&& casters, const CGameObjectComponent& component, const CAABox& a,
                                  const COBBox& b, const CAABox& c, bool d, bool e);
  void UpdateShadowSampledAnchorForExplicitHeight(TCasters&& casters, const CGameObjectComponent& component,
                                                  const CAABox& a, const COBBox& b, const CAABox& c,
                                                  const CStateManager& mgr, bool d, bool e);

  // The names of the fields are guesses.
  NSimpleShadow::EMode mMode;
  NSimpleShadow::EDecalMode mDecalMode;
  uint mResolution;
  float mUserScale;
  float mScale;
  float mUserAlpha;
  float mFadeOutStart;
  NCustomRender::SShadowMapLodParams mLodParams;
  float mAlpha;
  float mMaxObjectHeight;
  rstl::optional_object< CAABox > mOverrideBounds;
  rstl::optional_object< CVector2f > mHeightOffsets;
  rstl::optional_object< CVector3f > mOverrideSamplePoint;
  float mDepthBiasPush;
  SSamples mSamples;
  CAABox mBounds;
  bool mValid : 1;
  bool mAutoResize : 1;
  bool mHasScale : 1;
  bool mIgnoreHeightOpacity : 1;
  rstl::single_ptr< CShadowDecalSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mProxy;

  friend struct SSimpleShadowLayout;
};
CHECK_SIZEOF(CSimpleShadowMP1, 0xb8);

namespace NSimpleShadow {
// The shadow of what is up to so far above and below the actor, fading out after the given offset.
void setup_for_anchor_sampled_mode(CSimpleShadowMP1& shadow, float above, float below, float fadeOffset);
} // namespace NSimpleShadow

struct SSimpleShadowLayout {
  CHECK_OFFSETOF(CSimpleShadowMP1, mLodParams, 0x1c);
  CHECK_OFFSETOF(CSimpleShadowMP1, mOverrideBounds, 0x28);
  CHECK_OFFSETOF(CSimpleShadowMP1, mHeightOffsets, 0x44);
  CHECK_OFFSETOF(CSimpleShadowMP1, mOverrideSamplePoint, 0x50);
  CHECK_OFFSETOF(CSimpleShadowMP1, mDepthBiasPush, 0x60);
  CHECK_OFFSETOF(CSimpleShadowMP1, mSamples, 0x64);
  CHECK_OFFSETOF(CSimpleShadowMP1, mBounds, 0x94);
};
