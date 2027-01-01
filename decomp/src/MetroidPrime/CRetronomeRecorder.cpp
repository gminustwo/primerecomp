#include "MetroidPrime/CRetronomeRecorder.hpp"

CRetronomeRecorder::CRetronomeRecorder() {}

void CRetronomeRecorder::ListenToAxalHandle(CAxalHandle& handle) {
  StopListening();
  if (handle.GetId() != -1) {
    mAxalHandle = handle;
    for (rstl::list< SRecorderSignalData >::iterator it = mSignals.begin(); it != mSignals.end(); ++it) {
      it->mConnection = handle.ConnectToRetronome(
          FRetronomeCallback(&*it, &SRecorderSignalData::RetronomeEventCallback), it->mOffset, it->mEventTypes);
    }
  }
}

void CRetronomeRecorder::StopListening() {
  for (rstl::list< SRecorderSignalData >::iterator it = mSignals.begin(); it != mSignals.end(); ++it) {
    it->mConnection.reset();
  }
  mAxalHandle = CAxalHandle();
  mAudioHandle.SetNull();
}

void CRetronomeRecorder::SRecorderSignalData::RetronomeEventCallback(NAxal::EEventType event, uint value,
                                                                     const NAxal::SRetronomeBeatSettings& beat) {
  if (event == NAxal::kET_Marker) {
    mMarkers |= ulong(1) << value;
  } else {
    mEvents |= ulong(1) << event;
  }
  mBeat = beat;
}

void CRetronomeRecorder::ListenToAudioHandle(CAudioHandle& handle) {
  StopListening();
  if (handle.IsValid()) {
    mAudioHandle = handle;
    for (rstl::list< SRecorderSignalData >::iterator it = mSignals.begin(); it != mSignals.end(); ++it) {
      it->mConnection = handle.ConnectToRetronome(
          FRetronomeCallback(&*it, &SRecorderSignalData::RetronomeEventCallback), it->mOffset, it->mEventTypes);
    }
  }
}

void CRetronomeRecorder::Update(CStateManager& mgr) {
  if (mSignals.empty()) {
    return;
  }
  for (rstl::list< SRecorderSignalData >::iterator it = mSignals.begin(); it != mSignals.end(); ++it) {
    for (ulong marker = 1; marker < 64; ++marker) {
      if ((it->mMarkers >> marker) & 1) {
        it->mSignal->Send(NAxal::kET_Marker, uint(marker), it->mBeat);
      }
    }
    for (ulong event = 0; event <= NAxal::kET_Synchronize; ++event) {
      if (uint(event) != NAxal::kET_Marker && ((it->mEvents >> event) & 1)) {
        it->mSignal->Send(NAxal::EEventType(event), 0, it->mBeat);
      }
    }
    it->mMarkers = 0;
    it->mEvents = 0;
  }
}

rstl::single_ptr< ISlot > CRetronomeRecorder::ConnectListener(FRetronomeCallback callback, float offset,
                                                              ulong eventTypes) {
  rstl::single_ptr< ISlot > result;
  for (rstl::list< SRecorderSignalData >::iterator it = mSignals.begin(); it != mSignals.end(); ++it) {
    if (it->mOffset == offset && it->mEventTypes == eventTypes) {
      result = it->mSignal->Connect(callback);
      break;
    }
  }
  if (result.get() == nullptr) {
    mSignals.push_back(SRecorderSignalData(offset, eventTypes));
    SRecorderSignalData& data = *--mSignals.end();
    data.mSignal = rstl::auto_ptr< CRetronomeSignal >(NEW CRetronomeSignal());
    result = data.mSignal->Connect(callback);
    if (mAudioHandle.IsValid()) {
      data.mConnection = mAudioHandle.ConnectToRetronome(
          FRetronomeCallback(&data, &SRecorderSignalData::RetronomeEventCallback), data.mOffset, data.mEventTypes);
    } else if (mAxalHandle.GetId() != -1) {
      data.mConnection = mAxalHandle.ConnectToRetronome(
          FRetronomeCallback(&data, &SRecorderSignalData::RetronomeEventCallback), data.mOffset, data.mEventTypes);
    }
  }
  return result;
}
