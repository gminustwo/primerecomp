#pragma once

#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorCollisionDCLN.hpp"
#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/IActorPhysicsPrimitive.hpp"
#include "rstl/optional_object.hpp"

class CActorCollisionDCLN : public IActorPhysicsPrimitive {
public:
  CActorCollisionDCLN(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CActorCollisionDCLN() override;

  TYPEDEF_CLASS(ActorCollisionDCLN);

  void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) override;
  rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                          const CGameObjectComponent& component) const override;
  CCollisionMaterial GetDefaultCollisionMaterial() const override;
  CCollisionMaterial GetSurfaceMaterialUnion(const CCollisionMaterial& material) const override;
  CCollisionMaterial GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const override;

private:
  const SLdrActorCollisionDCLN& GetData() const { return static_cast< const SLdrActorCollisionDCLN& >(*mProperties); }

  rstl::optional_object< TLockedToken< COBBoxCollisionTree > > mCollisionModel;
};
CHECK_SIZEOF(CActorCollisionDCLN, 0x38);
