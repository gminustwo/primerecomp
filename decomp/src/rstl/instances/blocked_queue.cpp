// Written by tools/instances.py: the game has these wherever they were first used.
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/blocked_queue.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/rmemory_allocator.hpp"

// Only their names matter here.
namespace NObjectFollow { class EMovedObject; }

template rstl::blocked_queue<TGOCMemFunSignal<CGameObjectComponent, CStateManager&, NScriptMsg::EScriptEvent const, CEntityGOC const&, rstl::rc_ptr<SLdrActionPayload const> const&>::SSlotChange, 32ul, rstl::rmemory_allocator>::~blocked_queue();
template rstl::blocked_queue<TGOCMemFunSignal<CGameObjectComponent, CStateManager&, float const, NObjectFollow::EMovedObject const>::SSlotChange, 32ul, rstl::rmemory_allocator>::~blocked_queue();
template void rstl::blocked_queue<TGOCMemFunSignal<CGameObjectComponent, CStateManager&, NScriptMsg::EScriptEvent const, CEntityGOC const&, rstl::rc_ptr<SLdrActionPayload const> const&>::SSlotChange, 32ul, rstl::rmemory_allocator>::push_back(TGOCMemFunSignal<CGameObjectComponent, CStateManager&, NScriptMsg::EScriptEvent const, CEntityGOC const&, rstl::rc_ptr<SLdrActionPayload const> const&>::SSlotChange const&);
template void rstl::blocked_queue<TGOCMemFunSignal<CGameObjectComponent, CStateManager&, NScriptMsg::EScriptEvent const, CEntityGOC const&, rstl::rc_ptr<SLdrActionPayload const> const&>::SSlotChange, 32ul, rstl::rmemory_allocator>::push_back(TGOCMemFunSignal<CGameObjectComponent, CStateManager&, NScriptMsg::EScriptEvent const, CEntityGOC const&, rstl::rc_ptr<SLdrActionPayload const> const&>::SSlotChange&&);
template void rstl::blocked_queue<TGOCMemFunSignal<CGameObjectComponent, CStateManager&, float const, NObjectFollow::EMovedObject const>::SSlotChange, 32ul, rstl::rmemory_allocator>::push_back(TGOCMemFunSignal<CGameObjectComponent, CStateManager&, float const, NObjectFollow::EMovedObject const>::SSlotChange const&);
template void rstl::blocked_queue<TGOCMemFunSignal<CGameObjectComponent, CStateManager&, float const, NObjectFollow::EMovedObject const>::SSlotChange, 32ul, rstl::rmemory_allocator>::push_back(TGOCMemFunSignal<CGameObjectComponent, CStateManager&, float const, NObjectFollow::EMovedObject const>::SSlotChange&&);
