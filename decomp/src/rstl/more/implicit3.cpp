// More of what implicit.cpp and implicit2.cpp have: small functions that are in headers.
// Without optimization, so that the calls stay calls.
#include "Kyoto/Alloc/CMemPoolSystem.hpp"
#include "Kyoto/CCast.hpp"
#include "Kyoto/DataBag/CEnumValueDescription.hpp"
#include "Kyoto/Graphics/CConcurrentSceneRenderBins.hpp"
#include "Kyoto/Graphics/CLightGatherBin.hpp"
#include "Kyoto/Graphics/CMaterialInstanceOverrideCache.hpp"
#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Graphics/NGraphicsServerCmdProc.hpp"
#include "Kyoto/Graphics/SRenderPass_Deferred_LightTile.hpp"
#include "Kyoto/Materials/NMaterialArchive.hpp"
#include "Kyoto/Math/CColorGradient.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Occlusion/CShadowCuller.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/Components/IProxyGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/IActorAnimFSMAccessors.hpp"
#include "MetroidPrime/IRenderMethodNodeVisitor.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethodVisitor.hpp"
#include "rstl/reserved_vector.hpp"

#define KEPT [[gnu::used, gnu::noinline, clang::optnone]]
#define SLOW [[gnu::noinline, clang::optnone]]

namespace {
template < typename T, typename... Args >
KEPT void Make(void* at, Args... args) {
  ::new (at) T(args...);
}
template < typename T >
KEPT void Destroy(T& what) {
  what.T::~T();
}

template void Make< CMemPoolSystem::CMemPoolSet >(void*);
template void Make< CMemPoolSystem::CMemNodeAvailSet >(void*);
template void Make< CMemPoolSystem::CMemNodeBlockSet >(void*);
template void Make< SRenderPass_Deferred_LightTile >(void*);
template void Make< SLightQueryResult >(void*, SLightQueryResult::TNodeId);
template void Make< SBindingOverrideEntry >(void*, const NMaterialInstance::CMaterialInstanceResource*);
template void Make< SScenePreRenderGraphDataBin >(void*, CTransform4f);
template void Make< CVector3f >(void*, CVector3f::ESpecialInit);
template void Make< CVector3f >(void*, float, float, float);

template void Destroy(CColorGradient&);
template void Destroy(CEnumValueEntry&);
template void Destroy(CGOCSlotHandle&);
template void Destroy(NGraphicsServerCmdProc::SStatusChangedCallback&);
template void Destroy(NMaterialArchive::SMaterialImportState&);
template void Destroy(rstl::reserved_vector< CMorphBallMP1::EBallParticleWake, 33 >&);

} // namespace

namespace NImplicit {
// A class below one that can't be made by itself, for that one's constructor and destructors.
template < typename T >
struct TBelow : public T {
  SLOW TBelow() {}
  SLOW ~TBelow() {}
};
template < typename T >
struct TComponentBelow : public T {
  SLOW TComponentBelow(SGOComponentInfo& info) : T(info) {}
  SLOW ~TComponentBelow() {}
};
template struct TBelow< ISkinnedModelSurfaceDataMPT >;
template struct TBelow< IActorAnimFSMAccessors >;
template struct TBelow< STypedefInterfaceProperties >;
template struct TBelow< IRenderMethodVisitorNc >;
template struct TBelow< IRenderMethodNodeVisitorNc >;
template struct TComponentBelow< IProjectileGOC >;
template struct TComponentBelow< ITouchableGOC >;
template struct TComponentBelow< IProxyGOC >;
} // namespace NImplicit

namespace {
KEPT float VectorMembers(CVector3f& a, const CVector3f& b, float s) {
  a.SetX(b.GetX());
  a.SetY(b.GetY());
  a.SetZ(b.GetZ());
  a = b / s;
  a = b - a;
  a = CVector3f::ByElementMin(a, b);
  a = CVector3f::ByElementMax(a, b);
  return CMath::Clamp(s, a.MagSquared(), s);
}

KEPT int CullerType(const CShadowCuller& culler) { return culler.GetType(); }
KEPT uint ToUint32(ulong value) { return CCast::ToUint32(value); }
} // namespace
