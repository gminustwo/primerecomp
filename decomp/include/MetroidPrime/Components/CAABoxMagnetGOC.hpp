#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CRenderTexture;
class CTextPaneGOC;

class CAABoxMagnetGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAABoxMagnetGOC);

  CAABoxMagnetGOC(SGOComponentInfo& info);
  ~CAABoxMagnetGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

private:
  bool HasValidLinks(CStateManager& mgr) const;
  void UpdateObjects(CStateManager& mgr);
  CTextPaneGOC* TextPane(CStateManager& mgr) const;
  CRenderTexture* RenderTexture(CStateManager& mgr) const;

  TFrameSignal::slot mThinkSlot;
  TUniqueId mTextureId;
  TUniqueId mTextPaneId;
  CAABox mTextureBounds; // as of the last time that something had changed
  CAABox mTextPaneBounds;
};
CHECK_SIZEOF(CAABoxMagnetGOC, 0xc0);
