#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NGameInstanceState {
// What one game keeps of its player for the ones that draw. The names of the fields and of the inline functions are guesses.
class IPlayerInstanceState {
public:
  virtual ~IPlayerInstanceState() {}
  virtual CFourCC GetGameId() const = 0;

  inline void SetCurrentArea(const CObjectId& area) { mCurrentArea = area; }
  inline const CObjectId& GetSavePointId() const { return mCurrentArea; }
  inline const CPlayerState::CInventory& GetInventory() const { return mInventory; }

  // For the boss a fight is with; the names are guesses.
  inline void SetBossName(const rstl::string& name) { mName = name; }
  inline void SetBossHealth(float health) { mBossHealth = health; }

protected:
  inline IPlayerInstanceState()
  : x8_(false), mTransform(CTransform4f::skIdentity), mCurrentArea(CObjectId::Invalid()), mBossHealth(0.f) {}

private:
  bool x8_;
  CTransform4f mTransform;
  CObjectId mCurrentArea;
  rstl::vector< uint > x50_; // of something that needs no destructor
  CPlayerState::CInventory mInventory;
  rstl::string mName;
  float mBossHealth; // from 0 to 1

  friend struct SPlayerInstanceStateLayout;
};

struct SPlayerInstanceStateLayout {
  CHECK_OFFSETOF(IPlayerInstanceState, mCurrentArea, 0x3c);
  CHECK_OFFSETOF(IPlayerInstanceState, mInventory, 0x60);
  CHECK_OFFSETOF(IPlayerInstanceState, mName, 0x108);
};
CHECK_SIZEOF(IPlayerInstanceState, 0x128);
} // namespace NGameInstanceState

// The three old games' player.
class CPlayerInstanceStateMPT : public NGameInstanceState::IPlayerInstanceState {
public:
  CFourCC GetGameId() const override;

private:
  static const CFourCC skGameId;
};
CHECK_SIZEOF(CPlayerInstanceStateMPT, 0x128);
