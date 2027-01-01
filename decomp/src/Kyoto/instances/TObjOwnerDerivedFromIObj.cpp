// The owners of the resources: made where a loader hands a new object over.
#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "GuiSys/CGuiMap.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CAudioSampleBank.hpp"
#include "Kyoto/Audio/CSamplerVoiceBank.hpp"
#include "Kyoto/CDependencyGroup.hpp"
#include "Kyoto/CLooseDataObject.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CBakedLightingUniformProbeStorage.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CRenderSkinnedModel.hpp"
#include "Kyoto/Graphics/CRenderWorldModel.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "MetroidPrime/CGameAreaResource.hpp"
#include "MetroidPrime/CMapUniverseMP1.hpp"
#include "MetroidPrime/CRuleSet.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/Enemies/CStateMachineMP1.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"

template class TObjOwnerDerivedFromIObj< CAABoxCollisionTree >;
template class TObjOwnerDerivedFromIObj< CAudioMIDI >;
template class TObjOwnerDerivedFromIObj< CAudioSampleBank >;
template class TObjOwnerDerivedFromIObj< CBakedLightingUniformProbeStorageData >;
template class TObjOwnerDerivedFromIObj< CCharInfo >;
template class TObjOwnerDerivedFromIObj< CDependencyGroup >;
template class TObjOwnerDerivedFromIObj< CFiniteStateMachine >;
template class TObjOwnerDerivedFromIObj< CGameAreaResource >;
template class TObjOwnerDerivedFromIObj< CGraphicsTextureToken >;
template class TObjOwnerDerivedFromIObj< CGuiMap >;
template class TObjOwnerDerivedFromIObj< CLooseDataObject >;
template class TObjOwnerDerivedFromIObj< CMapUniverseMP1 >;
template class TObjOwnerDerivedFromIObj< NMaterialInstance::CMaterialInstanceResource >;
template class TObjOwnerDerivedFromIObj< COBBoxCollisionTree >;
template class TObjOwnerDerivedFromIObj< CRenderModel >;
template class TObjOwnerDerivedFromIObj< CRenderSkinnedModel >;
template class TObjOwnerDerivedFromIObj< CRenderWorldModel >;
template class TObjOwnerDerivedFromIObj< CRuleSet >;
template class TObjOwnerDerivedFromIObj< CSamplerVoiceBank >;
template class TObjOwnerDerivedFromIObj< CStateMachineMP1 >;
template class TObjOwnerDerivedFromIObj< CUniverseInfo >;
