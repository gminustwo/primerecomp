#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/Shape/CCircle.hpp"
#include "MetroidPrime/Typedefs/Shape/CRectangle.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CVector2f;
class CRenderTexture;
class CTextPaneGOC;

class CUIButtonGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CUIButtonGOC);

  CUIButtonGOC(SGOComponentInfo& info);
  ~CUIButtonGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void UpdateBoundingShape(CStateManager& mgr);
  bool IsTouching(const CVector2f& position);
  CTextPaneGOC* TextPane(CStateManager& mgr, TUniqueId id) const;
  CRenderTexture* RenderTexture(CStateManager& mgr, TUniqueId id) const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< TUniqueId > mShapeIds; // what it's as large as: text panes and textures
  rstl::auto_ptr< CRectangle > mRectangle;
  rstl::auto_ptr< CCircle > mCircle;
  CAABox2f mBounds;
};
CHECK_SIZEOF(CUIButtonGOC, 0xc0);
