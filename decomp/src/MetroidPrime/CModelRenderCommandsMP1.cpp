#include "MetroidPrime/CModelRenderCommandsMP1.hpp"

#include "Kyoto/CFourCC.hpp"

namespace NCustomRender {

CCameraCommandMP1::CCameraCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& viewProjection,
                                     const CVector3f& position, const CVector3f& forward)
: CGameRenderCommand(kMC_Camera, node)
, mViewProjection(viewProjection)
, mPosition(position)
, mForward(forward) {}

CNormalModelRenderCommandMP1::CNormalModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                           const CModelFlagsMPT& flags, bool x)
: CGameRenderCommand(kMC_Normal, node), mFlags(flags), mInstancing(false), x45_(x) {}

CFourCC CNormalModelRenderCommandMP1::GetInterfaceId() { return CFourCC('N', 'M', 'D', 'L'); }

bool CNormalModelRenderCommandMP1::GetCastsTo(const CFourCC& id) const {
  if (id == GetInterfaceId()) {
    return true;
  }
  return CGameRenderCommand::GetCastsTo(id);
}

CNormalModelRenderProjCommandMP1::CNormalModelRenderProjCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                                   const CMatrix4f& viewProjection,
                                                                   const CVector3f& position, const CVector3f& forward,
                                                                   const CModelFlagsMPT& flags)
: CGameRenderCommand(kMC_NormalProj, node)
, mViewProjection(viewProjection)
, mPosition(position)
, mForward(forward)
, mCommand(node, flags, false) {}

CThermalModelRenderCommandMP1::CThermalModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                             const SModelThermalParams& params,
                                                             const CModelFlagsMPT& flags)
: CGameRenderCommand(kMC_Thermal, node), mParams(params), mFlags(flags) {}

CThermalInstancesModelRenderCommandMP1::CThermalInstancesModelRenderCommandMP1(TNodes&& nodes,
                                                                               const SModelThermalParams& params,
                                                                               const CModelFlagsMPT& flags)
: CGameRenderCommand(kMC_ThermalInstances, nodes.empty() ? rstl::rc_ptr< ISceneNodeHandle >() : nodes.front())
, mNodes(rstl::move(nodes))
, mParams(params)
, mFlags(flags) {}

CXRayModelRenderCommandMP1::CXRayModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                       const CColor4f& color)
: CGameRenderCommand(kMC_XRay, node), mColor(color) {}

CAshyModelRenderCommandMP1::CAshyModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                       const CColor4f& color, float amount, const CVector3f& position,
                                                       bool x, EAshType type)
: CGameRenderCommand(kMC_Ashy, node), mColor(color), mAmount(amount), mPosition(position), x44_(x), mType(type) {}

CIcyModelRenderCommandMP1::CIcyModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                     const CVector3f& position, float x, float y)
: CGameRenderCommand(kMC_Icy, node), mPosition(position), x30_(x), x34_(y) {}

CSolidModelRenderCommandMP1::CSolidModelRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                         const CModelFlagsMPT& flags)
: CGameRenderCommand(kMC_Solid, node), mFlags(flags) {}

CZFirstAlphaAdditiveRenderCommandMP1::CZFirstAlphaAdditiveRenderCommandMP1(
    const rstl::rc_ptr< ISceneNodeHandle >& node, const CModelFlagsMPT& alpha, const CModelFlagsMPT& additive)
: CGameRenderCommand(kMC_ZFirstAlphaAdditive, node), mAlphaFlags(alpha), mAdditiveFlags(additive) {}

CFaceReflectionRenderCommandMP1::CFaceReflectionRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                                 const CMatrix4f& viewProjection,
                                                                 const CVector3f& position, const CVector3f& forward,
                                                                 const CModelFlagsMPT& flags)
: CGameRenderCommand(kMC_FaceReflection, node)
, mViewProjection(viewProjection)
, mPosition(position)
, mForward(forward)
, mCommand(node, flags, false) {}

CGunRenderCommandMP1::CGunRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                           const SGunRenderParams& params, const CModelFlagsMPT& flags)
: CGameRenderCommand(kMC_Gun, node), mParams(params), mFlags(flags) {}

CSilhouetteRenderCommandMP1::CSilhouetteRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                         NRenderSilhouette::ESilhouetteType type,
                                                         const CModelFlagsMPT& flags, float width)
: CGameRenderCommand(kMC_Silhouette, node), mType(type), mFlags(flags), mWidth(width) {}

} // namespace NCustomRender
