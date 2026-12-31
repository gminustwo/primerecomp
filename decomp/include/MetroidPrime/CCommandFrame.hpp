#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "rstl/key_value_vector.hpp"
#include "types.h"

class CFinalInput;
class CInputBitStream;
class COutputBitStream;

// The commands (jump, shoot...) made from this frame's input. A command's value is worked out when somebody asks for
// it. Commands can be turned off or pretended for the frame after this. The names of the fields are guesses.
class CCommandFrame {
public:
  inline CCommandFrame()
  : mControlScheme(CDataEnumValue::Invalid()), mControlSchemeChanged(true), mCameraConsumedInput(false), mLive(false) {}

  enum EFilterMode : int {
    kFM_Filtered, // guess: nothing while the command is off or its input was used up
    kFM_Unfiltered,
  };

  int GetVersion();
  void WriteFrameToStream(COutputBitStream& out) const;
  void ReadFrameFromStream(CInputBitStream& in);

  void BeginFrameFromControlMapper(const CFinalInput& input);
  float GetAnalogInput(const CDataEnumValue& command, const CFinalInput& input, EFilterMode mode) const;
  bool GetDigitalPressedInput(const CDataEnumValue& command, const CFinalInput& input, EFilterMode mode) const;
  bool GetDigitalHeldInput(const CDataEnumValue& command, const CFinalInput& input, EFilterMode mode) const;
  bool GetDigitalReleasedInput(const CDataEnumValue& command, const CFinalInput& input, EFilterMode mode) const;
  void DisableCommandStartNextFrame(const CDataEnumValue& command);
  void DisableCommandStopNextFrame(const CDataEnumValue& command);
  void DisableAllCommandsStartNextFrame();
  void DisableAllCommandsStopNextFrame();
  void DisableAllCommandsExcludesCommandStartNextFrame(const CDataEnumValue& command);
  void DisableAllCommandsExcludesCommandStopNextFrame(const CDataEnumValue& command);
  void SpoofDigitalNotHeldOnceNextFrame(const CDataEnumValue& command);
  void SpoofDigitalPressedAndAnalogInputOnceNextFrame(const CDataEnumValue& command, float value);
  void SpoofDigitalHeldAndAnalogInputOnceNextFrame(const CDataEnumValue& command, float value);
  void SpoofDigitalReleasedOnceNextFrame(const CDataEnumValue& command);

private:
  typedef IDynamicControl::EDigitalInput EDigitalInput;

  struct SAnalogCommandInfo {
    inline SAnalogCommandInfo(float value) : mOld(false), mChanged(true), mRead(true), mValue(value), mWritten(value) {}

    bool mOld; // somebody asked for it in an earlier frame
    bool mChanged;
    bool mRead; // in this frame
    float mValue;
    float mWritten; // the last one that was a change
  };
  struct SDigitalCommandInfo {
    inline SDigitalCommandInfo(EDigitalInput value)
    : mOld(false), mChanged(true), mRead(true), mValue(value), mWritten(value) {}

    bool mOld;
    bool mChanged;
    bool mRead;
    EDigitalInput mValue;
    EDigitalInput mWritten;
  };
  struct SSpoofCommandValues {
    inline SSpoofCommandValues(float analog, EDigitalInput digital) : mAnalog(analog), mDigital(digital) {}

    float mAnalog;
    EDigitalInput mDigital;
  };
  typedef rstl::key_value_vector< CDataEnumValue, uint > TCounts;
  typedef rstl::key_value_vector< CDataEnumValue, SSpoofCommandValues > TSpoofs;

  // How many want a command off. All of them can be off but some.
  struct SDisabled {
    inline SDisabled() : mAll(0) {}

    TCounts mCommands;
    TCounts mExcluded;
    uint mAll;
  };

  void UpdateFiltering();
  bool GetCommandDisabled(const CDataEnumValue& command) const;
  EDigitalInput GetDigitalValue(const CDataEnumValue& command, const CFinalInput& input, EFilterMode mode) const;

  mutable rstl::key_value_vector< CDataEnumValue, SAnalogCommandInfo > mAnalog;
  mutable rstl::key_value_vector< CDataEnumValue, SDigitalCommandInfo > mDigital;
  SDisabled mNextDisabled;
  SDisabled mDisabled;
  TSpoofs mNextSpoofs;
  TSpoofs mSpoofs;
  CDataEnumValue mControlScheme;

public:
  bool mControlSchemeChanged;
  bool mCameraConsumedInput; // set when the display manager's camera used it
  bool mLive;                // or else read from a stream
};
CHECK_SIZEOF(CCommandFrame, 0x158);
