// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDamageDescriptor;
class CDamageInfo;
class CDamageResult;
namespace NDamageUtil {
struct SDamageParameters;
}

class IDamageResponderGOC : public CGameObjectComponent {
public:
  inline IDamageResponderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IDamageResponderGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual int GetDamageResponse(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                                rstl::optional_object< CDamageInfo >& response, IDamageResponderGOC** responder) = 0;
  virtual void NotifyDamageResult(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                                  const CDamageInfo& info, const CDamageResult& result) = 0;
  virtual bool HasDamageResponse(const CStateManager& mgr, const CDamageDescriptor& damage) const = 0;
};
