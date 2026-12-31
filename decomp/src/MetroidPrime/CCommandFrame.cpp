#include "MetroidPrime/CCommandFrame.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "rstl/reserve_by_doubling.hpp"

// How many bits a number below count takes. The name is a guess.
static inline uint bits_for(uint count) { return 32 - __builtin_clz(count - 1); }

template < typename Map >
static inline void make_room(Map& map) {
  rstl::reserve_by_doubling(map, ulong(long(map.size()) + 1), 1);
}

// The keys that weren't there in the frame before, and whether any value follows.
template < typename Map >
static inline bool write_changes(COutputBitStream& out, const Map& map) {
  uint added = 0;
  for (const auto& info : map.values()) {
    if (!info.mOld) {
      added += info.mChanged;
    }
  }
  if (added != 0) {
    out.WriteBits(1, 1);
    out.WriteBits(added, 32);
    for (int i = 0; i < map.size(); ++i) {
      if (!map.values()[i].mOld && map.values()[i].mChanged) {
        out.WriteBits(map.keys()[i].GetId(), 32);
      }
    }
  } else {
    out.WriteBits(0, 1);
  }
  for (const auto& info : map.values()) {
    if (info.mChanged) {
      out.WriteBits(1, 1);
      return true;
    }
  }
  out.WriteBits(0, 1);
  return false;
}

int CCommandFrame::GetVersion() { return 10; }

void CCommandFrame::WriteFrameToStream(COutputBitStream& out) const {
  out.WriteBits(mControlSchemeChanged, 1);
  if (mControlSchemeChanged) {
    out.WriteBits(mControlScheme.GetId(), 32);
  }
  if (write_changes(out, mAnalog)) {
    for (const SAnalogCommandInfo& info : mAnalog.values()) {
      if (info.mChanged) {
        out.WriteBits(1, 1);
        out.WriteReal32(info.mValue);
      } else {
        out.WriteBits(0, 1);
      }
    }
  }
  if (write_changes(out, mDigital)) {
    for (const SDigitalCommandInfo& info : mDigital.values()) {
      if (info.mChanged) {
        out.WriteBits(1, 1);
        static uint sBits = bits_for(4);
        out.WriteBits(info.mValue, sBits);
      } else {
        out.WriteBits(0, 1);
      }
    }
  }
}

void CCommandFrame::ReadFrameFromStream(CInputBitStream& in) {
  mLive = false;
  UpdateFiltering();
  if (in.ReadBits(1) == 1) {
    mControlScheme = CDataEnumValue(in.ReadBits(32), CObjectId::Invalid());
    CPlayerControls::SetCurrentControlScheme(0, mControlScheme);
    CPlayerControls::SyncScriptedChanges();
  }
  if (in.ReadBits(1) == 1) {
    const uint count = in.ReadBits(32);
    for (uint i = 0; i < count; ++i) {
      mAnalog.insert_sorted(CDataEnumValue(in.ReadBits(32), CObjectId::Invalid()), SAnalogCommandInfo(0.0f));
    }
  }
  if (in.ReadBits(1) == 1) {
    for (SAnalogCommandInfo& info : mAnalog.values()) {
      if (in.ReadBits(1) == 1) {
        info.mValue = in.ReadReal32();
      }
    }
  }
  if (in.ReadBits(1) == 1) {
    const uint count = in.ReadBits(32);
    for (uint i = 0; i < count; ++i) {
      mDigital.insert_sorted(CDataEnumValue(in.ReadBits(32), CObjectId::Invalid()),
                             SDigitalCommandInfo(IDynamicControl::kDI_None));
    }
  }
  if (in.ReadBits(1) == 1) {
    for (SDigitalCommandInfo& info : mDigital.values()) {
      if (in.ReadBits(1) == 1) {
        static uint sBits = bits_for(4);
        info.mValue = EDigitalInput(in.ReadBits(sBits));
      }
    }
  }
}

void CCommandFrame::UpdateFiltering() {
  mDisabled = mNextDisabled;
  mSpoofs = mNextSpoofs;
  mNextSpoofs.clear();
}

void CCommandFrame::BeginFrameFromControlMapper(const CFinalInput& input) {
  mLive = true;
  UpdateFiltering();
  const CDataEnumValue previous = mControlScheme;
  mControlScheme = CPlayerControls::GetCurrentControlScheme(input.GetControllerIndex());
  mControlSchemeChanged = previous.GetId() != mControlScheme.GetId();
  for (SAnalogCommandInfo& info : mAnalog.values()) {
    info.mOld = true;
    info.mChanged = false;
    info.mRead = false;
  }
  for (SDigitalCommandInfo& info : mDigital.values()) {
    info.mOld = true;
    info.mChanged = false;
    info.mRead = false;
  }
  const uint count = NControlMapper::GetDefinedCommandCount(input);
  mAnalog.reserve(count);
  mDigital.reserve(count);
}

float CCommandFrame::GetAnalogInput(const CDataEnumValue& command, const CFinalInput& input, EFilterMode mode) const {
  if (!command.IsValid()) {
    return 0.0f;
  }
  if (mode == kFM_Filtered) {
    if (mCameraConsumedInput) {
      return 0.0f;
    }
    if (const SSpoofCommandValues* spoof = mSpoofs.find_sorted(command)) {
      return spoof->mAnalog;
    }
    if (GetCommandDisabled(command)) {
      return 0.0f;
    }
  }
  if (SAnalogCommandInfo* info = mAnalog.find_sorted(command)) {
    if (!info->mRead) {
      info->mValue = NControlMapper::GetAnalogInput(command, input);
      info->mRead = true;
      if (info->mWritten != info->mValue) {
        info->mWritten = info->mValue;
        info->mChanged = true;
      }
    }
    return info->mValue;
  }
  if (!mLive) {
    return 0.0f;
  }
  const float value = NControlMapper::GetAnalogInput(command, input);
  make_room(mAnalog);
  mAnalog.insert_sorted(command, SAnalogCommandInfo(value));
  return value;
}

bool CCommandFrame::GetCommandDisabled(const CDataEnumValue& command) const {
  uint disabled = mDisabled.mAll;
  if (const uint* count = mDisabled.mCommands.find_sorted(command)) {
    disabled += *count;
  }
  if (const uint* count = mDisabled.mExcluded.find_sorted(command)) {
    return disabled > *count;
  }
  return disabled != 0;
}

bool CCommandFrame::GetDigitalPressedInput(const CDataEnumValue& command, const CFinalInput& input,
                                           EFilterMode mode) const {
  return GetDigitalValue(command, input, mode) == IDynamicControl::kDI_Pressed;
}

CCommandFrame::EDigitalInput CCommandFrame::GetDigitalValue(const CDataEnumValue& command, const CFinalInput& input,
                                                            EFilterMode mode) const {
  if (!command.IsValid()) {
    return IDynamicControl::kDI_None;
  }
  if (mode == kFM_Filtered) {
    if (mCameraConsumedInput) {
      return IDynamicControl::kDI_None;
    }
    if (const SSpoofCommandValues* spoof = mSpoofs.find_sorted(command)) {
      return spoof->mDigital;
    }
    if (GetCommandDisabled(command)) {
      return IDynamicControl::kDI_None;
    }
  }
  if (SDigitalCommandInfo* info = mDigital.find_sorted(command)) {
    if (!info->mRead) {
      info->mValue = NControlMapper::GetDigitalInput(command, input);
      info->mRead = true;
      if (info->mWritten != info->mValue) {
        info->mWritten = info->mValue;
        info->mChanged = true;
      }
    }
    return info->mValue;
  }
  if (!mLive) {
    return IDynamicControl::kDI_None;
  }
  const EDigitalInput value = NControlMapper::GetDigitalInput(command, input);
  make_room(mDigital);
  mDigital.insert_sorted(command, SDigitalCommandInfo(value));
  return value;
}

bool CCommandFrame::GetDigitalHeldInput(const CDataEnumValue& command, const CFinalInput& input,
                                        EFilterMode mode) const {
  const EDigitalInput value = GetDigitalValue(command, input, mode);
  return value == IDynamicControl::kDI_Pressed || value == IDynamicControl::kDI_Held;
}

bool CCommandFrame::GetDigitalReleasedInput(const CDataEnumValue& command, const CFinalInput& input,
                                            EFilterMode mode) const {
  return GetDigitalValue(command, input, mode) == IDynamicControl::kDI_Released;
}

template < typename Map >
static inline void start(Map& counts, const CDataEnumValue& command) {
  if (uint* count = counts.find_sorted(command)) {
    ++*count;
    return;
  }
  make_room(counts);
  counts.insert_sorted(command, 1u);
}

template < typename Map >
static inline void stop(Map& counts, const CDataEnumValue& command) {
  if (uint* count = counts.find_sorted(command)) {
    if (*count != 0) {
      --*count;
    }
  }
}

void CCommandFrame::DisableCommandStartNextFrame(const CDataEnumValue& command) {
  start(mNextDisabled.mCommands, command);
}

void CCommandFrame::DisableCommandStopNextFrame(const CDataEnumValue& command) {
  stop(mNextDisabled.mCommands, command);
}

void CCommandFrame::DisableAllCommandsStartNextFrame() { ++mNextDisabled.mAll; }

void CCommandFrame::DisableAllCommandsExcludesCommandStartNextFrame(const CDataEnumValue& command) {
  start(mNextDisabled.mExcluded, command);
}

void CCommandFrame::DisableAllCommandsExcludesCommandStopNextFrame(const CDataEnumValue& command) {
  stop(mNextDisabled.mExcluded, command);
}

void CCommandFrame::DisableAllCommandsStopNextFrame() {
  if (mNextDisabled.mAll != 0) {
    --mNextDisabled.mAll;
  }
}

void CCommandFrame::SpoofDigitalNotHeldOnceNextFrame(const CDataEnumValue& command) {
  make_room(mNextSpoofs);
  const SSpoofCommandValues values(0.0f, IDynamicControl::kDI_None);
  mNextSpoofs.insert_or_assign(command, values);
}

void CCommandFrame::SpoofDigitalPressedAndAnalogInputOnceNextFrame(const CDataEnumValue& command, float value) {
  make_room(mNextSpoofs);
  const SSpoofCommandValues values(value, IDynamicControl::kDI_Pressed);
  mNextSpoofs.insert_or_assign(command, values);
}

void CCommandFrame::SpoofDigitalHeldAndAnalogInputOnceNextFrame(const CDataEnumValue& command, float value) {
  make_room(mNextSpoofs);
  const SSpoofCommandValues values(value, IDynamicControl::kDI_Held);
  mNextSpoofs.insert_or_assign(command, values);
}

void CCommandFrame::SpoofDigitalReleasedOnceNextFrame(const CDataEnumValue& command) {
  make_room(mNextSpoofs);
  const SSpoofCommandValues values(0.0f, IDynamicControl::kDI_Released);
  mNextSpoofs.insert_or_assign(command, values);
}
