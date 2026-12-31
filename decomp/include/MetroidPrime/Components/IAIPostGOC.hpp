#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CEntityGOC;
struct SLdrAIPostCommonData;

// A place that one creature at a time can take.
class IAIPostGOC : public CGameObjectComponent {
public:
  inline IAIPostGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IAIPostGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual bool IsReservedBy(TUniqueId id) const = 0;
  virtual bool IsReserved() const = 0;
  virtual TUniqueId GetOwnerEntityId() const = 0;
  virtual bool TryReserve(CStateManager& mgr, const CEntityGOC& entity) = 0;
  virtual void Release(TUniqueId id) = 0;
  virtual const SLdrAIPostCommonData& GetCommonData() const = 0;
};
