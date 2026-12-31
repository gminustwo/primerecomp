#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrFootprintData;
namespace NFootprint {
enum EFoot { kF_Left, kF_Right }; // the names are guesses
} // namespace NFootprint

class CFootprintGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFootprintGOC);

  CFootprintGOC(SGOComponentInfo& info);
  ~CFootprintGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void RequestFootprint(CStateManager& mgr, const CTransform4f& xf, NFootprint::EFoot foot,
                        NCollisionMaterial::EMaterialType material);
  const SLdrFootprintData* GetFootprintData(NCollisionMaterial::EMaterialType material);

private:
  CTransform4f mRotation; // from the foot to its mark
};
CHECK_SIZEOF(CFootprintGOC, 0x80);
