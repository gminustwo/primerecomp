// The game has these wherever they were first used.
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CGameLoaderIOWin.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CPlayerInstanceStateMPT.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTransitionTree.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"

template CFactoryFnReturn const TFunctorR<CFactoryFnReturn const, CObjectTag const&, rstl::auto_ptr<unsigned char> const&, int const, IObjectStore* const>::InvokeFreeFunction(CObjectTag const&, rstl::auto_ptr<unsigned char> const&, int, IObjectStore*) const;
template bool TFunctorR<bool, CStateManager const&, CGameObjectComponent const&, CAABox const&, void*>::InvokeFreeFunction(CStateManager const&, CGameObjectComponent const&, CAABox const&, void*) const;
template bool const TFunctorR<bool const, CGameState const&>::InvokeFreeFunction(CGameState const&) const;
template rstl::auto_ptr<IExtendedGameState> TFunctorR<rstl::auto_ptr<IExtendedGameState>, CInputStream&, unsigned int const>::InvokeFreeFunction(CInputStream&, unsigned int) const;
template rstl::auto_ptr<IExtendedGameState> TFunctorR<rstl::auto_ptr<IExtendedGameState>>::InvokeFreeFunction() const;
template rstl::auto_ptr<NGameInstanceState::IPlayerInstanceState> TFunctorR<rstl::auto_ptr<NGameInstanceState::IPlayerInstanceState>>::InvokeFreeFunction() const;
template rstl::enum_bit_field<CGameLoaderIOWin::ELoaderOptions, unsigned char, (CGameLoaderIOWin::ELoaderOptions)6> const TFunctorR<rstl::enum_bit_field<CGameLoaderIOWin::ELoaderOptions, unsigned char, (CGameLoaderIOWin::ELoaderOptions)6> const>::InvokeFreeFunction() const;
template rstl::ncrc_ptr<IResourceLoader> TFunctorR<rstl::ncrc_ptr<IResourceLoader>>::InvokeFreeFunction() const;
template void TFunctorR<void, CGameObjectComponent&, CStateManager const&, CScriptMsg const&>::InvokeFreeFunction(CGameObjectComponent&, CStateManager const&, CScriptMsg const&) const;
template void TFunctorR<void, CGameState&, CObjectId const&>::InvokeFreeFunction(CGameState&, CObjectId const&) const;
template void TFunctorR<void, CGameState&>::InvokeFreeFunction(CGameState&) const;
template void TFunctorR<void, STransition const&, void*>::InvokeFreeFunction(STransition const&, void*) const;
template void TFunctorR<void, TGOCSlotHandleMemFun<CGameObjectComponent, CStateManager const&, float const> const&, CStateManager const&, float const>::InvokeFreeFunction(TGOCSlotHandleMemFun<CGameObjectComponent, CStateManager const&, float const> const&, CStateManager const&, float) const;
template void TFunctorR<void, float>::InvokeFreeFunction(float) const;
template void TFunctorR<void, rstl::auto_ptr<IExtendedGameState>&, CInputStream&, unsigned int const>::InvokeFreeFunction(rstl::auto_ptr<IExtendedGameState>&, CInputStream&, unsigned int) const;
template void TFunctorR<void>::InvokeFreeFunction() const;
