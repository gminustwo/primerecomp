#pragma once

#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;

class CHealthDisplayGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHealthDisplayGOC);

  CHealthDisplayGOC(SGOComponentInfo& info);
  ~CHealthDisplayGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ShowDisplay(CStateManager& mgr, const CScriptMsg& msg);
  struct SVertexColorPair {
    inline SVertexColorPair(const CVector3f& position, const CColor4f& color)
    : mPosition(position)
    , mColor(color) {}

    CVector3f mPosition;
    CColor4f mColor;
  };


  void OnAction_HideDisplay(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_HealthChanged(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateText(CStateManager& mgr);

  bool ShouldDisplay() const;

  float GetTotalDisplayTime() const;

  void BuildHealthBarGeometry(rstl::reserved_vector< SVertexColorPair, 18 >& vertices, float height,
                              const CColor4f& color, float edgeBrightness, float fraction,
                              float z); // the parameters' names are guesses

private:
  TFrameSignal::slot mThinkSlot;
  int mMaxHealth;
  int mHealth;
  float mHealthPercentage;
  TUniqueId mSource;
  TUniqueId mTextPane;
  float mTime;
  float mChangeTime; // of the last change
  float x9c_;
  float mShowTime;
  float mOldHealthPercentage;
  bool mShown;
  rstl::single_ptr< CStreamedGeometrySceneNodeProxy, NSceneNodeProxy::graveyard_traits > mGeometry;
};
CHECK_SIZEOF(CHealthDisplayGOC, 0xc0);
