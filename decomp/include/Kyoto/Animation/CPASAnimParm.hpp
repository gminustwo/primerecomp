#pragma once

#include "types.h"

// What an animation is chosen by: up to eight of these.
class CPASAnimParm {
public:
  enum EParmType {
    kPT_None = -1,
    kPT_Int32 = 0,
    kPT_UInt32 = 1,
    kPT_Float = 2,
    kPT_Bool = 3,
    kPT_Enum = 4,
    kPT_Hash = 5
  };
  union UParmValue {
    inline UParmValue() {}
    inline UParmValue(const UParmValue& other) : mUint(other.mUint) {}
    inline UParmValue& operator=(const UParmValue& other) {
      mUint = other.mUint;
      return *this;
    }

    int mInt;
    uint mUint;
    float mFloat;
    bool mBool;
  };

  CPASAnimParm(UParmValue value, EParmType type);
  static CPASAnimParm NoParameter();
  static CPASAnimParm FromInt32(int value);
  static CPASAnimParm FromUint32(uint value);
  static CPASAnimParm FromReal32(float value);
  static CPASAnimParm FromBool(bool value);
  static CPASAnimParm FromEnum(int value);
  static CPASAnimParm FromHash(uint value);
  int GetInt32Value() const;
  uint GetUint32Value() const;
  float GetReal32Value() const;
  bool GetBoolValue() const;
  int GetEnumValue() const;
  uint GetHashValue() const;

  // The game inlines these; the names are the older games'.
  inline const UParmValue& GetParameterValue() const { return mValue; }
  inline EParmType GetParameterType() const { return mType; }

private:
  UParmValue mValue;
  EParmType mType;
};
CHECK_SIZEOF(CPASAnimParm, 0x8);
