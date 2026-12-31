// More of what implicit.cpp has: moves, copies and assignments that the compiler makes.
// Without optimization, so that the calls stay calls.
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CTextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "Kyoto/Occlusion/COcclusionData.hpp"
#include "MetroidPrime/CInGameTweakManagerMP1.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/FSM/CFSMObject.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnalogMovementCurves.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonTouchData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCompressorSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlSplineMappings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureContextInteractionDefinition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDelaySettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameControls.hpp"

namespace {
template < typename T >
[[gnu::used, gnu::noinline, clang::optnone]] void Copy(void* at, const T& from) {
  ::new (at) T(from);
}
template < typename T >
[[gnu::used, gnu::noinline, clang::optnone]] void Move(void* at, T& from) {
  ::new (at) T(static_cast< T&& >(from));
}
template < typename T >
[[gnu::used, gnu::noinline, clang::optnone]] void Assign(T& to, const T& from) {
  to = from;
}
template < typename T >
[[gnu::used, gnu::noinline, clang::optnone]] void AssignMoved(T& to, T& from) {
  to = static_cast< T&& >(from);
}

template void Move(void*, SLdrAnalogMovementCurves&);
template void Move(void*, SLdrCommonTouchData&);
template void Move(void*, SLdrCompressorSettings&);
template void Move(void*, SLdrControlSplineMappings&);
template void Move(void*, SLdrCreatureContextInteractionDefinition&);
template void Move(void*, SLdrDelaySettings&);
template void Move(void*, SLdrGameControls&);
template void Move(void*, CFSMStateObject&);
template void Copy(void*, const CTextSceneNodeCreateData&);
template void Copy(void*, const CLightSceneNodeCreateData&);
template void Copy(void*, const NOcclusion::CNodeResultData&);
template void Assign(NCameraTarget::CTargetMotion&, const NCameraTarget::CTargetMotion&);
template void Assign(CPatternedInfoMP1&, const CPatternedInfoMP1&);
template void Assign(CTweakValueMP1&, const CTweakValueMP1&);
template void Assign(CAnimResMPT&, const CAnimResMPT&);
template void AssignMoved(CGraphicsStreamBuilder::SStreamVertex&, CGraphicsStreamBuilder::SStreamVertex&);
} // namespace
