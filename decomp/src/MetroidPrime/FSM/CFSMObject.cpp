#include "MetroidPrime/FSM/CFSMObject.hpp"

#include "Kyoto/CCRC32.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"

CFSMOutput::CFSMOutput(CInputStream& in) : mEnterJunction(in), mExitJunction(in), mNode(in.ReadInt32()) {}

CFSMObject::CFSMObject(EType type, int index)
: mNameCRC(0), mGuid(CGuid::skInvalidGuidBase), mType(type), mIndex(index), mProperties(nullptr) {}

void CFSMObject::Internal_FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties) {
  mName = rstl::string(in);
  mNameCRC = CStringCRC32(CCRC32::CalculateOnString(mName.c_str(), 0xffffffff), mName.c_str());
  mGuid = CGuid(in);
  mOutputs = Outputs(in);
  mProperties = readProperties(in);
}

CFSMTriggerObject::CFSMTriggerObject(int index) : CFSMObject(kT_Trigger, index), mInverted(false) {}

void CFSMTriggerObject::FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties) {
  Internal_FromStream(in, readProperties);
  mInverted = in.ReadBool();
  mFalseOutputs = Outputs(in);
}

CFSMStateObject::CFSMStateObject(int index) : CFSMObject(kT_State, index) {}

void CFSMStateObject::FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties) {
  Internal_FromStream(in, readProperties);
  mStateOutputs = rstl::vector< Outputs >(in);
}

CFSMFunctionObject::CFSMFunctionObject(int index) : CFSMObject(kT_Function, index) {}

void CFSMFunctionObject::FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties) {
  Internal_FromStream(in, readProperties);
}

CFSMEnterJunctionObject::CFSMEnterJunctionObject(int index) : CFSMObject(kT_EnterJunction, index) {}

void CFSMEnterJunctionObject::FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties) {
  Internal_FromStream(in, readProperties);
}

CFSMExitJunctionObject::CFSMExitJunctionObject(int index) : CFSMObject(kT_ExitJunction, index) {}

void CFSMExitJunctionObject::FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties) {
  Internal_FromStream(in, readProperties);
}

CFSMEventObject::CFSMEventObject(int index) : CFSMObject(kT_Event, index) {}

void CFSMEventObject::FromStream(CInputStream& in, const TFSMPropertiesReader& readProperties) {
  Internal_FromStream(in, readProperties);
}

CFSMSubFlowObject::CFSMSubFlowObject(int index) : CFSMObject(kT_SubFlow, index) {}

void CFSMSubFlowObject::FromStream(CInputStream& in, const CObjectId& requester,
                                   const TFSMPropertiesReader& readProperties) {
  Internal_FromStream(in, readProperties);
  const CObjectId id(in);
  {
    const rstl::optional_object< TToken< CFiniteStateMachine > > subFlow =
        id == gkInvalidAssetId ? rstl::optional_object< TToken< CFiniteStateMachine > >()
                               : rstl::optional_object< TToken< CFiniteStateMachine > >(gpResourceStore->GetObj(
                                     CObjectTag(CFiniteStateMachine::ResType(), id, requester, nullptr)));
    mSubFlow = subFlow;
  }
  mSubFlow->Lock();
  mStateOutputs = rstl::vector< Outputs >(in);
}

CFSMFloatVariable::CFSMFloatVariable(const CStringCRC32& name, bool x4, float value)
: mName(name), x4_(x4), mValue(value) {}

CFSMBoolTrigger::CFSMBoolTrigger() : mValue(false) {}

bool CFSMBoolTrigger::Trigger(CStateManager&, const CFSMProperties&) const { return mValue; }
