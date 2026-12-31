#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Where the player starts, and with what.
class CScriptSpawnPointMP1 : public CEntityMP1 {
public:
  CScriptSpawnPointMP1(const CEntityInfoMP1& info, rstl::reserved_vector< int, 41 > itemCounts, bool firstSpawn,
                       bool morphed, bool useCurrentArea);
  ~CScriptSpawnPointMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  const CTransform4f& GetTransform() const;
  int GetPowerup(const CPlayerStateMP1::EItemType& item) const;

  inline bool FirstSpawn() const { return mFirstSpawn; } // the GameCube game's name
  inline bool GetMorphed() const { return mMorphed; }

private:
  rstl::reserved_vector< int, 41 > mSpawnItems;
  bool mFirstSpawn : 1;
  bool mMorphed : 1;
  bool mUseCurrentArea : 1; // new, the name is a guess: the player stays in the area that is current
};
static_assert(sizeof(CScriptSpawnPointMP1) == 0xc8, "size of CScriptSpawnPointMP1");
