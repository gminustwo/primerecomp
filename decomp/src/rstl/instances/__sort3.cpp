// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/CSortedFunctor.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "MetroidPrime/CCreatureAnimRemapper.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NCommonFunctors.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/algorithm.hpp"

// Only their names matter here.
namespace NCommonFunctors { class EChainResult; }

template void rstl::__sort3<CCreatureAnimRemapper::SRemapParametersEntry>(CCreatureAnimRemapper::SRemapParametersEntry&, CCreatureAnimRemapper::SRemapParametersEntry&, CCreatureAnimRemapper::SRemapParametersEntry&);
template void rstl::__sort3<CSortedFunctor<TFunctorR<CEntityGOC const* const, CStateManager const&> > >(CSortedFunctor<TFunctorR<CEntityGOC const* const, CStateManager const&> >&, CSortedFunctor<TFunctorR<CEntityGOC const* const, CStateManager const&> >&, CSortedFunctor<TFunctorR<CEntityGOC const* const, CStateManager const&> >&);
template void rstl::__sort3<CSortedFunctor<TFunctorR<NCommonFunctors::EChainResult const, CStateManager const&, CDamageResult&> > >(CSortedFunctor<TFunctorR<NCommonFunctors::EChainResult const, CStateManager const&, CDamageResult&> >&, CSortedFunctor<TFunctorR<NCommonFunctors::EChainResult const, CStateManager const&, CDamageResult&> >&, CSortedFunctor<TFunctorR<NCommonFunctors::EChainResult const, CStateManager const&, CDamageResult&> >&);
template void rstl::__sort3<CSortedFunctor<TFunctorR<NCommonFunctors::EUpdateResult const, CStateManager&, NCreaturePasDefs::ELandLocomotionState&> > >(CSortedFunctor<TFunctorR<NCommonFunctors::EUpdateResult const, CStateManager&, NCreaturePasDefs::ELandLocomotionState&> >&, CSortedFunctor<TFunctorR<NCommonFunctors::EUpdateResult const, CStateManager&, NCreaturePasDefs::ELandLocomotionState&> >&, CSortedFunctor<TFunctorR<NCommonFunctors::EUpdateResult const, CStateManager&, NCreaturePasDefs::ELandLocomotionState&> >&);
template void rstl::__sort3<SMaterialFunctionDesc, SMaterialFunctionDescCompareTypeId>(SMaterialFunctionDesc&, SMaterialFunctionDesc&, SMaterialFunctionDesc&, SMaterialFunctionDescCompareTypeId const&);
