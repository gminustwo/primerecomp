#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/key_value_vector.hpp"
#include "types.h"

class CGameState;
class CInputBitStream;
class CInventoryInitializerGOC;
class COutputBitStream;
class CStateManager;
class CTransform4f;

namespace NPlayerState {
// How long what the player got stays. The names of the values are guesses.
enum EPersistenceLevel { kPL_Unknown0, kPL_Checkpoint, kPL_Save, kPL_Always };
// Guesses as well.
enum EPlayAcquiredEffects : int { kPAE_Never, kPAE_Always, kPAE_BelowCapacity };
} // namespace NPlayerState

// The new engine's inventory; the GameCube game's is CPlayerStateMP1.
class CPlayerState {
public:
  enum EOnlyResetItemsByPersistence { kORI_No, kORI_Yes }; // the names of the values are guesses
  enum EGameOverChoice : int;

  struct SInventoryItem {
    SInventoryItem();

    float mCount;
    float mDefault;
    float mCommitted; // what goes into the saved game
    float mCapacity;
    float mMaxCapacity;
    NPlayerState::EPersistenceLevel mPersistenceLevel;
  };

  class CInventory {
  public:
    enum EShouldEmitChangedSignal { kSEC_No, kSEC_Yes }; // the names of the values are guesses

    // What it is, how much there is now and how much there was.
    typedef TSignalR< void, const CDataEnumValue&, const float, const float > CChangedSignal;

    CInventory();
    CInventory(CInputBitStream& in, uint version);
    ~CInventory();

    void PutTo(COutputBitStream& out) const;
    void ResetFromStream(CInputBitStream& in, uint version);
    bool Initialize(const CInventoryInitializerGOC& items);
    void SetInventory(const CInventory& other);

    void SetCount(const CDataEnumValue& item, int count);
    void SetCount(const CDataEnumValue& item, float count);
    void SetCapacity(const CDataEnumValue& item, float capacity);
    void SetInventoryCountAndCapacity(const CDataEnumValue& item, float count);
    void FillToMaxCapacity();
    bool TryToModifyToCount(const CDataEnumValue& item, float change);
    void RemoveAllForItem(const CDataEnumValue& item);

    float GetCountReal32(const CDataEnumValue& item) const;
    float GetSaveCountReal32(const CDataEnumValue& item) const;
    float GetCapacityReal32(const CDataEnumValue& item) const;
    float GetMaxCapacityReal32(const CDataEnumValue& item) const;
    bool HasItem(const CDataEnumValue& item) const;
    bool HasCommittedInventoryItem(const CDataEnumValue& item) const;
    bool AtCapacity(const CDataEnumValue& item) const;
    float GetInventoryDefault(const CDataEnumValue& item);
    NPlayerState::EPersistenceLevel GetPersistLevel(const CDataEnumValue& item);

    void Reset(NPlayerState::EPersistenceLevel level, EOnlyResetItemsByPersistence only);
    void Commit(NPlayerState::EPersistenceLevel level);
    void Restore(NPlayerState::EPersistenceLevel level);

    // The game inlines these; the names are guesses.
    inline CChangedSignal& CountChangedSignal() { return mCountChanged; }
    inline CChangedSignal& CapacityChangedSignal() { return mCapacityChanged; }
    inline TSignalR< void >& ResetSignal() { return mReset; }

  private:
    void SetCount(const CDataEnumValue& type, SInventoryItem& item, float count, EShouldEmitChangedSignal emit);
    void SetCapacity(const CDataEnumValue& type, SInventoryItem& item, float capacity,
                     EShouldEmitChangedSignal emit);

    CChangedSignal mCountChanged;
    CChangedSignal mCapacityChanged;
    TSignalR< void > mReset;
    rstl::key_value_vector< CDataEnumValue, SInventoryItem > mItems;
    bool mFromStream;
    bool mInitialized;
  };

  CPlayerState(const CGameState& state);
  CPlayerState(const CGameState& state, CInputBitStream& in, uint version);

  void PutTo(COutputBitStream& out) const;
  void ResetFromStream(CInputBitStream& in, uint version);

  void InitializeInventory(const CInventoryInitializerGOC& items);
  void ResetInventory(NPlayerState::EPersistenceLevel level, EOnlyResetItemsByPersistence only);
  void CommitInventory(NPlayerState::EPersistenceLevel level);
  void RestoreInventory(NPlayerState::EPersistenceLevel level);
  void ApplyGameOverChanges(const CGameState& state, EGameOverChoice choice);
  void SetInventory(const CInventory& inventory);

  void SetInventoryCount(const CDataEnumValue& item, int count);
  void SetInventoryCount(const CDataEnumValue& item, float count);
  float GetClampedInventoryCount(const CDataEnumValue& item, float count) const;
  void SetInventoryCapacity(const CDataEnumValue& item, int capacity);
  void SetInventoryCapacity(const CDataEnumValue& item, float capacity);
  void SetInventoryCountAndCapacity(const CDataEnumValue& item, int count);
  void SetInventoryCountAndCapacity(const CDataEnumValue& item, float count);
  void AddToInventory(CStateManager& mgr, const CDataEnumValue& item, int count,
                      NPlayerState::EPlayAcquiredEffects effects, const CTransform4f& xf);
  void AddToInventory(CStateManager& mgr, const CDataEnumValue& item, float count,
                      NPlayerState::EPlayAcquiredEffects effects, const CTransform4f& xf);

  int GetInventoryCountInt32(const CDataEnumValue& item) const;
  float GetInventoryCountReal32(const CDataEnumValue& item) const;
  int GetCommittedCountInt32(const CDataEnumValue& item) const;
  float GetCommittedCountReal32(const CDataEnumValue& item) const;
  int GetInventoryCapacityInt32(const CDataEnumValue& item) const;
  float GetInventoryCapacityReal32(const CDataEnumValue& item) const;
  int GetInventoryMaxCapacityInt32(const CDataEnumValue& item) const;
  float GetInventoryMaxCapacityReal32(const CDataEnumValue& item) const;
  bool HasInventoryItem(const CDataEnumValue& item) const;
  bool HasCommittedInventoryItem(const CDataEnumValue& item) const;

  void RemoveFromInventory(const CDataEnumValue& item, int count);
  void RemoveFromInventory(const CDataEnumValue& item, float count);
  void RemoveAllFromInventory(const CDataEnumValue& item);

  // The result's type is a guess, as for all signals.
  rstl::single_ptr< ISlot > ConnectPlayerDamagedSignal(
      const TFunctorR< void, CStateManager&, const TUniqueId >& callback);
  void NotifyPlayerDamaged(CStateManager& mgr, TUniqueId attacker);

  // The game inlines these two; the names are guesses.
  inline const CInventory& GetInventory() const { return mInventory; }
  inline CInventory& Inventory() { return mInventory; }

private:
  CInventory mInventory;
  TSignalR< void, CStateManager&, const TUniqueId > mPlayerDamaged;
};
CHECK_SIZEOF(CPlayerState::SInventoryItem, 0x18);
CHECK_SIZEOF(CPlayerState::CInventory, 0xa8);
CHECK_SIZEOF(CPlayerState, 0xd0);
