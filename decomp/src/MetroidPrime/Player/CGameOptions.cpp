#include "MetroidPrime/Player/CGameOptions.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionBool.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionEnum.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionInt.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionReal.hpp"
#include "rstl/reserve_more.hpp"

static const uint skMagic = 'OPDA';
static const uint skVersion = 0;

// The names are guesses.
static const uint skSoundEffectsVolume = 0xaa399d45;
static const uint skMusicVolume = 0x9a9b8f7d;

static const ETypedefInterfaceType skRealOption = ETypedefInterfaceType(0xf0d3112c);
static const ETypedefInterfaceType skBoolOption = ETypedefInterfaceType(0xeeba1127);
static const ETypedefInterfaceType skIntOption = ETypedefInterfaceType(0xae78ba5f);
static const ETypedefInterfaceType skEnumOption = ETypedefInterfaceType(0xfd6ab794);

CGameOptions::CGameOptions() {}

CGameOptions::CGameOptions(CInputBitStream& in) { UpdateValuesFromStream(in); }

static inline CDataEnumValue ReadId(CInputBitStream& in) {
  const uint id = in.ReadBits(32);
  return CDataEnumValue(id, CObjectId::Invalid());
}

void CGameOptions::UpdateValuesFromStream(CInputBitStream& in) {
  if (in.ReadBits(32) == skMagic) {
    uint bitsLeft = in.ReadBits(32);
    const uint version = in.ReadBits(8);
    bitsLeft -= 8;
    if (version == skVersion) {
      const uint realCount = in.ReadBits(32);
      mReals.reserve(realCount);
      for (uint i = 0; i < realCount; ++i) {
        const CDataEnumValue option = ReadId(in);
        const float value = in.ReadReal32();
        rstl::reserve_more(mReals, 1);
        if (mReals.find_sorted(option) != nullptr) {
          SetRealValue(option, value);
        } else {
          mReals.insert_sorted(option, TOption< float >(value, value));
        }
      }
      bitsLeft -= 32 + realCount * 64;
      const uint boolCount = in.ReadBits(32);
      mBools.reserve(boolCount);
      for (uint i = 0; i < boolCount; ++i) {
        const CDataEnumValue option = ReadId(in);
        const bool value = in.ReadBits(1) == 1;
        rstl::reserve_more(mBools, 1);
        if (mBools.find_sorted(option) != nullptr) {
          SetBoolValue(option, value);
        } else {
          mBools.insert_sorted(option, TOption< bool >(value, value));
        }
      }
      bitsLeft -= 32 + boolCount * 33;
      const uint intCount = in.ReadBits(32);
      mInts.reserve(intCount);
      for (uint i = 0; i < intCount; ++i) {
        const CDataEnumValue option = ReadId(in);
        const int value = int(in.ReadBits(32));
        rstl::reserve_more(mInts, 1);
        if (mInts.find_sorted(option) != nullptr) {
          SetIntValue(option, value);
        } else {
          mInts.insert_sorted(option, TOption< int >(value, value));
        }
      }
      bitsLeft -= 32 + intCount * 64;
      const uint enumCount = in.ReadBits(32);
      mEnums.reserve(enumCount);
      for (uint i = 0; i < enumCount; ++i) {
        const CDataEnumValue option = ReadId(in);
        const CDataEnumValue value = ReadId(in);
        rstl::reserve_more(mEnums, 1);
        if (mEnums.find_sorted(option) != nullptr) {
          SetEnumValue(option, value);
        } else {
          mEnums.insert_sorted(option, TOption< CDataEnumValue >(value, value));
        }
      }
      bitsLeft -= 32 + enumCount * 64;
    }
    // What a later version has more. As in the game, this never ends if the rest isn't a multiple of 32 bits.
    while (bitsLeft != 0) {
      in.ReadBits(bitsLeft < 32 ? bitsLeft : 32);
      bitsLeft -= 32;
    }
  } else {
    // An older file: two volumes in percent and two switches
    const uint soundEffectsVolume = in.ReadBits(7);
    const uint musicVolume = in.ReadBits(7);
    in.ReadBits(1);
    in.ReadBits(1);
    mReals.reserve(2);
    const CDataEnumValue soundEffectsOption(skSoundEffectsVolume);
    mReals.insert_sorted(soundEffectsOption, TOption< float >(-1.f, -1.f));
    SetRealValue(soundEffectsOption, float(soundEffectsVolume) / 100.f);
    const CDataEnumValue musicOption(skMusicVolume);
    mReals.insert_sorted(musicOption, TOption< float >(-1.f, -1.f));
    SetRealValue(musicOption, float(musicVolume) / 100.f);
  }
}

CGameOptions::~CGameOptions() {}

void CGameOptions::SetRealValue(const CDataEnumValue& option, float value) {
  TOption< float >* const found = mReals.find_sorted(option);
  if (found != nullptr) {
    if (found->mValue != value) {
      found->mValue = value;
      mRealChanged.Send(option, value);
    }
    if (option.GetId() == skSoundEffectsVolume) {
      CAudioManager::SetSoundEffectsVolume(value);
    } else if (option.GetId() == skMusicVolume) {
      CAudioManager::SetMusicVolume(value);
    }
  }
}

void CGameOptions::SetBoolValue(const CDataEnumValue& option, bool value) {
  TOption< bool >* const found = mBools.find_sorted(option);
  if (found != nullptr) {
    if (found->mValue != value) {
      found->mValue = value;
      mBoolChanged.Send(option, value);
    }
  }
}

void CGameOptions::SetIntValue(const CDataEnumValue& option, int value) {
  TOption< int >* const found = mInts.find_sorted(option);
  if (found != nullptr) {
    if (found->mValue != value) {
      found->mValue = value;
      mIntChanged.Send(option, value);
    }
  }
}

void CGameOptions::SetEnumValue(const CDataEnumValue& option, const CDataEnumValue& value) {
  TOption< CDataEnumValue >* const found = mEnums.find_sorted(option);
  if (found != nullptr) {
    if (!(found->mValue == value)) {
      found->mValue = value;
      mEnumChanged.Send(option, value);
    }
  }
}

inline uint CGameOptions::CalculateBitsAfterSize() const {
  return 8 + (32 + mReals.size() * 64) + (32 + mBools.size() * 33) + (32 + mInts.size() * 64) + (32 + mEnums.size() * 64);
}

void CGameOptions::PutTo(COutputBitStream& out) const {
  const uint bits = CalculateBitsAfterSize();
  out.WriteBits(skMagic, 32);
  out.WriteBits(bits, 32);
  out.WriteBits(skVersion, 8);
  const uint realCount = mReals.size();
  out.WriteBits(realCount, 32);
  for (uint i = 0; i < realCount; ++i) {
    out.WriteBits(mReals.keys()[i].GetId(), 32);
    out.WriteReal32(mReals.values()[i].mValue);
  }
  const uint boolCount = mBools.size();
  out.WriteBits(boolCount, 32);
  for (uint i = 0; i < boolCount; ++i) {
    out.WriteBits(mBools.keys()[i].GetId(), 32);
    out.WriteBits(mBools.values()[i].mValue, 1);
  }
  const uint intCount = mInts.size();
  out.WriteBits(intCount, 32);
  for (uint i = 0; i < intCount; ++i) {
    out.WriteBits(mInts.keys()[i].GetId(), 32);
    out.WriteBits(uint(mInts.values()[i].mValue), 32);
  }
  const uint enumCount = mEnums.size();
  out.WriteBits(enumCount, 32);
  for (uint i = 0; i < enumCount; ++i) {
    out.WriteBits(mEnums.keys()[i].GetId(), 32);
    out.WriteBits(mEnums.values()[i].mValue.GetId(), 32);
  }
}

uint CGameOptions::CalculateTotalBitsToWrite() const { return 32 + 32 + CalculateBitsAfterSize(); }

void CGameOptions::Initialize(const TSLdrVector< rstl::rc_ptr< SLdrIGameOption > >& options) {
  uint realCount = 0;
  uint boolCount = 0;
  uint intCount = 0;
  uint enumCount = 0;
  for (const rstl::rc_ptr< SLdrIGameOption >& option : options) {
    switch (option->GetTypedefInterfaceType()) {
    case skRealOption:
      ++realCount;
      break;
    case skBoolOption:
      ++boolCount;
      break;
    case skIntOption:
      ++intCount;
      break;
    case skEnumOption:
      ++enumCount;
      break;
    default:
      break;
    }
  }
  mReals.reserve(realCount);
  mBools.reserve(boolCount);
  mInts.reserve(intCount);
  mEnums.reserve(enumCount);
  for (const rstl::rc_ptr< SLdrIGameOption >& option : options) {
    switch (option->GetTypedefInterfaceType()) {
    case skRealOption: {
      const SLdrGameOptionReal& definition = static_cast< const SLdrGameOptionReal& >(*option);
      rstl::reserve_more(mReals, 1);
      TOption< float >& added = mReals.insert_unique_sorted(definition.x8_, TOption< float >(definition.x28_, definition.x28_));
      added.mDefault = definition.x28_;
      break;
    }
    case skBoolOption: {
      const SLdrGameOptionBool& definition = static_cast< const SLdrGameOptionBool& >(*option);
      rstl::reserve_more(mBools, 1);
      TOption< bool >& added = mBools.insert_unique_sorted(definition.x8_, TOption< bool >(definition.x28_, definition.x28_));
      added.mDefault = definition.x28_;
      break;
    }
    case skIntOption: {
      const SLdrGameOptionInt& definition = static_cast< const SLdrGameOptionInt& >(*option);
      rstl::reserve_more(mInts, 1);
      TOption< int >& added = mInts.insert_unique_sorted(definition.x8_, TOption< int >(int(definition.x28_), int(definition.x28_)));
      added.mDefault = int(definition.x28_);
      break;
    }
    case skEnumOption: {
      const SLdrGameOptionEnum& definition = static_cast< const SLdrGameOptionEnum& >(*option);
      rstl::reserve_more(mEnums, 1);
      TOption< CDataEnumValue >& added = mEnums.insert_unique_sorted(definition.x8_, TOption< CDataEnumValue >(definition.xc_, definition.xc_));
      added.mDefault = definition.xc_;
      break;
    }
    default:
      break;
    }
  }
}

void CGameOptions::RestoreDefaults() {
  for (const CDataEnumValue& option : mReals.keys()) {
    RestoreRealDefault(option);
  }
  for (const CDataEnumValue& option : mBools.keys()) {
    RestoreBoolDefault(option);
  }
  for (const CDataEnumValue& option : mInts.keys()) {
    RestoreIntDefault(option);
  }
  for (const CDataEnumValue& option : mEnums.keys()) {
    RestoreEnumDefault(option);
  }
}

void CGameOptions::RestoreRealDefault(const CDataEnumValue& option) {
  const TOption< float >* const found = mReals.find_sorted(option);
  if (found != nullptr) {
    SetRealValue(option, found->mDefault);
  }
}

void CGameOptions::RestoreBoolDefault(const CDataEnumValue& option) {
  const TOption< bool >* const found = mBools.find_sorted(option);
  if (found != nullptr) {
    SetBoolValue(option, found->mDefault);
  }
}

void CGameOptions::RestoreIntDefault(const CDataEnumValue& option) {
  const TOption< int >* const found = mInts.find_sorted(option);
  if (found != nullptr) {
    SetIntValue(option, found->mDefault);
  }
}

void CGameOptions::RestoreEnumDefault(const CDataEnumValue& option) {
  const TOption< CDataEnumValue >* const found = mEnums.find_sorted(option);
  if (found != nullptr) {
    SetEnumValue(option, found->mDefault);
  }
}

float CGameOptions::GetRealValue(const CDataEnumValue& option) const {
  const TOption< float >* const found = mReals.find_sorted(option);
  return found != nullptr ? found->mValue : 0.f;
}

bool CGameOptions::GetBoolValue(const CDataEnumValue& option) const {
  const TOption< bool >* const found = mBools.find_sorted(option);
  return found != nullptr ? found->mValue : false;
}

int CGameOptions::GetIntValue(const CDataEnumValue& option) const {
  const TOption< int >* const found = mInts.find_sorted(option);
  return found != nullptr ? found->mValue : 0;
}

const CDataEnumValue& CGameOptions::GetEnumValue(const CDataEnumValue& option) const {
  const TOption< CDataEnumValue >* const found = mEnums.find_sorted(option);
  return found != nullptr ? found->mValue : CDataEnumValue::Invalid();
}

rstl::single_ptr< ISlot >
CGameOptions::ConnectGameOptionRealChanged(TFunctorR< void, const CDataEnumValue&, const float > callback) {
  return mRealChanged.Connect(callback);
}

rstl::single_ptr< ISlot >
CGameOptions::ConnectGameOptionBoolChanged(TFunctorR< void, const CDataEnumValue&, const bool > callback) {
  return mBoolChanged.Connect(callback);
}

rstl::single_ptr< ISlot >
CGameOptions::ConnectGameOptionIntChanged(TFunctorR< void, const CDataEnumValue&, const int > callback) {
  return mIntChanged.Connect(callback);
}

rstl::single_ptr< ISlot >
CGameOptions::ConnectGameOptionEnumChanged(TFunctorR< void, const CDataEnumValue&, const CDataEnumValue& > callback) {
  return mEnumChanged.Connect(callback);
}
