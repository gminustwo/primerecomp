#include "MetroidPrime/CRuleValue.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

CRuleValue::CRuleValue(EType type, CInputStream& in) : mType(type) { mValue.mFourCC = in.ReadUint32(); }

bool CRuleValue::GetBool() const { return mValue.mBool; }

int CRuleValue::GetInt() const { return mValue.mInt; }

float CRuleValue::GetFloat() const { return mValue.mFloat; }

uint CRuleValue::GetFourCC() const { return mValue.mFourCC; }
