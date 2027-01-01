#include "MetroidPrime/Typedefs/ObjectSelectionMethod/CSequenceObjectSelectionMethod.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CObjectSelectorGOC.hpp"

CSequenceObjectSelectionMethod::CSequenceObjectSelectionMethod(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IObjectSelectionMethod(properties), mNext(0) {}

CSequenceObjectSelectionMethod::~CSequenceObjectSelectionMethod() {}

TYPEDEF_CLASS_SOURCE(SequenceObjectSelectionMethod, 0xc912948c)
TYPEDEF_CLASS_BUILDS(SequenceObjectSelectionMethod, ObjectSelectionMethod)

IObjectSelectionMethod::SSelectionResult
CSequenceObjectSelectionMethod::SelectObject(const CStateManager& mgr, const CObjectSelectorGOC& selector) {
  SSelectionResult result;
  result.mObject = kInvalidUniqueId;
  const rstl::vector< TUniqueId > objects(selector.GetConnectedObjects());
  if (mNext < objects.size()) {
    result.mObject = objects[mNext++];
    if (mNext == objects.size() && GetData().mLoop) {
      mNext = 0;
    }
  }
  return result;
}

bool CSequenceObjectSelectionMethod::RebuildObjectListOnSelect() { return false; }
