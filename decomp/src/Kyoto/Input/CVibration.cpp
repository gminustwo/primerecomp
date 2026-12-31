#include "Kyoto/Input/CVibration.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CVibrationData.hpp"
#include "Kyoto/Input/CVibrationHelper.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

CVibrationData::CVibrationData(CInputStream& in, ulong size) {
  mData.resize_uninitialized(size);
  in.ReadBytes(mData.data(), mData.size());
}

rstl::single_ptr< CVibration > CVibration::Create(IObjectStore& store, const CObjectId& id, const CObjectId& areaId) {
  if (id == gkInvalidAssetId) {
    return rstl::single_ptr< CVibration >();
  }
  return rstl::single_ptr< CVibration >(NEW CVibration(store, id, areaId));
}

CVibration::CVibration(IObjectStore& store, const CObjectId& id, const CObjectId& areaId)
: mData(store.GetObj(CObjectTag('VIBR', id, areaId, nullptr)))
, mHelper(NEW CVibrationHelper(mData->GetData(), mData->GetSize())) {}

CVibration::~CVibration() { mHelper = nullptr; }

void CVibration::SetPaused(bool paused) {
  if (mHelper.get() != nullptr) {
    mHelper->SetPaused(paused);
  }
}

void CVibration::SetModulation(const NController::SLRAState& left, const NController::SLRAState& right) {
  if (mHelper.get() != nullptr) {
    mHelper->SetModulation(left, right);
  }
}

bool CVibration::GetIsPlaying() const { return mHelper.get() != nullptr ? mHelper->GetIsPlaying() : false; }

float CVibration::GetCurrentTime() const { return mHelper.get() != nullptr ? mHelper->GetCurrentTime() : 0.f; }

float CVibration::GetDuration() const { return mHelper.get() != nullptr ? mHelper->GetDuration() : 0.f; }

CVibrationHelper* CVibration::VibrationHelper() { return mHelper.get(); }

const CFactoryFnReturn FVibrationFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                           IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CVibrationData* const object = NEW CVibrationData(in, form.GetSize());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CVibrationData >(object));
}

extern const SFactoryDefinition FVibrationFactoryDef;
const SFactoryDefinition FVibrationFactoryDef = {&FVibrationFactory, 0, 'VIBR'};
