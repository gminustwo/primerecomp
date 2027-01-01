#include "MetroidPrime/FSM/CFSMProperties.hpp"

CFSMProperties::CFSMProperties(SLdrFSMEditorData* data) : mData(data) {}

const SLdrFSMEditorData* CFSMProperties::GetData(uint type) const { return Find(type); }

bool CFSMProperties::IsDataType(uint type) const { return mData != nullptr && mData->mType == type; }

uint CFSMProperties::GetDataTypeCRC32() const { return mData != nullptr ? mData->mType : uint(-1); }
