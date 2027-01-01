#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CEntityGOC;

// Stands for another object, which can be a different one each time.
class IProxyGOC : public CGameObjectComponent {
public:
  inline IProxyGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IProxyGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  virtual const CEntityGOC* GetRepresentativeEntity(const CStateManager& mgr) const = 0;
  virtual CEntityGOC* RepresentativeEntity(CStateManager& mgr) = 0;
};
