#pragma once

#include "GuiSys/CGuiModelSceneNodeProxy.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGuiRenderCommandState;
class CObjectId;
class CRenderModel;
class CSceneProxy;
class CStateManager;
class CTransform4f;
class IObjectStore;

// What the reticles have in common. All names but the functions' and the classes' are guesses.
namespace NGuiReticlesMP1 {
enum EFlags {
  kF_Second, // for those that are also drawn the second time
  kF_Max
};
typedef rstl::enum_bit_field< EFlags, uchar, kF_Max > TFlags;

enum EReticleState : int {
  kRS_None = -1,
  kRS_Combat,
  kRS_Scan,
  kRS_XRay,
  kRS_Thermal,
  kRS_MorphBall,
  kRS_Max = 6
};
typedef rstl::enum_bit_field< EReticleState, uchar, kRS_Max > TReticleStates;

typedef rstl::single_ptr< CGuiModelSceneNodeProxy, NSceneNodeProxy::graveyard_traits > TProxyPtr;

EReticleState get_desired_reticle_state(const CStateManager& mgr);
TProxyPtr build_reticle_model_proxy(const CObjectId& model, const CObjectId& area,
                                    const CTransform4f& xf,
                                    const rstl::ncrc_ptr< CSceneProxy >& scene,
                                    IObjectStore& store, const char* name, bool active);
const CColor4f& get_offscreen_color();
float calculate_clamped_scale(CVector3f pos, float scale, float clampMin, float clampMax,
                              const CStateManager& mgr);
CVector3f get_reticle_position(const CStateManager& mgr, const CVector3f& pos);
bool is_grapple_target(TUniqueId id, const CStateManager& mgr);

inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha);
}
inline CMatrix3f build_scale(float scale) {
  return CMatrix3f(scale, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, scale);
}

struct SUpdateData {
  SUpdateData();
  bool Update(float dt, const CStateManager& mgr); // whether the state is a new one

  bool IsOffScreen() const;
  bool ShowOffScreen() const;
  float GetOffScreenAlpha() const;

  float mAlpha; // less while the player is dead
  float mOffScreenTime;
  uint mOffScreenFrames;
  float mOffScreenAlpha;
  float mLockTime;
  EReticleState mState;
  TFlags mFlags;
  TUniqueId mOrbitTarget;
  TUniqueId mNextOrbitTarget;
  float mIndicatorAngle; // where the orbit indicator was when the lock started
  bool mIsGrappleTarget : 1;
  bool mIsNextGrappleTarget : 1;
  bool mShowOffScreen : 1;
  bool mLockStarted : 1;
  bool mLockEnded : 1;
  bool mLocking : 1;
  int mScanState; // a CScanDisplayMP1::EScanState
};
CHECK_SIZEOF(SUpdateData, 0x30);

struct SModelData {
  SModelData(const CToken& model);
  ~SModelData();

  void InitializeProxy(IObjectStore& store, const CObjectId& area,
                       const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name);
  void RenderPreHUD(CGuiRenderCommandState& state, const CTransform4f& xf) const;
  void RenderPreHUDWithFlags(CGuiRenderCommandState& state, const CTransform4f& xf,
                             const CModelFlagsMPT& flags) const;
  bool IsValid() const;

  CVector3f mPosition;
  CRelAngle mAngle;
  float mScale;
  CColor4f mColor;
  float mAlpha;
  CModelFlagsMPT mFlags;
  TLockedToken< CRenderModel > mModel;
  TProxyPtr mProxy;
};
CHECK_SIZEOF(SModelData, 0x68);

class CReticle {
public:
  CReticle(TFlags flags, TReticleStates states);
  virtual ~CReticle();
  virtual void Touch(IObjectStore& store, const CObjectId& area,
                     const rstl::ncrc_ptr< CSceneProxy >& scene);
  virtual void Update(float dt, const CStateManager& mgr, SUpdateData& data);
  virtual void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                    const SUpdateData& data) const;

  void SetShouldRender(bool shouldRender);
  bool ShouldRender(TFlags flags, EReticleState state) const;
  bool ValidReticleState(EReticleState state) const;

private:
  TFlags mFlags;
  TReticleStates mStates;
  bool mShouldRender;
};
CHECK_SIZEOF(CReticle, 0x10);
} // namespace NGuiReticlesMP1
