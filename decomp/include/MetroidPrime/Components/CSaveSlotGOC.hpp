#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameState;
class CLoadGame;
class CTextPaneGOC;
class ISaveSlot_GameTypeSpecificGOC;

class CSaveSlotGOC : public CGameObjectComponent {
public:
  // The names of the values are guesses.
  enum ESaveSlotUsability { kSSU_Invalid = -1, kSSU_0, kSSU_1, kSSU_2 };
  enum ESlotType { kST_Invalid = -1, kST_NewGame, kST_CompletedGame, kST_Started };

  COMPONENT_CASTS(CSaveSlotGOC);

  CSaveSlotGOC(SGOComponentInfo& info);
  ~CSaveSlotGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetState(CStateManager& mgr, ESaveSlotUsability state);
  void UpdateSaveInfo(CStateManager& mgr, const rstl::single_ptr< CLoadGame >& loadGame);
  ESlotType CalculateSlotType(const CGameState* gameState) const;
  CTextPaneGOC* TextPane(CStateManager& mgr, TUniqueId id) const;
  ISaveSlot_GameTypeSpecificGOC* SaveSlotGTS(CStateManager& mgr) const;
  void PushAbilities(CStateManager& mgr, bool b, bool b2);
  void SetupReboot(CStateManager& mgr);
  inline ESlotType GetSlotType() const { return mSlotType; }

private:
  rstl::vector< TUniqueId > mTextPaneIds;
  ESaveSlotUsability mState;
  ESlotType mSlotType;
  CObjectId mStartAreaId;
  TUniqueId mSaveSlotGTSId;
};
CHECK_SIZEOF(CSaveSlotGOC, 0x80);
