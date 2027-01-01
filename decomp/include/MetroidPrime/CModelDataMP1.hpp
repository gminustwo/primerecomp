#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAnimResMPT;
class CAnimatedUvDataMP1;
class CCharInfo;
class CEntityGOC;
class CFrustumPlanes;
class CGameArea;
class CGameObjectComponent;
class CGameRenderCommandState;
class CModelFlagsMPT;
class CModelSceneNodeProxyMP1;
class CRandom16;
class CSceneNodeProxy;
class CSceneProxy;
class CStateManager;
class CStaticResMPT;
class IMP1EntityBaseGOC;
struct SGunRenderParams;
struct SModelGroundConformingParams;
struct SModelThermalParams;
template < typename T >
class TLockedToken;

enum EDrawFlag : int;

namespace NCustomRender {
enum EAshType : uchar;
} // namespace NCustomRender

namespace NCustomMaterial {
enum EDataType : int;
}

namespace NMaterialInstance {
struct CVariableBindingKey;
} // namespace NMaterialInstance

namespace NModelSurfaceDataMPT {
enum EGenerationState : int;
} // namespace NModelSurfaceDataMPT

class CActorParametersMP1;
class ISkinnedModelSurfaceDataMPT;

namespace NRenderSilhouette {
enum ESilhouetteType : uchar;
} // namespace NRenderSilhouette

namespace NModelDataMP1 {
// Which of an object's models is drawn. The names are the GameCube game's but for the last.
enum EWhichModel : signed char {
  kWM_Normal,
  kWM_XRay,
  kWM_Thermal,
  kWM_ThermalHot,
  kWM_Frozen,
  kWM_Max = 8
};
typedef rstl::enum_bit_field< EWhichModel, uchar, kWM_Max > TWhichModels;

// What a variable of the materials is, and which models have it. The names of the fields are guesses.
struct SMaterialVariableInfo {
  SMaterialVariableInfo(NCustomMaterial::EDataType type, TWhichModels models);

  uchar mType; // an NCustomMaterial::EDataType
  TWhichModels mModels;
};
} // namespace NModelDataMP1

class CModelLightingDataMP1 { // guess: only what its users show
public:
  inline CModelLightingDataMP1() : mColor(1.f, 1.f, 1.f, 1.f), x10_(false) {}

  inline const CColor4f& GetColor() const { return mColor; }
  inline bool GetX10() const { return x10_; }

  static CModelLightingDataMP1 Default();
  static CModelLightingDataMP1 FromParams(const CActorParametersMP1& params);

private:
  CColor4f mColor;
  bool x10_;
};
CHECK_SIZEOF(CModelLightingDataMP1, 0x14);

// What an object looks like: a character, or a model for each visor. The GameCube game's
// CModelData on top of Remastered's scene nodes.
class CModelDataMP1 {
public:
  // What the weapon is drawn with. The names of the fields are guesses.
  struct SCameraData {
    CMatrix4f mProjection;
    CVector3f x40_;
    CVector3f x4c_;
  };
  typedef NModelDataMP1::EWhichModel EWhichModel;
  typedef rstl::pair< CObjectId, CObjectId > TModelIds;

  CModelDataMP1(IMP1EntityBaseGOC& owner, const CStaticResMPT& res,
                const CModelLightingDataMP1& lighting);
  CModelDataMP1(IMP1EntityBaseGOC& owner, const CStaticResMPT& res,
                const CModelLightingDataMP1& lighting, const CAnimatedUvDataMP1& uv);
  CModelDataMP1();
  CModelDataMP1(const CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene,
                const CAnimResMPT& res, CAnimDataMP1::ETransformMode mode,
                const CModelLightingDataMP1& lighting);
  CModelDataMP1(const CStateManager& mgr, IMP1EntityBaseGOC& owner, const CAnimResMPT& res,
                CAnimDataMP1::ETransformMode mode, const CModelLightingDataMP1& lighting);
  CModelDataMP1(const CModelDataMP1& other);
  CModelDataMP1(CModelDataMP1&& other);
  ~CModelDataMP1();
  CModelDataMP1& operator=(const CModelDataMP1& other);

  void PreRenderCharacter(const CTransform4f& xf) const;
  CSceneNodeProxy* SceneNodeProxy(EWhichModel which);
  const CSceneNodeProxy* GetSceneNodeProxy(EWhichModel which) const;
  void SetDrawFlagOnStaticModel(EDrawFlag flag, bool set, NModelDataMP1::TWhichModels models);
  CModelSceneNodeProxyMP1* PickStaticModelProxy(EWhichModel which) const;
  // Nothing when no model has it, or not all as the same type.
  rstl::optional_object< NModelDataMP1::SMaterialVariableInfo >
  QueryModelMaterialVariableInfo(const NMaterialInstance::CVariableBindingKey& key,
                                 const CGameObjectComponent* component) const;
  void SetupCamera(CGameRenderCommandState& state, const CMatrix4f& projection,
                   const CVector3f& a, const CVector3f& b) const;
  CSkinnedModelSceneNodeProxyMP1* PickAnimatedModelProxy(EWhichModel which) const;
  void Render(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
              const CModelFlagsMPT& flags, const SCameraData* camera) const;
  void RenderThermal(CGameRenderCommandState& state, const CTransform4f& xf,
                     const SModelThermalParams& params, const CModelFlagsMPT& flags) const;
  void RenderFaceReflection(CGameRenderCommandState& state, EWhichModel which,
                            const CTransform4f& xf, const CModelFlagsMPT& flags,
                            const SCameraData* camera) const;
  void RenderUnsortedParts(CGameRenderCommandState& state, EWhichModel which,
                           const CTransform4f& xf, const CModelFlagsMPT& flags) const;
  void RenderThermal(CGameRenderCommandState& state, const CTransform4f& xf, const CColor4f& a,
                     const CColor4f& b, const CModelFlagsMPT& flags) const;
  void RenderXRay(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                  const CColor4f& color) const;
  CAABox GetBounds(const CTransform4f& xf) const;
  void RenderXRay(CGameRenderCommandState& state, const CStateManager& mgr, const CTransform4f& xf,
                  const CColor4f& color) const;
  static EWhichModel GetRenderingModel(const CStateManager& mgr);
  void RenderAshy(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                  const CColor4f& color, float a, const CVector3f& b, bool c,
                  NCustomRender::EAshType type) const;
  void RenderAshy(CGameRenderCommandState& state, const CStateManager& mgr, const CTransform4f& xf,
                  const CColor4f& color, float a, const CVector3f& b, bool c,
                  NCustomRender::EAshType type) const;
  void RenderIcy(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                 const CVector3f& a, float b, float c) const;
  void RenderIcy(CGameRenderCommandState& state, const CStateManager& mgr, const CTransform4f& xf,
                 const CVector3f& a, float b, float c) const;
  void RenderSolid(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                   bool a, const CModelFlagsMPT& flags) const;
  void RenderGun(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                 const SGunRenderParams& params, const CModelFlagsMPT& flags) const;
  void RenderPauseScreenModel(CGameRenderCommandState& state, const CObjectId& model,
                              const CTransform4f& xf, const CModelFlagsMPT& a,
                              const CModelFlagsMPT& b, bool c) const;
  void RenderPauseScreenModel(CGameRenderCommandState& state, EWhichModel which,
                              const CTransform4f& xf, const CModelFlagsMPT& a,
                              const CModelFlagsMPT& b) const;
  void RenderSilhouette(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                        NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags) const;
  void RenderSilhouette(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                        NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags,
                        float a) const;
  void RenderSilhouette(CGameRenderCommandState& state, const CObjectId& model,
                        const CTransform4f& xf, NRenderSilhouette::ESilhouetteType type,
                        const CModelFlagsMPT& flags) const;
  void RenderSilhouette(CGameRenderCommandState& state, const CObjectId& model,
                        const CTransform4f& xf, NRenderSilhouette::ESilhouetteType type,
                        const CModelFlagsMPT& flags, float a) const;
  void RenderMultipleModelFlags(CGameRenderCommandState& state, EWhichModel which,
                                const CTransform4f& xf, const CModelFlagsMPT* flags,
                                int count) const;
  bool IsInFrustum(const CTransform4f& xf, const CFrustumPlanes& planes) const;
  bool IsAnimating() const;
  CAdvancementDeltas AdvanceAnimation(float dt, const CStateManager& mgr, CGameArea& area);
  CAdvancementDeltas AdvanceAnimation(float dt, const CStateManager& mgr, CRandom16& random);
  void SetEntityScale(const CScale3f& scale, CEntityGOC& entity);
  CTransform4f GetLocatorTransform(int node) const;
  CTransform4f GetLocatorTransform(const rstl::string& name) const;
  CTransform4f GetScaledLocatorTransform(int node) const;
  CTransform4f GetScaledLocatorTransform(const rstl::string& name) const;
  CAABox GetBounds() const;
  CAABox GetBoundsWS(const CTransform4f& xf) const;
  void DisableLooping();
  float GetAnimationDuration(int anim) const;
  bool GetIsLoop() const;
  void SetActive(bool active);
  void StopLoopedSounds();
  bool IsDefinitelyOpaque(EWhichModel which) const;
  void SetInfraModel(CGameObjectComponent& owner, const TModelIds& ids);
  void SetXRayModel(CGameObjectComponent& owner, const TModelIds& ids);
  void SetFrozenModel(CGameObjectComponent& owner, const CObjectId& id);
  bool HasCustomModel(EWhichModel which) const;
  void SetReceiveDecals(bool receive);
  void SetReceiveShadowDecals(bool receive);
  void SetReceiveShadowDynamicDecals(bool receive);
  void SetReceiveWeaponDecals(bool receive);
  void SetGroundConformingParams(const SModelGroundConformingParams& params);
  void RequestSkinnedModelSurfaceData(EWhichModel which,
                                      NModelSurfaceDataMPT::EGenerationState state);
  bool HasSkinnedModelSurfaceData(EWhichModel which);
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > SkinnedModelSurfaceData(EWhichModel which);
  void Render(CGameRenderCommandState& state, const CStateManager& mgr, const CTransform4f& xf,
              const CModelFlagsMPT& flags, const SCameraData* camera) const;
  void RenderUnsortedParts(CGameRenderCommandState& state, const CStateManager& mgr,
                           const CTransform4f& xf, const CModelFlagsMPT& flags) const;
  void SetCurrentAreaId(const CStateManager& mgr, TAreaId area);
  uchar GetGroupId() const;
  void OverrideLightProbeWorldPositionEvaluation(const rstl::optional_object< CVector3f >& pos,
                                                 EWhichModel which);
  void PauseAnimatedUV();
  void UnpauseAnimatedUV();

  // The game inlines these. The names are the GameCube game's, but for IsNull's opposite.
  inline CAnimDataMP1* AnimationData() const { return mAnimData.get(); }
  inline const CAnimDataMP1* GetAnimationData() const { return mAnimData.get(); }
  inline bool HasAnimation() const { return mAnimData.get() != nullptr; }
  inline bool HasNormalModel() const { return mNormalModel.get() != nullptr; }
  inline bool HasStaticModel() const {
    return mNormalModel.get() != nullptr || mXRayModel.get() != nullptr ||
           mInfraModel.get() != nullptr;
  }
  inline bool HasModel() const { return HasAnimation() || HasStaticModel(); }
  inline const CVector3f& GetScale() const { return mScale.AsVector(); }
  inline const CScale3f& GetScale3f() const { return mScale; }
  inline const CObjectId& GetModelId() const { return mModelId; } // the name is a guess
  inline void SetScale(const CVector3f& scale) { mScale = CScale3f(scale); }
  inline bool GetSortThermal() const { return mSortThermal; }
  inline void SetSortThermal(bool sort) { mSortThermal = sort; }
  inline void SetX20_2(bool on) { x20_2_ = on; }

private:
  void BuildRenderNodeProxy(CGameObjectComponent& owner);
  void BuildAnimationData(const CStateManager& mgr, const IMP1EntityBaseGOC* owner,
                          const CAnimResMPT& res, const TLockedToken< CCharInfo >& character,
                          const rstl::intrusive_ptr< NGame::SObjectInfo >& info,
                          const rstl::ncrc_ptr< CSceneProxy >& scene,
                          CAnimDataMP1::ETransformMode mode);
  void BuildRenderNodeProxy(const CGameObjectComponent* owner,
                            const rstl::ncrc_ptr< CSceneProxy >& scene, const CObjectId& areaAsset,
                            const TAreaId& area, const CTransform4f& xf, const char* name);

  CScale3f mScale;
  rstl::auto_ptr< CAnimDataMP1 > mAnimData;
  mutable bool x20_0_ : 1;
  bool mSortThermal : 1;
  bool x20_2_ : 1;
  CColor4f mAmbientColor; // as in the GameCube game: a guess
  rstl::ncrc_ptr< CModelSceneNodeProxyMP1 > mNormalModel;
  rstl::ncrc_ptr< CModelSceneNodeProxyMP1 > mXRayModel;
  rstl::ncrc_ptr< CModelSceneNodeProxyMP1 > mInfraModel;
  TAreaId mAreaId;
  uchar mGroupId;
  float mUvRatePaused; // the names of the pair are guesses
  float mUvRate;
  CObjectId mModelId;
  rstl::optional_object< CAABox > mBounds;
  rstl::intrusive_ptr< NGame::SObjectInfo > mObjectInfo;
  CModelLightingDataMP1 mLighting;

  friend struct SModelDataMP1Layout;
};
CHECK_SIZEOF(CModelDataMP1, 0xc8);

struct SModelDataMP1Layout {
  CHECK_OFFSETOF(CModelDataMP1, mAnimData, 0x10);
  CHECK_OFFSETOF(CModelDataMP1, mAmbientColor, 0x24);
  CHECK_OFFSETOF(CModelDataMP1, mNormalModel, 0x38);
  CHECK_OFFSETOF(CModelDataMP1, mAreaId, 0x68);
  CHECK_OFFSETOF(CModelDataMP1, mModelId, 0x78);
  CHECK_OFFSETOF(CModelDataMP1, mBounds, 0x88);
  CHECK_OFFSETOF(CModelDataMP1, mObjectInfo, 0xa8);
  CHECK_OFFSETOF(CModelDataMP1, mLighting, 0xb0);
};
