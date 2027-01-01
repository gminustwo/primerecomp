#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/FSM/CFSMOutput.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFiniteStateMachine;
class CInputStream;
class CObjectId;
class CStateManager;

// Reads what the editor attached to a node.
typedef TFunctorR< const CFSMProperties, CInputStream& > TFSMPropertiesReader;

// A node of a state machine. What isn't in the symbols is a guess: the kinds' and the members' names.
class CFSMObject {
public:
  enum EType {
    kT_State = 1,
    kT_Trigger,
    kT_Function,
    kT_SubFlow,
    kT_EnterJunction,
    kT_ExitJunction,
    kT_Event = 8,
  };
  typedef rstl::vector< CFSMOutput > Outputs;

  CFSMObject(EType type, int index);
  virtual ~CFSMObject() {}

  void Internal_FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties);

  inline const rstl::string& GetName() const { return mName; }
  inline const CStringCRC32& GetNameCRC() const { return mNameCRC; }
  inline const CGuid& GetGuid() const { return mGuid; }
  inline EType GetType() const { return mType; }
  inline int GetIndex() const { return mIndex; }
  inline const Outputs& GetOutputs() const { return mOutputs; }
  inline const CFSMProperties& GetProperties() const { return mProperties; }

private:
  rstl::string mName;
  CStringCRC32 mNameCRC;
  CGuid mGuid;
  EType mType;
  int mIndex; // among those of its kind
  Outputs mOutputs;
  CFSMProperties mProperties;

  friend struct SFSMObjectLayout;
};
CHECK_SIZEOF(CFSMObject, 0x58);

struct SFSMObjectLayout {
  CHECK_OFFSETOF(CFSMObject, mName, 0x8);
  CHECK_OFFSETOF(CFSMObject, mNameCRC, 0x20);
  CHECK_OFFSETOF(CFSMObject, mGuid, 0x24);
  CHECK_OFFSETOF(CFSMObject, mType, 0x34);
  CHECK_OFFSETOF(CFSMObject, mIndex, 0x38);
  CHECK_OFFSETOF(CFSMObject, mOutputs, 0x40);
  CHECK_OFFSETOF(CFSMObject, mProperties, 0x50);
};

// The ways out of a node that is active for a while, by what happens to it.
enum EFSMStateOutput {
  kFSO_Exit,
  kFSO_Enter,
  kFSO_PreUpdate,
  kFSO_PostUpdate,
};

class CFSMStateObject : public CFSMObject {
public:
  explicit CFSMStateObject(int index);
  void FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties);

  inline const Outputs& GetStateOutputs(EFSMStateOutput which) const { return mStateOutputs[which]; }

private:
  rstl::vector< Outputs > mStateOutputs; // by EFSMStateOutput
};
CHECK_SIZEOF(CFSMStateObject, 0x68);

class CFSMTriggerObject : public CFSMObject {
public:
  explicit CFSMTriggerObject(int index);
  void FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties);

  inline bool IsInverted() const { return mInverted; }
  inline const Outputs& GetFalseOutputs() const { return mFalseOutputs; }

private:
  bool mInverted : 1;
  Outputs mFalseOutputs; // the base's are for true
};
CHECK_SIZEOF(CFSMTriggerObject, 0x70);

class CFSMFunctionObject : public CFSMObject {
public:
  explicit CFSMFunctionObject(int index);
  void FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties);
};
CHECK_SIZEOF(CFSMFunctionObject, 0x58);

class CFSMEnterJunctionObject : public CFSMObject {
public:
  explicit CFSMEnterJunctionObject(int index);
  void FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties);
};
CHECK_SIZEOF(CFSMEnterJunctionObject, 0x58);

class CFSMExitJunctionObject : public CFSMObject {
public:
  explicit CFSMExitJunctionObject(int index);
  void FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties);
};
CHECK_SIZEOF(CFSMExitJunctionObject, 0x58);

class CFSMEventObject : public CFSMObject {
public:
  explicit CFSMEventObject(int index);
  void FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties);
};
CHECK_SIZEOF(CFSMEventObject, 0x58);

// A state machine inside another one.
class CFSMSubFlowObject : public CFSMObject {
public:
  explicit CFSMSubFlowObject(int index);
  void FromStream(CInputStream& in, const CObjectId& requester, const TFSMPropertiesReader& readProperties);

  const CFiniteStateMachine* GetSubFlow() const;

  inline const Outputs& GetStateOutputs(EFSMStateOutput which) const { return mStateOutputs[which]; }

private:
  rstl::optional_object< TToken< CFiniteStateMachine > > mSubFlow;
  rstl::vector< Outputs > mStateOutputs; // by EFSMStateOutput
};
CHECK_SIZEOF(CFSMSubFlowObject, 0x80);

// A number the machine keeps.
class CFSMFloatVariable {
public:
  CFSMFloatVariable(const CStringCRC32& name, bool x4, float value);

  inline const CStringCRC32& GetName() const { return mName; }
  inline bool Get_x4() const { return x4_; }
  inline float GetValue() const { return mValue; }

private:
  CStringCRC32 mName;
  bool x4_;
  float mValue; // when the machine starts
};
CHECK_SIZEOF(CFSMFloatVariable, 0xc);

// A question somebody else has the answer to.
class CFSMBoolTrigger {
public:
  CFSMBoolTrigger();
  bool Trigger(CStateManager& mgr, const CFSMProperties& properties) const;

private:
  bool mValue;
};
