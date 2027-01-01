#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CInputBitStream;
class COutputBitStream;
struct SLdrIGameOption;

// The options of the new engine's games: numbers, switches and choices, each with an id. The names of the fields are guesses.
class CGameOptions {
public:
  template < typename T >
  struct TOption {
    inline TOption(const T& value, const T& defaultValue) : mValue(value), mDefault(defaultValue) {}

    T mValue;
    T mDefault;
  };

  CGameOptions();
  CGameOptions(CInputBitStream& in);
  ~CGameOptions();

  void UpdateValuesFromStream(CInputBitStream& in);
  void PutTo(COutputBitStream& out) const;
  uint CalculateTotalBitsToWrite() const;
  void Initialize(const TSLdrVector< rstl::rc_ptr< SLdrIGameOption > >& options);

  void SetRealValue(const CDataEnumValue& option, float value);
  void SetBoolValue(const CDataEnumValue& option, bool value);
  void SetIntValue(const CDataEnumValue& option, int value);
  void SetEnumValue(const CDataEnumValue& option, const CDataEnumValue& value);
  void RestoreDefaults();
  void RestoreRealDefault(const CDataEnumValue& option);
  void RestoreBoolDefault(const CDataEnumValue& option);
  void RestoreIntDefault(const CDataEnumValue& option);
  void RestoreEnumDefault(const CDataEnumValue& option);
  float GetRealValue(const CDataEnumValue& option) const;
  bool GetBoolValue(const CDataEnumValue& option) const;
  int GetIntValue(const CDataEnumValue& option) const;
  const CDataEnumValue& GetEnumValue(const CDataEnumValue& option) const;

  // Until the slot is gone, the function is called after each change.
  rstl::single_ptr< ISlot > ConnectGameOptionRealChanged(TFunctorR< void, const CDataEnumValue&, const float > callback);
  rstl::single_ptr< ISlot > ConnectGameOptionBoolChanged(TFunctorR< void, const CDataEnumValue&, const bool > callback);
  rstl::single_ptr< ISlot > ConnectGameOptionIntChanged(TFunctorR< void, const CDataEnumValue&, const int > callback);
  rstl::single_ptr< ISlot >
  ConnectGameOptionEnumChanged(TFunctorR< void, const CDataEnumValue&, const CDataEnumValue& > callback);

  inline const rstl::key_value_vector< CDataEnumValue, TOption< float > >& GetReals() const { return mReals; }
  inline const rstl::key_value_vector< CDataEnumValue, TOption< bool > >& GetBools() const { return mBools; }
  inline const rstl::key_value_vector< CDataEnumValue, TOption< int > >& GetInts() const { return mInts; }
  inline const rstl::key_value_vector< CDataEnumValue, TOption< CDataEnumValue > >& GetEnums() const { return mEnums; }

private:
  inline uint CalculateBitsAfterSize() const;

  rstl::key_value_vector< CDataEnumValue, TOption< float > > mReals;
  rstl::key_value_vector< CDataEnumValue, TOption< bool > > mBools;
  rstl::key_value_vector< CDataEnumValue, TOption< int > > mInts;
  rstl::key_value_vector< CDataEnumValue, TOption< CDataEnumValue > > mEnums;
  TSignalR< void, const CDataEnumValue&, const float > mRealChanged;
  TSignalR< void, const CDataEnumValue&, const bool > mBoolChanged;
  TSignalR< void, const CDataEnumValue&, const int > mIntChanged;
  TSignalR< void, const CDataEnumValue&, const CDataEnumValue& > mEnumChanged;
};
CHECK_SIZEOF(CGameOptions, 0x140);
