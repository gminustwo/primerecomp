#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Payload.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

// Small things many components do. The game has them inlined everywhere, so all names are guesses.

// The component as the start of a chain of messages, with where its object is.
inline NScriptMsg::SOriginator OriginatorOf(const CGameObjectComponent& component) {
  return NScriptMsg::SOriginator(component.GetUniqueId(), component.EntityGOC()->Placement().mTransform);
}

// Half the size of the box that a placement's scale stands for.
inline CVector3f HalfExtentsOf(const CEntityGOC::SPlacement& placement) {
  return CVector3f(__builtin_fabsf(placement.mScale.GetX()), __builtin_fabsf(placement.mScale.GetY()),
                   __builtin_fabsf(placement.mScale.GetZ())) *
         0.5f;
}

// For relays and the like that only work once.
inline void DeactivateWholeObject(CGameObjectComponent& component) {
  static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
  component.QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
}

// Room for one more, by doubling what there is.
template < typename T >
inline void MakeRoomForOne(T& items) {
  const ulong wanted = ulong(long(items.size())) + 1;
  const ulong capacity = ulong(long(items.capacity()));
  if (capacity < wanted) {
    ulong room = capacity == 0 ? 1 : capacity * 2;
    while (room < wanted) {
      room *= 2;
    }
    items.reserve(room);
  }
}

// A property that can be one of several structures, as the interface they all have.
template < typename T >
inline const rstl::rc_ptr< T >& InterfaceOf(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  return reinterpret_cast< const rstl::rc_ptr< T >& >(properties);
}

// For numbers whose type the loader doesn't show: tools/sldr.py calls those uint that turn out to be a float here.
inline float AsReal(const uint& number) {
  return __builtin_bit_cast(float, number);
}

// A new payload on its own, not in one block with its count. Payload.hpp has the other way.
template < typename T >
inline rstl::rc_ptr< const SLdrActionPayload > AsPayload(T* payload) {
  return rstl::rc_ptr< const SLdrActionPayload >(
      static_cast< const SLdrActionPayload* >(static_cast< const STypedefInterfaceProperties* >(payload)));
}

// A payload together with its counter, to be filled in and sent.
template < typename T >
inline rstl::rc_ptr< T > NewPayload() {
  typedef rstl::rc_ptr_private::rc_ptr_emplace_control_block< T > TBlock;
  TBlock* const block = NEW TBlock(1);
  return rstl::rc_ptr< T >(block->get_object(), block);
}
// The payload moves into memory of its own.
template < typename T >
inline rstl::rc_ptr< T > NewPayload(T& payload) {
  typedef rstl::rc_ptr_private::rc_ptr_emplace_control_block< T > TBlock;
  TBlock* const block = NEW TBlock(1, rstl::move(payload));
  return rstl::rc_ptr< T >(block->get_object(), block);
}
template < typename T >
inline const rstl::rc_ptr< const SLdrActionPayload >& AsPayload(const rstl::rc_ptr< T >& payload) {
  return reinterpret_cast< const rstl::rc_ptr< const SLdrActionPayload >& >(payload);
}
