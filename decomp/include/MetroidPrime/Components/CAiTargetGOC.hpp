#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAiTarget.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

class CAiTargetGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAiTargetGOC);

  CAiTargetGOC(SGOComponentInfo& info);
  ~CAiTargetGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline const SLdrAiTarget& GetProperties() const { return *static_cast< const SLdrAiTarget* >(mProperties.get()); }

  inline const CDataEnumBitField& GetTargetTypes() const { return mTargetTypes; }

private:
  CDataEnumBitField mTargetTypes;

public: // the lists of the objects name it, and the name is the game's
  rstl::intrusive_list_hook< CAiTargetGOC, 0, true > mLinkAiTarget;
};
CHECK_SIZEOF(CAiTargetGOC, 0xc0);
