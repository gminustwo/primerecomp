#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "Kyoto/Text/CTextPane.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ITextPaneGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "types.h"

struct SLdrStringActionPayload;

// A text in the world or on a screen. Its text is one of the game's or plain, and up to five things from other
// components (counters, timers, lists) can be put into it.
class CTextPaneGOC : public ITextPaneGOC {
public:
  COMPONENT_CASTS(CTextPaneGOC);

  CTextPaneGOC(SGOComponentInfo& info);
  ~CTextPaneGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_RestartTypeWriteEffect(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UpdateFromSource(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetText(CStateManager& mgr, const CScriptMsg& msg, const SLdrStringActionPayload& payload);
  static NScriptMsg::EScriptAction GetSetTextAction();

  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);

  rstl::u16string GetText() const;
  // The text with that name, or the string itself when it is empty.
  rstl::u16string GetText(const rstl::string& text) const;
  bool GetBounds(CAABox& bounds);
  virtual void SetText(CStateManager& mgr, const rstl::string& text) final;
  void SetText(CStateManager& mgr, const rstl::string& text,
               const rstl::reserved_vector< CMessageTableManager::STextParam, 5 >& params);
  void SetColorEffect(IRenderMethod::EColorEffect effect, const CColor4f& color);
  inline const CColor4f& GetTextColor() const { return mDiffuseColor; } // the name is a guess

private:
  typedef rstl::reserved_vector< CMessageTableManager::STextParam, 5 > TParams; // the name is a guess

  void RebuildFromScriptData(const CStateManager& mgr);
  void UpdateFromAllSources(CStateManager& mgr);
  void GetParamFromSource(const CStateManager& mgr, int source, TParams& params) const;
  TUniqueId GetSourceId(const CStateManager& mgr, int source) const;
  bool HaveValidSource() const;
  void UpdateThinkHandle(bool active);
  // Whether there is something to see. The name is a guess.
  inline bool HasNode() const { return mPane.get() != nullptr && mPane->SceneNodePtr().get() != nullptr; }

  TFrameSignal::slot mThinkSlot;
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::ncrc_ptr< CTextPane > mPane;
  rstl::string mText;
  TParams mParams;
  CColor4f mDiffuseColor;
  CAABox mBounds;
  bool mHasBounds;
  rstl::reserved_vector< TUniqueId, 5 > mSources;
  // For a text that is written letter by letter.
  float mAge;
  int mNumShown;
  bool mAllShown;
};
CHECK_SIZEOF(CTextPaneGOC, 0x280);
