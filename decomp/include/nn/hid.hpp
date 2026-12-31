#pragma once

#include "nn/os.hpp"
#include "types.h"

// The console's gamepads, motion sensors, motors and touch screen. The fields that were not known are numbered.
namespace nn {

namespace util {

template < int N, typename Tag >
struct BitFlagSet {
  typedef uint Storage;
  enum { kBitsPerStorage = 32 };
  Storage mStorages[(N + kBitsPerStorage - 1) / kBitsPerStorage];

  inline bool Test(int index) const {
    return (mStorages[index / kBitsPerStorage] & 1u << (index % kBitsPerStorage)) != 0;
  }
  inline bool IsAnyOn() const {
    for (const Storage& storage : mStorages) {
      if (storage != 0) {
        return true;
      }
    }
    return false;
  }
  inline bool operator==(const BitFlagSet& other) const { return mStorages[0] == other.mStorages[0]; }
  inline bool operator!=(const BitFlagSet& other) const { return !(*this == other); }
};

// The sets of 64 are kept in one piece.
template < typename Tag >
struct BitFlagSet< 64, Tag > {
  typedef ulong Storage;
  enum { kBitsPerStorage = 64 };
  Storage mStorages[1];

  inline bool Test(int index) const {
    return (mStorages[index / kBitsPerStorage] & 1ul << (index % kBitsPerStorage)) != 0;
  }
  inline bool IsAnyOn() const { return mStorages[0] != 0; }
};

} // namespace util

namespace hid {

typedef uint NpadIdType;

struct NpadStyleTag;
struct NpadButtonTag;
struct NpadAttributeTag;
struct SixAxisSensorAttributeTag;
typedef util::BitFlagSet< 32, NpadStyleTag > NpadStyleSet;
typedef util::BitFlagSet< 64, NpadButtonTag > NpadButtonSet;
typedef util::BitFlagSet< 32, NpadAttributeTag > NpadAttributesSet;
typedef util::BitFlagSet< 32, SixAxisSensorAttributeTag > SixAxisSensorAttributeSet;

enum NpadStyleBit { NpadStyleBit_FullKey, NpadStyleBit_Handheld, NpadStyleBit_JoyDual };
enum NpadAttributeBit { NpadAttributeBit_IsLeftConnected = 2, NpadAttributeBit_IsRightConnected = 4 };
enum NpadJoyHoldType { NpadJoyHoldType_Vertical, NpadJoyHoldType_Horizontal };

struct AnalogStickState {
  int x;
  int y;
};

struct NpadFullKeyState {
  long samplingNumber;
  NpadButtonSet buttons;
  AnalogStickState analogStickL;
  AnalogStickState analogStickR;
  NpadAttributesSet attributes;
};
struct NpadHandheldState {
  long samplingNumber;
  NpadButtonSet buttons;
  AnalogStickState analogStickL;
  AnalogStickState analogStickR;
  NpadAttributesSet attributes;
};
struct NpadJoyDualState {
  long samplingNumber;
  NpadButtonSet buttons;
  AnalogStickState analogStickL;
  AnalogStickState analogStickR;
  NpadAttributesSet attributes;
};
CHECK_SIZEOF(NpadJoyDualState, 0x28);

void InitializeNpad();
void SetNpadJoyHoldType(NpadJoyHoldType type);
void SetSupportedNpadIdType(const NpadIdType* ids, size_t count);
void SetSupportedNpadStyleSet(NpadStyleSet styles);
NpadStyleSet GetNpadStyleSet(const NpadIdType& id);
void GetNpadState(NpadFullKeyState* state, const NpadIdType& id);
void GetNpadState(NpadHandheldState* state, const NpadIdType& id);
void GetNpadState(NpadJoyDualState* state, const NpadIdType& id);

struct SixAxisSensorHandle {
  uint x0_;
};

struct Vector3 {
  float x;
  float y;
  float z;
};
struct Direction {
  Vector3 x;
  Vector3 y;
  Vector3 z;
};
struct SixAxisSensorState {
  long deltaTime;
  long samplingNumber;
  Vector3 acceleration;
  Vector3 angularVelocity;
  Vector3 angle;
  Direction direction;
  SixAxisSensorAttributeSet attributes;
  uint x5c_;
};
CHECK_SIZEOF(SixAxisSensorState, 0x60);

enum SixAxisSensorAttributeBit { SixAxisSensorAttributeBit_IsConnected, SixAxisSensorAttributeBit_IsInterpolated };
enum GyroscopeZeroDriftMode {
  GyroscopeZeroDriftMode_Loose,
  GyroscopeZeroDriftMode_Standard,
  GyroscopeZeroDriftMode_Tight
};

int GetSixAxisSensorHandles(SixAxisSensorHandle* handles, int count, const NpadIdType& id, NpadStyleSet style);
void StartSixAxisSensor(const SixAxisSensorHandle& handle);
void SetGyroscopeZeroDriftMode(const SixAxisSensorHandle& handle, const GyroscopeZeroDriftMode& mode);
void GetSixAxisSensorState(SixAxisSensorState* state, const SixAxisSensorHandle& handle);
bool IsSixAxisSensorAtRest(const SixAxisSensorHandle& handle);

struct VibrationDeviceHandle {
  uint x0_;
};

struct VibrationValue {
  float amplitudeLow;
  float frequencyLow;
  float amplitudeHigh;
  float frequencyHigh;

  static inline VibrationValue Make() {
    const VibrationValue value = {0.f, 160.f, 0.f, 320.f};
    return value;
  }
};

int GetVibrationDeviceHandles(VibrationDeviceHandle* handles, int count, const NpadIdType& id, NpadStyleSet style);
void InitializeVibrationDevice(const VibrationDeviceHandle& handle);
void SendVibrationValue(const VibrationDeviceHandle& handle, const VibrationValue& value);

// Of each class only the size and what the engine reads is known.
class VibrationNode {
public:
  static const TimeSpan DefaultVibrationSampleInterval;

  VibrationNode();
  virtual ~VibrationNode();
  static void Update();

private:
  uchar x8_[0x30];
};
CHECK_SIZEOF(VibrationNode, 0x38);

// What a connection does to the vibration that goes through it. The names of the fields are guesses.
struct VibrationModulation {
  float gainLow;
  float pitchLow;
  float gainHigh;
  float pitchHigh;
};

class VibrationNodeConnection {
public:
  VibrationNodeConnection();
  ~VibrationNodeConnection();
  bool Connect(VibrationNode* from, VibrationNode* to);
  void Disconnect();
  bool IsConnected() const;
  void SetModulation(const VibrationModulation& modulation);

private:
  ulong x0_[7];
};
CHECK_SIZEOF(VibrationNodeConnection, 0x38);

struct VibrationFileInfo {
  uint x0_;
  ushort x4_;
  ushort samplingRate;
  uint x8_;
  int sampleLength;
  uint x10_[4];
};
CHECK_SIZEOF(VibrationFileInfo, 0x20);

// Plays a vibration file.
class VibrationPlayer : public VibrationNode {
public:
  VibrationPlayer();
  ~VibrationPlayer() override;
  Result Load(const void* data, size_t size);
  void Unload();
  void Play();
  void Stop();
  bool IsPlaying() const;
  void SetLoop(bool loop);
  int GetCurrentPosition() const;
  VibrationFileInfo GetFileInfo() const;

private:
  uchar x38_[0x98];
};
CHECK_SIZEOF(VibrationPlayer, 0xd0);

class VibrationTarget : public VibrationNode {
public:
  VibrationTarget();
  ~VibrationTarget() override;
  void SetVibrationDeviceHandle(const VibrationDeviceHandle& handle);

private:
  uchar x38_[0x18];
};
CHECK_SIZEOF(VibrationTarget, 0x50);

class VibrationWriter : public VibrationNode {
public:
  VibrationWriter();
  ~VibrationWriter() override;
  void Write(const VibrationValue& value);

private:
  uchar x38_[0x8];
};
CHECK_SIZEOF(VibrationWriter, 0x40);

// How a motor's several vibrations become one. The names of the values are guesses.
enum VibrationMixMode : int {
  VibrationMixMode_Last,
  VibrationMixMode_Strongest,
  VibrationMixMode_StrongestPerBand,
  VibrationMixMode_Sum
};

class VibrationMixer : public VibrationNode {
public:
  VibrationMixer();
  ~VibrationMixer() override;
  void SetMixMode(const VibrationMixMode& mode);
  inline VibrationMixMode GetMixMode() const { return mMixMode; }

private:
  uchar x38_[4];
  VibrationMixMode mMixMode;
  uchar x40_[8];
};
CHECK_SIZEOF(VibrationMixer, 0x48);

struct TouchState {
  long deltaTime;
  uint attributes;
  int fingerId;
  int x;
  int y;
  int diameterX;
  int diameterY;
  int rotationAngle;
  int x24_;
};
CHECK_SIZEOF(TouchState, 0x28);
template < size_t N >
struct TouchScreenState {
  long samplingNumber;
  int count;
  int xc_;
  TouchState touches[N];
};

void InitializeTouchScreen();
template < size_t N >
int GetTouchScreenStates(TouchScreenState< N >* states, int count);

struct ColorU8 {
  uchar r;
  uchar g;
  uchar b;
  uchar a;
};
// What the console's screen for choosing controllers is to offer.
struct ControllerSupportArg {
  signed char playerCountMin;
  signed char playerCountMax;
  bool enableTakeOverConnection;
  bool enableLeftJustify;
  bool enablePermitJoyDual;
  bool enableSingleMode;
  bool enableIdentificationColor;
  ColorU8 identificationColor[8];
  bool enableExplainText;
  char explainText[8][0x81];
};
CHECK_SIZEOF(ControllerSupportArg, 0x430);
struct ControllerSupportResultInfo {
  signed char playerCount;
  NpadIdType selectedId;
};
Result ShowControllerSupport(ControllerSupportResultInfo* info, const ControllerSupportArg& arg);

} // namespace hid
} // namespace nn
