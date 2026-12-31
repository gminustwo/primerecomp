#pragma once

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

namespace NPASDatabase {
// PAS6 has an id for each parameter.
enum EFileVersion : int { kFV_Pas4 = 0x50415334, kFV_Pas6 = 0x50415336 };
}

// One of the things the animations of a state differ in, and how much it counts.
class CPASParmInfo {
public:
  enum EWeightFunction {
    kWF_Invalid = -1,
    kWF_ExactMatch,
    kWF_PercentError,
    kWF_AngularPercent,
    kWF_NoWeight
  };

  CPASParmInfo();
  CPASParmInfo(uint id, CPASAnimParm::EParmType type, EWeightFunction weightFunction, float weight,
               CPASAnimParm::UParmValue min, CPASAnimParm::UParmValue max);
  CPASParmInfo(NPASDatabase::EFileVersion version, CInputStream& in);

  void SetParameterType(CPASAnimParm::EParmType type);
  void SetWeightFunction(EWeightFunction weightFunction);
  void SetParameterWeight(float weight);
  void SetParameterMinValue(CPASAnimParm::UParmValue min);
  void SetParameterMaxValue(CPASAnimParm::UParmValue max);
  void PutTo(NPASDatabase::EFileVersion version, COutputStream& out) const;

  // The game inlines these; the names are the older games'.
  inline uint GetId() const { return mId; }
  inline CPASAnimParm::EParmType GetParameterType() const { return mType; }
  inline EWeightFunction GetWeightFunction() const { return mWeightFunction; }
  inline float GetParameterWeight() const { return mWeight; }
  inline const CPASAnimParm::UParmValue& GetParameterMinValue() const { return mMin; }
  inline const CPASAnimParm::UParmValue& GetParameterMaxValue() const { return mMax; }

private:
  uint mId;
  CPASAnimParm::EParmType mType;
  EWeightFunction mWeightFunction;
  float mWeight;
  CPASAnimParm::UParmValue mMin;
  CPASAnimParm::UParmValue mMax;
};
CHECK_SIZEOF(CPASParmInfo, 0x18);
