#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "Kyoto/CDataEnumBitField.hpp"
#include "types.h"

struct SLdrCommonTouchData;

class CTouchableBaseGOC : public ITouchableGOC {
public:
  CTouchableBaseGOC(SGOComponentInfo& info, const SLdrCommonTouchData& data);
  ~CTouchableBaseGOC() override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  const CDataEnumBitField& GetSelfTouchTags() const override;
  CDataEnumBitField& SelfTouchTags() override;
  const CDataEnumBitField& GetTouchedByTagsOnOther() const override;
  CDataEnumBitField& TouchedByTagsOnOther() override;
  bool IsTouchable(const CStateManager& mgr, const ITouchableGOC& other) const override;
  bool IsAlwaysToucher() const override;
  bool HasFilter(const CDataEnumValue& filter) const override;
  bool HasFilter(const CDataEnumBitField& filters) const override;
  bool IsIgnoringEntity(TUniqueId id) const override;
  void RemoveFromIgnoreList(TUniqueId id) const override;
  rstl::optional_object< CDamageInfo > GetOptionalDamageInfo() const override;
  float GetIgnoreEntityOnContactTime() const override;
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void RemoveFromSmallLists();

  // The game inlines it; the name is a guess.
  inline CDataEnumBitField& TouchedByTags() { return mTouchedByTagsOnOther; }
  inline const CDataEnumBitField& GetTouchedByTags() const { return mTouchedByTagsOnOther; }

private:
  CDataEnumBitField mSelfTouchTags;
  CDataEnumBitField mTouchedByTagsOnOther;
};
