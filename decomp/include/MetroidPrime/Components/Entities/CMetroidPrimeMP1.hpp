#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CObjectId;
struct SLdrIceAttackWeights_MP1Typedef;
struct SLdrMetroidPrimeData_MP1Typedef;

// Only its size and how it is made are known here.
class CMetroidPrimeDataMP1 {
public:
  CMetroidPrimeDataMP1(const SLdrMetroidPrimeData_MP1Typedef& properties, const CObjectId& areaId);
  CMetroidPrimeDataMP1(const CMetroidPrimeDataMP1& other);
  ~CMetroidPrimeDataMP1();
  CMetroidPrimeDataMP1& operator=(const CMetroidPrimeDataMP1& other);

private:
  ulong x0_[0x27f]; // it has pointers
};
CHECK_SIZEOF(CMetroidPrimeDataMP1, 0x13f8);

// Only its size and its attack weights are known here, until the class is written: then its own header takes over.
class CMetroidPrimeMP1 : public CEntityMP1 {
public:
  enum EAttackType { kAT_Unknown0 }; // its values are not known yet

  // How likely each attack is.
  class CMetroidPrimeAttackWeights {
  public:
    explicit CMetroidPrimeAttackWeights(const SLdrIceAttackWeights_MP1Typedef& properties);

    float GetAttackWeight(EAttackType type) const;

  private:
    rstl::reserved_vector< float, 14 > mWeights;
  };

  // Something for the missiles to aim at.
  class CMissileTarget : public CPhysicsActorMP1 {
  public:
    inline explicit CMissileTarget(const CEntityInfoMP1& info)
    : CPhysicsActorMP1(info, CTransform4f::skIdentity, CModelDataMP1(),
                       CMaterialListMP1(kMT_Target, kMT_ExcludeFromRadar),
                       CAABox(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f)), SMoverData(1.f),
                       CActorParametersMP1(), 0.3f, 0.1f) {}
    ~CMissileTarget() override;
  };

  ~CMetroidPrimeMP1() override;

private:
  char x20_[0x1ee0];
};
CHECK_SIZEOF(CMetroidPrimeMP1, 0x1f00);
