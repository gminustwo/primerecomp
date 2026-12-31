#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIObjectSelectionMethod.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/optional_object.hpp"

class CObjectSelectorGOC;
class CStateManager;

// How the game chooses an object, such as the camera's next target.
class IObjectSelectionMethod : public ITypedefInterface {
public:
  IObjectSelectionMethod(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IObjectSelectionMethod() override;

  TYPEDEF_INTERFACE(ObjectSelectionMethod);

  struct SSelectionResult {
    SSelectionResult();

    TUniqueId mObject;
    rstl::optional_object< CTransform4f > mTransform; // where, when there is no object
  };

  virtual SSelectionResult SelectObject(const CStateManager& mgr, const CObjectSelectorGOC& selector) = 0;
  virtual bool RebuildObjectListOnSelect() = 0;
};
CHECK_SIZEOF(IObjectSelectionMethod, 0x18);
