#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CHeightfieldSceneNodeProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// The ground of a room, from a picture of its heights. The names of the fields are guesses.
class CHeightfieldSurfaceDescriptionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHeightfieldSurfaceDescriptionGOC);

  CHeightfieldSurfaceDescriptionGOC(SGOComponentInfo& info);
  ~CHeightfieldSurfaceDescriptionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void OnLoad(CStateManager& mgr);
  void RebuildRenderNode(CStateManager& mgr, bool active);
  void SetFunctorsActive(CStateManager& mgr, bool active);
  void UpdateRenderState(const CStateManager& mgr);
  const CObjectId& GetHeightMapObjectId() const;
  float GetSampleDistance() const;
  float GetElevationMinimum() const;
  float GetElevationRange() const;

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::ncrc_ptr< CHeightfieldSceneNodeProxy > mSceneNode;
  CToken mHeightMap;
};
CHECK_SIZEOF(CHeightfieldSurfaceDescriptionGOC, 0xc0);
