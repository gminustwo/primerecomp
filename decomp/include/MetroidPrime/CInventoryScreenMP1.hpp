#pragma once

#include "MetroidPrime/CPauseScreenMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CDependencyGroup;
class CGuiTextSupport;
class CPlayerStateMP1;
class CSamusDollMP1;

// What Samus has found, next to a model of her.
class CInventoryScreenMP1 : public CPauseScreenMP1 {
public:
  enum EItemCategory {
    kIC_Beam,
    kIC_MorphBall,
    kIC_Suits,
    kIC_Visors,
    kIC_SecondaryItems,
    kIC_Count
  };
  // The numbers are the GameCube game's.
  enum EItem {
    kI_PowerBeam,
    kI_IceBeam,
    kI_WaveBeam,
    kI_PlasmaBeam,
    kI_PhazonBeam,
    kI_MorphBall,
    kI_BoostBall,
    kI_SpiderBall,
    kI_Bomb,
    kI_PowerBomb,
    kI_PowerSuit,
    kI_VariaSuit,
    kI_GravitySuit,
    kI_PhazonSuit,
    kI_EnergyTank,
    kI_CombatVisor,
    kI_ScanVisor,
    kI_XRayVisor,
    kI_ThermalVisor,
    kI_SpaceJumpBoots,
    kI_GrappleBeam,
    kI_MissileLauncher,
    kI_ChargeBeam,
    kI_BeamCombo
  };

  CInventoryScreenMP1(const CPauseScreenManagerMP1* manager, const CStateManager& mgr,
                      const CPlayerStateMP1& playerState, CGuiFrame& frame,
                      const CDependencyGroup& suits, const CDependencyGroup& ballSuits);
  ~CInventoryScreenMP1() override;
  void BeginTransitionOut() override;
  bool IsStateTransitioning() const override;
  void Touch() override;
  void Update(CRandom16& random, float dt, CArchitectureQueue& queue) override;
  void ProcessControllerInput(const CFinalInput& input) override;
  void PreRender() override;
  void Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState, float transition,
            float frameAlpha, float outOfHelmet) const override;
  float GetOutOfHelmetFactor() const override;
  bool TryFinishLoad() override;
  void InitializeFrameScreenSpecific(CStateManager& mgr) override;
  void OnFocusMenuChanged(EFocusMenu old) override;
  void InitializeRightMenu() override;
  int GetNumRightMenuItems() const override;
  bool IsOverridingRightMenuColors() const override;
  bool CanLeftMenuAdvance() const override;
  bool CanRightMenuAdvance() const override;
  void RightMenuSelectionChangedScreenSpecific(int oldSelection, int newSelection) override;
  void OverrideFrameColors(bool active, const CColor4f& frameColor,
                           const CColor4f& textColor) override;
  void OverrideMenuHighlights(bool active, int selection, const CColor4f& selected,
                              const CColor4f& unselected) override;

private:
  void UpdateModelHelpText();
  void UpdateDollEquipment();
  bool CategoryEnabled(EItemCategory category) const;
  void InitializeItemDescriptionView();
  int FindFirstValidRightMenuItem() const;
  bool ItemEnabled(EItem item) const;
  bool ItemEquipped(EItem item) const;

  rstl::single_ptr< CSamusDollMP1 > mSamusDoll;
  float x318_;
  float mTextBodyAlpha;
  rstl::single_ptr< CGuiTextSupport > mModelHelpText;
  int mRotationIcon;
  int mPanIcon;
  int mZoomOutIcon;
  int mZoomInIcon;
  bool mTextLeaveRequested;
  bool mTextViewing;
};
CHECK_SIZEOF(CInventoryScreenMP1, 0x340);
