#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLiquidVolumeData.hpp"
#include "rstl/construct.hpp"

// A liquid something is in, with a copy of its properties.
class CLiquidVolumeDataWrapper {
public:
  // The game inlines all of these.
  inline CLiquidVolumeDataWrapper() : mId(kInvalidUniqueId) {}
  inline explicit CLiquidVolumeDataWrapper(TUniqueId id) : mId(id) {}
  inline CLiquidVolumeDataWrapper(TUniqueId id, const SLdrLiquidVolumeData& data)
  : mId(id), mData(SLdrLiquidVolumeData::MakeCopy(data)) {}
  inline CLiquidVolumeDataWrapper(CLiquidVolumeDataWrapper&& other)
  : mId(other.mId), mData(rstl::move(other.mData)) {}

  inline TUniqueId GetId() const { return mId; }
  inline const SLdrLiquidVolumeData& GetData() const { return mData; }
  inline bool operator==(const CLiquidVolumeDataWrapper& other) const { return mId == other.mId; }

private:
  TUniqueId mId;
  SLdrLiquidVolumeData mData;
};
CHECK_SIZEOF(CLiquidVolumeDataWrapper, 0x90);
