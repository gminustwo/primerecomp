#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/SModelThermalParams.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameRenderCommand.hpp"
#include "MetroidPrime/SGunRenderParams.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NRenderSilhouette {
enum ESilhouetteType : uchar;
} // namespace NRenderSilhouette

// What a model's node can be asked to do. The names of the ids and fields are guesses.
namespace NCustomRender {

enum EModelCommandMP1 {
  kMC_Camera,
  kMC_Normal,
  kMC_NormalProj,
  kMC_Thermal,
  kMC_ThermalInstances,
  kMC_XRay,
  kMC_Ashy,
  kMC_Icy,
  kMC_Solid,
  kMC_ZFirstAlphaAdditive,
  kMC_FaceReflection,
  kMC_Gun,
  kMC_Silhouette
};

enum EAshType : uchar;

// Another camera, for what is drawn after it.
class CCameraCommandMP1 : public CGameRenderCommand {
public:
  CCameraCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& viewProjection,
                    const CVector3f& position, const CVector3f& forward);

  CMatrix4f mViewProjection;
  CVector3f mPosition;
  CVector3f mForward;
};
CHECK_SIZEOF(CCameraCommandMP1, 0x80);

class CNormalModelRenderCommandMP1 : public CGameRenderCommand {
public:
  CNormalModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CModelFlagsMPT& flags, bool x = false);
  bool IsInstancing() const override { return mInstancing; }
  bool GetCastsTo(const CFourCC& id) const override;
  static CFourCC GetInterfaceId();

  CModelFlagsMPT mFlags;
  bool mInstancing;
  bool x45_;
};
CHECK_SIZEOF(CNormalModelRenderCommandMP1, 0x48);

class CNormalModelRenderProjCommandMP1 : public CGameRenderCommand {
public:
  CNormalModelRenderProjCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& viewProjection,
                                   const CVector3f& position, const CVector3f& forward, const CModelFlagsMPT& flags);

  CMatrix4f mViewProjection;
  CVector3f mPosition;
  CVector3f mForward;
  CNormalModelRenderCommandMP1 mCommand;
};
CHECK_SIZEOF(CNormalModelRenderProjCommandMP1, 0xc8);

class CThermalModelRenderCommandMP1 : public CGameRenderCommand {
public:
  CThermalModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const SModelThermalParams& params,
                                const CModelFlagsMPT& flags);

  SModelThermalParams mParams;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CThermalModelRenderCommandMP1, 0x68);

// Many nodes with the same model at once.
class CThermalInstancesModelRenderCommandMP1 : public CGameRenderCommand {
public:
  typedef rstl::vector< rstl::rc_ptr< ISceneNodeHandle >,
                        rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(7) > >
      TNodes;

  CThermalInstancesModelRenderCommandMP1(TNodes&& nodes, const SModelThermalParams& params,
                                         const CModelFlagsMPT& flags);

  TNodes mNodes;
  SModelThermalParams mParams;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CThermalInstancesModelRenderCommandMP1, 0x78);

class CXRayModelRenderCommandMP1 : public CGameRenderCommand {
public:
  CXRayModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CColor4f& color);

  CColor4f mColor;
};
CHECK_SIZEOF(CXRayModelRenderCommandMP1, 0x38);

class CAshyModelRenderCommandMP1 : public CGameRenderCommand {
public:
  CAshyModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CColor4f& color, float amount,
                             const CVector3f& position, bool x, EAshType type);

  CColor4f mColor;
  float mAmount;
  CVector3f mPosition;
  bool x44_;
  EAshType mType;
};
CHECK_SIZEOF(CAshyModelRenderCommandMP1, 0x48);

class CIcyModelRenderCommandMP1 : public CGameRenderCommand {
public:
  CIcyModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CVector3f& position, float x, float y);

  CVector3f mPosition;
  float x30_;
  float x34_;
};
CHECK_SIZEOF(CIcyModelRenderCommandMP1, 0x38);

class CSolidModelRenderCommandMP1 : public CGameRenderCommand {
public:
  CSolidModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CModelFlagsMPT& flags);

  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CSolidModelRenderCommandMP1, 0x48);

class CZFirstAlphaAdditiveRenderCommandMP1 : public CGameRenderCommand {
public:
  CZFirstAlphaAdditiveRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CModelFlagsMPT& alpha,
                                       const CModelFlagsMPT& additive);

  CModelFlagsMPT mAlphaFlags;
  CModelFlagsMPT mAdditiveFlags;
};
CHECK_SIZEOF(CZFirstAlphaAdditiveRenderCommandMP1, 0x68);

class CFaceReflectionRenderCommandMP1 : public CGameRenderCommand {
public:
  CFaceReflectionRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& viewProjection,
                                  const CVector3f& position, const CVector3f& forward, const CModelFlagsMPT& flags);

  CMatrix4f mViewProjection;
  CVector3f mPosition;
  CVector3f mForward;
  CNormalModelRenderCommandMP1 mCommand;
};
CHECK_SIZEOF(CFaceReflectionRenderCommandMP1, 0xc8);

class CGunRenderCommandMP1 : public CGameRenderCommand {
public:
  CGunRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const SGunRenderParams& params,
                       const CModelFlagsMPT& flags);

  SGunRenderParams mParams;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CGunRenderCommandMP1, 0x90);

class CSilhouetteRenderCommandMP1 : public CGameRenderCommand {
public:
  CSilhouetteRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, NRenderSilhouette::ESilhouetteType type,
                              const CModelFlagsMPT& flags, float width);

  NRenderSilhouette::ESilhouetteType mType;
  CModelFlagsMPT mFlags;
  float mWidth;
};
CHECK_SIZEOF(CSilhouetteRenderCommandMP1, 0x50);

} // namespace NCustomRender
