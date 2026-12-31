#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/growable_reserved_vector.hpp"

#include "types.h"

struct SLdrOrientationAxisFlags;

class CEntityGOC;
class CStateManager;

namespace NActorUtils {
// Which of the active creatures are meant: all of them.
class CValidAIPredicate {
public:
  virtual ~CValidAIPredicate() {}
  virtual bool IsValid(const CStateManager& mgr, TUniqueId id) const;
};

class CExcludeEntityPredicate : public CValidAIPredicate {
public:
  explicit inline CExcludeEntityPredicate(TUniqueId id) : mId(id) {}
  bool IsValid(const CStateManager& mgr, TUniqueId id) const override;

private:
  TUniqueId mId;
};

class CEnemyTargetingPlayerPredicate : public CValidAIPredicate {
public:
  CEnemyTargetingPlayerPredicate();
  bool IsValid(const CStateManager& mgr, TUniqueId id) const override;
};

class CEnemyNearbyPredicate : public CValidAIPredicate {
public:
  CEnemyNearbyPredicate(const CVector3f& position, float distance, const CDataEnumBitField& factions);
  bool IsValid(const CStateManager& mgr, TUniqueId id) const override;

private:
  CVector3f mPosition;
  float mDistanceSquared;
  CDataEnumBitField mFactions;
};
CHECK_SIZEOF(CEnemyNearbyPredicate, 0x80);

int count_num_active_ai_in_area(const CStateManager& mgr, TAreaId area, const CEntityGOC* exclude);
int count_num_active_ai_in_area(const CStateManager& mgr, TAreaId area, const CValidAIPredicate& predicate);
void find_active_ai_in_area(const CStateManager& mgr, TAreaId area, const CValidAIPredicate& predicate,
                            rstl::growable_reserved_vector< TUniqueId, 32 >& out);
bool any_active_ai_in_area(const CStateManager& mgr, TAreaId area, const CValidAIPredicate& predicate);
bool is_ai_actor(const CEntityGOC& entity);
bool should_freeze_for_cinematic(const CEntityGOC& entity, const CStateManager& mgr);
enum EOrientationAxisFlags { kOAF_X = 1 << 0, kOAF_Y = 1 << 1, kOAF_Z = 1 << 2 }; // names are guesses

EOrientationAxisFlags build_orientation_axis_flags(const SLdrOrientationAxisFlags& flags);
} // namespace NActorUtils
