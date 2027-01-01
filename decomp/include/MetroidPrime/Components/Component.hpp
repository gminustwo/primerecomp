#pragma once

#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "rstl/new.hpp"
#include "rstl/owned_memory.hpp"
#include "types.h"

class CInputStream;

// A message's payload is of the kind its action goes with; nothing checks it.
template < typename T >
inline const T& PayloadOf(const CScriptMsg& msg) {
  return static_cast< const T& >(static_cast< const STypedefInterfaceProperties& >(*msg.GetPayload()));
}

// What every component class has. All of them have the same functions, so Retro's were surely made by macros as well.
#define COMPONENT_CASTS(Class)                                                                                         \
  static Class* CastToPtr(CGameObjectComponent& component);                                                            \
  static Class* CastToPtr(CGameObjectComponent* component);                                                            \
  static const Class* CastToConstPtr(const CGameObjectComponent& component);                                           \
  static const Class* CastToConstPtr(const CGameObjectComponent* component)

#define COMPONENT_CASTS_SOURCE(Class, Type)                                                                            \
  Class* Class::CastToPtr(CGameObjectComponent& component) {                                                           \
    return component.GetComponentType() == EGOComponentType(Type) ? static_cast< Class* >(&component) : nullptr;       \
  }                                                                                                                    \
  Class* Class::CastToPtr(CGameObjectComponent* component) {                                                           \
    return component != nullptr ? CastToPtr(*component) : nullptr;                                                     \
  }                                                                                                                    \
  const Class* Class::CastToConstPtr(const CGameObjectComponent& component) {                                          \
    return component.GetComponentType() == EGOComponentType(Type) ? static_cast< const Class* >(&component) : nullptr; \
  }                                                                                                                    \
  const Class* Class::CastToConstPtr(const CGameObjectComponent* component) {                                          \
    return component != nullptr ? CastToConstPtr(*component) : nullptr;                                                \
  }

#define COMPONENT_TYPE_SOURCE(Class, Type)                                                                             \
  EGOComponentType Class::GetComponentType() const { return EGOComponentType(Type); }

#define COMPONENT_INTERFACE_SOURCE(Class, Type)                                                                        \
  EComponentInterfaceType Class::GetInterfaceType() const { return EComponentInterfaceType(Type); }

namespace NScriptLoader {

// A component in the area's block of memory, or on the heap without one.
template < typename T, typename... Args >
CGameObjectComponent* const ConstructComponent(CInputStream& in, SGOComponentInfo& info, Args&&... args) {
  if (info.mArena.get() != nullptr) {
    T* room;
    info.mArena->allocate(room, 1);
    return ::new (static_cast< void* >(room)) T(info, args...);
  }
  return NEW T(info, args...);
}

// What the area's block of memory has to be big enough for: this one behind what is already in it.
template < typename T >
const rstl::memory_description ComputeSizeForComponent(rstl::memory_description size, const SGOComponentInstanceData&,
                                                       const SGOComponentProperties&) {
  return size + rstl::memory_description::of< T >();
}

} // namespace NScriptLoader

#define COMPONENT_CONSTRUCT(Class)                                                                                     \
  template CGameObjectComponent* const NScriptLoader::ConstructComponent< Class >(CInputStream&, SGOComponentInfo&);

#define COMPONENT_SIZE(Class)                                                                                          \
  template const rstl::memory_description NScriptLoader::ComputeSizeForComponent< Class >(                             \
      rstl::memory_description, const SGOComponentInstanceData&, const SGOComponentProperties&);
