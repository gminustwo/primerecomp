#pragma once

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/new.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

// What a typedef in the game's files becomes at run time: SLdrCircle, a kind of SLdrIShape, becomes a CCircle, a kind
// of IShape. It keeps the properties it was made from.
class ITypedefInterface {
public:
  ITypedefInterface(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  virtual ~ITypedefInterface();
  virtual ETypedefInterfaceType GetTypedefInterfaceType() const = 0;

protected:
  rstl::rc_ptr< STypedefInterfaceProperties > mProperties;
};
CHECK_SIZEOF(ITypedefInterface, 0x18);

// For the class of an interface, such as IShape. All of them have the same three functions, so Retro's were surely
// made by macros as well.
#define TYPEDEF_INTERFACE(Name)                                                                                        \
  static rstl::auto_ptr< I##Name > BuildFromScriptData(const rstl::rc_ptr< SLdrI##Name >& data);                       \
  static rstl::rc_ptr< SLdrI##Name > DeepCopyScriptData(const rstl::rc_ptr< SLdrI##Name >& data);                      \
  /* Only makes a new one when the properties are others. Returns whether it did. */                                    \
  static bool RefreshFromScriptData(rstl::auto_ptr< I##Name >& object, const rstl::rc_ptr< SLdrI##Name >& data)

#define TYPEDEF_INTERFACE_SOURCE(Name)                                                                                 \
  rstl::auto_ptr< I##Name > I##Name::BuildFromScriptData(const rstl::rc_ptr< SLdrI##Name >& data) {                    \
    return data ? data->BuildTypedefInterface(data) : rstl::auto_ptr< I##Name >();                                     \
  }                                                                                                                    \
  rstl::rc_ptr< SLdrI##Name > I##Name::DeepCopyScriptData(const rstl::rc_ptr< SLdrI##Name >& data) {                   \
    if (!data) {                                                                                                       \
      return data;                                                                                                     \
    }                                                                                                                  \
    const rstl::ncrc_ptr< STypedefInterfaceProperties > copy = data->Clone();                                          \
    return rstl::static_pointer_cast< SLdrI##Name >(copy);                                                             \
  }                                                                                                                    \
  bool I##Name::RefreshFromScriptData(rstl::auto_ptr< I##Name >& object, const rstl::rc_ptr< SLdrI##Name >& data) {    \
    if ((object.get() == nullptr) == (data.get() == nullptr) &&                                                        \
        (object.get() == nullptr || object->mProperties.get() == data.get())) {                                        \
      return false;                                                                                                    \
    }                                                                                                                  \
    object = BuildFromScriptData(data);                                                                                \
    return true;                                                                                                       \
  }

// For a class that a typedef becomes, such as CCircle.
#define TYPEDEF_CLASS(Name)                                                                                            \
  ETypedefInterfaceType GetTypedefInterfaceType() const override;                                                      \
  static rstl::auto_ptr< C##Name > BuildFromScriptData(const rstl::rc_ptr< SLdr##Name >& data);                        \
  static rstl::rc_ptr< SLdr##Name > DeepCopyScriptData(const rstl::rc_ptr< SLdr##Name >& data)

// The last function is in the table of the structure, once for each interface it has.
#define TYPEDEF_CLASS_SOURCE(Name, Type)                                                                               \
  ETypedefInterfaceType C##Name::GetTypedefInterfaceType() const { return ETypedefInterfaceType(Type); }               \
  rstl::auto_ptr< C##Name > C##Name::BuildFromScriptData(const rstl::rc_ptr< SLdr##Name >& data) {                     \
    return data ? rstl::auto_ptr< C##Name >(NEW C##Name(data)) : rstl::auto_ptr< C##Name >();                       \
  }                                                                                                                    \
  rstl::rc_ptr< SLdr##Name > C##Name::DeepCopyScriptData(const rstl::rc_ptr< SLdr##Name >& data) {                     \
    if (!data) {                                                                                                       \
      return data;                                                                                                     \
    }                                                                                                                  \
    const rstl::ncrc_ptr< SLdr##Name > copy = rstl::make_ncrc_ptr< SLdr##Name >();                                     \
    SLdr##Name::DeepCopyTo(*data, *copy);                                                                              \
    return copy;                                                                                                       \
  }                                                                                                                    \
  rstl::auto_ptr< C##Name > SLdr##Name::BuildTypedef(const rstl::rc_ptr< SLdr##Name >& self) const {                   \
    return rstl::auto_ptr< C##Name >(NEW C##Name(self));                                                            \
  }
#define TYPEDEF_CLASS_BUILDS(Name, Interface)                                                                          \
  rstl::auto_ptr< I##Interface > SLdr##Name::BuildTypedefInterface(const rstl::rc_ptr< SLdrI##Interface >& self)       \
      const {                                                                                                          \
    return rstl::auto_ptr< I##Interface >(NEW C##Name(self));                                                       \
  }
