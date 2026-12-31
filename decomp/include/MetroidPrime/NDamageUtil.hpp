#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/growable_reserved_vector.hpp"

class CDamageDescriptor;
class CDamageInfo;
class CDamageResult;
class CEntityGOC;
class CMotionSpline;
class CStateManager;
class CTakeDamageGOC;

namespace NDamageUtil {
// Who does the damage to whom. The names are guesses.
struct SDamageParameters {
  enum EKind { kK_Blocker, kK_Direct };

  inline SDamageParameters(TUniqueId originator, TUniqueId target, EKind kind)
  : mOriginatorId(originator), mTargetId(target), mKind(kind) {}

  TUniqueId mOriginatorId;
  TUniqueId mTargetId;
  EKind mKind;
};
CHECK_SIZEOF(SDamageParameters, 0xc);

typedef rstl::growable_reserved_vector< TUniqueId, 32 > TIgnoreList;
typedef TFunctorR< void, CStateManager&, const CDamageResult& > TDamageCallback;

// To the target, then to what is within the radius; ignored are left out.
void ApplyDamage(CStateManager& mgr, TUniqueId attacker, TUniqueId target, const CDamageInfo& damage,
                 const TDamageCallback& callback, const TIgnoreList& ignored);
void ApplyDamage(CStateManager& mgr, TUniqueId attacker, TUniqueId target, const CDamageInfo& damage,
                 const CDamageInfo& radiusDamage, const TDamageCallback& callback, const TIgnoreList& ignored);
void ApplyDamageDirectly(CStateManager& mgr, TUniqueId attacker, TUniqueId target, const CDamageInfo& damage,
                         const TDamageCallback& callback);
// To what is within the radius around the attacker, or around a part of a spline.
void ApplyDamageToWorld(CStateManager& mgr, TUniqueId attacker, TUniqueId ignored, const CDamageInfo& damage,
                        const TDamageCallback& callback);
void ApplyDamageToWorld(CStateManager& mgr, TUniqueId attacker, const TIgnoreList& ignored,
                        const CDamageInfo& damage, const TDamageCallback& callback);
void ApplyDamageToWorld(CStateManager& mgr, TUniqueId attacker, const TIgnoreList& ignored,
                        const CDamageInfo& damage, const CMotionSpline& spline, float from, float to,
                        const TDamageCallback& callback);
bool HasDamageResponse(const CStateManager& mgr, TUniqueId target, const CDamageDescriptor& damage);
const CTakeDamageGOC* GetTakeDamage(const CStateManager& mgr, const CEntityGOC& entity);
CTakeDamageGOC* TakeDamage(const CStateManager& mgr, const CEntityGOC& entity);
bool IsWithinDamageRadius(const CStateManager& mgr, TUniqueId attacker, TUniqueId target, float radius);
bool HasDamage(const rstl::array< float, 5 >& damage);
float GetTotalDamage(const rstl::array< float, 5 >& damage);
} // namespace NDamageUtil
