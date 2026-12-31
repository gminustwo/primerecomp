#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CSortedListManager.hpp"
#include "MetroidPrime/CSpecialCaseTouchVisitor.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTouchLooseData.hpp"
#include "types.h"

class CGameObjectComponent;
class CStateManager;
class ITouchableGOC;

// Finds what touches what. The names of the fields are guesses.
class CTouchManager {
public:
  CTouchManager();
  void DoTouchLogic(CStateManager& mgr);
  void UpdateSortedLists(CStateManager& mgr);
  void UpdateGameObjectInSortedList(CStateManager& mgr, ITouchableGOC* touchable);
  void RemoveFromSortedList(CGameObjectComponent& component);

  // Every value there is, none of them set.
  inline const CDataEnumBitField& GetDefaultFilters() const { return mData.x0_; }
  inline const CDataEnumValue& CameraTag() const { return mData.x68_; }
  // What the camera looks at.
  inline const CDataEnumValue& WatchedTag() const { return mData.x6c_; }
  // Unknown, see CEntityGOC::GetBit9.
  inline const CDataEnumValue& GetTag2() const { return mData.x70_; }
  inline const CDataEnumValue& PlayerTag() const { return mData.x74_; }
  inline const CDataEnumValue& AiTag() const { return mData.x78_; }
  inline const CDataEnumValue& ProjectileTag() const { return mData.x7c_; }
  inline const CDataEnumValue& PickupTag() const { return mData.x80_; }
  // What damage around something looks for.
  inline const CDataEnumValue& GetDamageTag() const { return mData.x84_; }
  // What does the damage.
  inline const CDataEnumValue& GetApplyDamageTag() const { return mData.x88_; }
  // A simple shadow has the size of what touches with one of these.
  inline const CDataEnumBitField& GetSimpleShadowTags() const { return mData.x90_; }

  inline const SL::CSortedListManager& SortedLists() const { return mSortedLists; }
  inline SL::CSortedListManager& SortedLists() { return mSortedLists; }

private:
  SL::CSortedListManager mSortedLists;
  TTestedPairs mTestedPairs;
  CDataEnumBitField mTouchedByTags; // those that any touchable object looks for
  SLdrTouchLooseData mData;
};
CHECK_SIZEOF(CTouchManager, 0x5def00);
