#include "MetroidPrime/TCastTo.hpp"

#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"

#define DEFINE_CAST(Class, Base)                                                                    \
  template <>                                                                                      \
  Class* TCastToPtr< Class >(Base & object) {                                                      \
    return static_cast< Class* >(object.TypesMatch(kTI_##Class));                                  \
  }                                                                                                \
  template <>                                                                                      \
  Class* TCastToPtr< Class >(Base * object) {                                                      \
    if (object == nullptr) {                                                                       \
      return nullptr;                                                                              \
    }                                                                                              \
    return static_cast< Class* >(object->TypesMatch(kTI_##Class));                                 \
  }
#define DEFINE_ENTITY_CAST(Class, id) DEFINE_CAST(Class, CEntityMP1)
#define DEFINE_COMPONENT_CAST(Class, id) DEFINE_CAST(Class, CGameObjectComponent)

TCAST_COMPONENT_TYPES(DEFINE_COMPONENT_CAST)
TCAST_ENTITY_TYPES(DEFINE_ENTITY_CAST)
