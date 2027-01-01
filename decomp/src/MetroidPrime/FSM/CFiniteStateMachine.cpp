#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAssignEvent.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAssignLink.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAutoVarFunction.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAutoVarRandomRange.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorComment.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorCycle.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDebugMessage.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDebugMessageVar1.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDebugMessageVar2.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDebugMessageVar3.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDirectUpdateGridXY.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDistBetween.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDistFromPlayer.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorExportValue_Cooked.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFloatDataEnumOperation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFloatValueOperation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFloatVarOperation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionForLinkedObject.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionInt1Variable1.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionInt1Variable1Variable2.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerPairData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerTripleData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASAnimation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithSlavePASAnimation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithSlavePASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorGetAnimationDuration.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorGetDebugMenuValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorHalfCycleLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorHasPASAnimation.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorImportValue_Cooked.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorIsAnimActive.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorLogicFlow.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorLooping.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveCycle.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveHalfCycleLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveLooping.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveOneShot.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMusicState.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorOneShot.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASCycle.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASHalfCycleLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASLooping.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveCycle.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveLooping.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveOneShot.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASOneShot.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASParkourJump.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPlayAnim.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPlayDirectAnim.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorRandomRangeVar.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorResetEventToDefault.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorResetLinkToDefault.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorResetValueToDefault.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorStateDelay.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorStateDelayVar.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorStopAnim.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorStopDirectAnim.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorSubFlow.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerForLinkedObject.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithDataEnumValueReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerPairData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerTripleData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithVar.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorUpdateGridXY.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorVarOperatorVar_Float.hpp"
#include "rstl/algorithm.hpp"

namespace {

// How to read what the editor attached, and how much memory it takes. In the order of the types.
struct SPropertyLoader {
  typedef SLdrFSMEditorData* (*FLoad)(CInputStream&, SLdrAllocator&);

  uint mType;
  rstl::memory_description mMemory;
  FLoad mLoad;
};
CHECK_SIZEOF(SPropertyLoader, 0x20);

struct SPropertyLoaderLess {
  inline bool operator()(const SPropertyLoader& a, uint b) const { return a.mType < b; }
  inline bool operator()(uint a, const SPropertyLoader& b) const { return a < b.mType; }
};

#define LOADER(type, name)                                                                                             \
  { type, rstl::memory_description::of< SLdr##name >(), reinterpret_cast< SPropertyLoader::FLoad >(&Load##name) }

const SPropertyLoader sPropertyLoaders[] = {
    LOADER(0x053fd8a8, FSMEditorFloatDataEnumOperation),
    LOADER(0x06754815, FSMEditorTriggerWithIntegerData),
    LOADER(0x071a6cb3, FSMEditorAutoVarRandomRange),
    LOADER(0x0769807e, FSMEditorLooping),
    LOADER(0x085d39d3, FSMEditorStateDelayVar),
    LOADER(0x0a3faa6d, FSMEditorStateDelay),
    LOADER(0x0eee6783, FSMEditorGetAnimationDuration),
    LOADER(0x10f8de4e, FSMEditorPASCycle),
    LOADER(0x12e08029, FSMEditorRandomRangeVar),
    LOADER(0x1b05cda6, FSMEditorSubFlow),
    LOADER(0x1cfb845f, FSMEditorAssignLink),
    LOADER(0x2494e519, FSMEditorPASMasterSlaveForwardLocomotion),
    LOADER(0x33ea5cb6, FSMEditorAutoVarFunction),
    LOADER(0x34ae4f34, FSMEditorTriggerWithIntegerReal32Data),
    LOADER(0x3614739c, FSMEditorPASForwardLocomotion),
    LOADER(0x36a3fdaf, FSMEditorTriggerWithDataEnumValueReal32Data),
    LOADER(0x427b1f08, FSMEditorMasterSlaveOneShot),
    LOADER(0x443ae7b8, FSMEditorUpdateGridXY),
    LOADER(0x4449046f, FSMEditorFloatValueOperation),
    LOADER(0x44552e63, FSMEditorLogicFlow),
    LOADER(0x4c3f99be, FSMEditorPASOneShot),
    LOADER(0x4db56c3d, FSMEditorDebugMessageVar1),
    LOADER(0x4ef5714c, FSMEditorFunctionInt1Variable1),
    LOADER(0x525abff9, FSMEditorPlayAnim),
    LOADER(0x54a5eddc, FSMEditorFunctionWithSlavePASEnum),
    LOADER(0x580c4bdd, FSMEditorDirectUpdateGridXY),
    LOADER(0x5aa162c2, FSMEditorFunctionWithIntegerData),
    LOADER(0x5c709be0, FSMEditorTriggerWithVar),
    LOADER(0x5d5b466d, FSMEditorMasterSlaveForwardLocomotion),
    LOADER(0x61c42463, FSMEditorFunctionWithDataEnumValue),
    LOADER(0x62348167, FSMEditorDistFromPlayer),
    LOADER(0x65f276dd, FSMEditorExportValue_Cooked),
    LOADER(0x734c7889, FSMEditorIsAnimActive),
    LOADER(0x7406e2b9, FSMEditorTriggerWithDataEnumValue),
    LOADER(0x76e28008, FSMEditorPASMasterSlaveOneShot),
    LOADER(0x792e58ee, FSMEditorFunctionWithPASEnum),
    LOADER(0x7dce9acb, FSMEditorTriggerWithPASEnum),
    LOADER(0x7e12966e, FSMEditorMasterSlaveTimeScaledForwardLocomotion),
    LOADER(0x7f2695fd, FSMEditorVarOperatorVar_Float),
    LOADER(0x8533479c, FSMEditorPASMasterSlaveCycle),
    LOADER(0x86efcdc6, FSMEditorPASMasterSlaveTimeScaledForwardLocomotion),
    LOADER(0x8eb80168, FSMEditorCycle),
    LOADER(0x8f2dec03, FSMEditorTimeScaledForwardLocomotion),
    LOADER(0x93a7ecc9, FSMEditorTriggerWithReal32Data),
    LOADER(0x959cc1ca, FSMEditorTriggerForLinkedObject),
    LOADER(0x95b5b7a1, FSMEditorPASFlyerForwardLocomotion),
    LOADER(0x998d4b9f, FSMEditorOneShot),
    LOADER(0x9a369b43, FSMEditorGetDebugMenuValue),
    LOADER(0x9af47a26, FSMEditorImportValue_Cooked),
    LOADER(0x9c363c0a, FSMEditorPASTimeScaledForwardLocomotion),
    LOADER(0x9f0295ee, FSMEditorStopDirectAnim),
    LOADER(0x9f1b2819, FSMEditorPlayDirectAnim),
    LOADER(0xa1987308, FSMEditorMasterSlaveCycle),
    LOADER(0xa3bb0d11, FSMEditorDebugMessageVar3),
    LOADER(0xa436940f, FSMEditorComment),
    LOADER(0xa54da096, FSMEditorHalfCycleLocomotion),
    LOADER(0xa5793909, FSMEditorPASHalfCycleLocomotion),
    LOADER(0xa8e78318, FSMEditorPASMasterSlaveJump),
    LOADER(0xab86864e, FSMEditorHasPASAnimation),
    LOADER(0xae6c9fcc, FSMEditorFlyerTimeScaledForwardLocomotion),
    LOADER(0xb3a4955b, FSMEditorDistBetween),
    LOADER(0xb4380d46, FSMEditorPASParkourJump),
    LOADER(0xb6a08565, FSMEditorFunctionInt1Variable1Variable2),
    LOADER(0xb770b1eb, FSMEditorMasterSlaveJump),
    LOADER(0xbdbbb615, FSMEditorFunctionWithIntegerTripleData),
    LOADER(0xbffe69b2, FSMEditorStopAnim),
    LOADER(0xc1528ff5, FSMEditorForwardLocomotion),
    LOADER(0xc7a8a28d, FSMEditorDebugMessage),
    LOADER(0xc948eb1d, FSMEditorFunctionForLinkedObject),
    LOADER(0xd2db525f, FSMEditorPASLooping),
    LOADER(0xd4127436, FSMEditorResetLinkToDefault),
    LOADER(0xd4bc3d87, FSMEditorDebugMessageVar2),
    LOADER(0xd4fec95b, FSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion),
    LOADER(0xd8e83cd8, FSMEditorAssignEvent),
    LOADER(0xdadbbe4e, FSMEditorMasterSlaveFlyerForwardLocomotion),
    LOADER(0xdb80097e, FSMEditorFunctionWithSlavePASAnimation),
    LOADER(0xdbe47550, FSMEditorMusicState),
    LOADER(0xdc34d3d0, FSMEditorPASJump),
    LOADER(0xdc91b3f7, FSMEditorPASMasterSlaveLoopingWithPASEnum),
    LOADER(0xdc9fd4e9, FSMEditorMasterSlaveLooping),
    LOADER(0xe2cd8d8a, FSMEditorFlyerForwardLocomotion),
    LOADER(0xe2f1af13, FSMEditorFloatVarOperation),
    LOADER(0xe787f2be, FSMEditorFunctionWithPASAnimation),
    LOADER(0xe7a54ce2, FSMEditorPASMasterSlaveOneShotWithPASEnum),
    LOADER(0xe7c94c06, FSMEditorFunctionWithIntegerPairData),
    LOADER(0xe8064be9, FSMEditorPASMasterSlaveLooping),
    LOADER(0xe9dc1e99, FSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion),
    LOADER(0xed595d68, FSMEditorPASMasterSlaveFlyerForwardLocomotion),
    LOADER(0xee1913d4, FSMEditorTriggerWithIntegerPairData),
    LOADER(0xf12ec90c, FSMEditorResetEventToDefault),
    LOADER(0xf4b44927, FSMEditorPASFlyerTimeScaledForwardLocomotion),
    LOADER(0xf4e73f72, FSMEditorFunctionWithReal32Data),
    LOADER(0xf561543d, FSMEditorTriggerWithIntegerTripleData),
    LOADER(0xf87e56d7, FSMEditorJump),
    LOADER(0xfa9be3f1, FSMEditorResetValueToDefault),
    LOADER(0xfae171f6, FSMEditorPASMasterSlaveHalfCycleLocomotion),
    LOADER(0xfe6d4699, FSMEditorMasterSlaveHalfCycleLocomotion),
};

inline const SPropertyLoader* FindPropertyLoader(uint type) {
  const SPropertyLoader* const last = sPropertyLoaders + sizeof(sPropertyLoaders) / sizeof(sPropertyLoaders[0]);
  const SPropertyLoader* const it = rstl::binary_find(&sPropertyLoaders[0], last, type, SPropertyLoaderLess());
  return it != last ? it : nullptr;
}

} // namespace

const CFiniteStateMachine* CFSMSubFlowObject::GetSubFlow() const {
  return TToken< CFiniteStateMachine >(*mSubFlow).GetT();
}

CFiniteStateMachine::CFiniteStateMachine(CInputStream& in, const CObjectId& requester) {
  typedef rstl::memory_description memory;

  const int states = in.ReadInt32();
  const int triggers = in.ReadInt32();
  const int functions = in.ReadInt32();
  const int subFlows = in.ReadInt32();
  const int enterJunctions = in.ReadInt32();
  const int exitJunctions = in.ReadInt32();
  const int events = in.ReadInt32();
  const int variables = in.ReadInt32();
  memory needed = rstl::calc_memory_size({
      memory::of< CFSMStateObject >(states),
      memory::of< CFSMTriggerObject >(triggers),
      memory::of< CFSMFunctionObject >(functions),
      memory::of< CFSMSubFlowObject >(subFlows),
      memory::of< CFSMEnterJunctionObject >(enterJunctions),
      memory::of< CFSMExitJunctionObject >(exitJunctions),
      memory::of< CFSMEventObject >(events),
      memory::of< CFSMFloatVariable >(variables),
  });

  int properties = 0;
  const int types = in.ReadInt32();
  for (int i = 0; i < types; ++i) {
    const uint type = in.ReadUint32();
    const int count = in.ReadInt32();
    const SPropertyLoader* const loader = FindPropertyLoader(type);
    if (loader != nullptr && count > 0) {
      for (int j = 0; j < count; ++j) {
        needed += loader->mMemory;
      }
      properties += count;
    }
  }
  if (properties != 0) {
    needed += memory::of< TSharedPtr >(properties);
  }

  mMemory = rstl::owned_memory_arena_allocator(needed);
  const SLdrAllocator allocator(&mMemory);
  mStates = Nodes< CFSMStateObject >(allocator);
  mStates.reserve(states);
  mTriggers = Nodes< CFSMTriggerObject >(allocator);
  mTriggers.reserve(triggers);
  mFunctions = Nodes< CFSMFunctionObject >(allocator);
  mFunctions.reserve(functions);
  mSubFlows = Nodes< CFSMSubFlowObject >(allocator);
  mSubFlows.reserve(subFlows);
  mEnterJunctions = Nodes< CFSMEnterJunctionObject >(allocator);
  mEnterJunctions.reserve(enterJunctions);
  mExitJunctions = Nodes< CFSMExitJunctionObject >(allocator);
  mExitJunctions.reserve(exitJunctions);
  mEvents = Nodes< CFSMEventObject >(allocator);
  mEvents.reserve(events);
  mVariables = Nodes< CFSMFloatVariable >(allocator);
  mVariables.reserve(variables);
  mProperties = Nodes< TSharedPtr >(allocator);
  mProperties.reserve(properties);

  ReadStates(in);
  ReadTriggers(in);
  ReadFunctions(in);
  ReadSubFlows(in, requester);
  ReadEnterJunctions(in);
  ReadExitJunctions(in);
  ReadEvents(in);
  ReadVariables(in);
}

void CFiniteStateMachine::ReadStates(CInputStream& in) {
  for (int i = 0; i < mStates.capacity(); ++i) {
    mStates.emplace_back(i);
    mStates.back().FromStream(in, TFSMPropertiesReader(this, &CFiniteStateMachine::AllocateAndReadProperties));
  }
}

void CFiniteStateMachine::ReadTriggers(CInputStream& in) {
  for (int i = 0; i < mTriggers.capacity(); ++i) {
    mTriggers.emplace_back(i);
    mTriggers.back().FromStream(in, TFSMPropertiesReader(this, &CFiniteStateMachine::AllocateAndReadProperties));
  }
}

void CFiniteStateMachine::ReadFunctions(CInputStream& in) {
  for (int i = 0; i < mFunctions.capacity(); ++i) {
    mFunctions.emplace_back(i);
    mFunctions.back().FromStream(in, TFSMPropertiesReader(this, &CFiniteStateMachine::AllocateAndReadProperties));
  }
}

void CFiniteStateMachine::ReadSubFlows(CInputStream& in, const CObjectId& requester) {
  for (int i = 0; i < mSubFlows.capacity(); ++i) {
    mSubFlows.emplace_back(i);
    mSubFlows.back().FromStream(in, requester,
                                TFSMPropertiesReader(this, &CFiniteStateMachine::AllocateAndReadProperties));
  }
}

void CFiniteStateMachine::ReadEnterJunctions(CInputStream& in) {
  for (int i = 0; i < mEnterJunctions.capacity(); ++i) {
    mEnterJunctions.emplace_back(i);
    mEnterJunctions.back().FromStream(in, TFSMPropertiesReader(this, &CFiniteStateMachine::AllocateAndReadProperties));
  }
}

void CFiniteStateMachine::ReadExitJunctions(CInputStream& in) {
  for (int i = 0; i < mExitJunctions.capacity(); ++i) {
    mExitJunctions.emplace_back(i);
    mExitJunctions.back().FromStream(in, TFSMPropertiesReader(this, &CFiniteStateMachine::AllocateAndReadProperties));
  }
}

void CFiniteStateMachine::ReadEvents(CInputStream& in) {
  for (int i = 0; i < mEvents.capacity(); ++i) {
    mEvents.emplace_back(i);
    mEvents.back().FromStream(in, TFSMPropertiesReader(this, &CFiniteStateMachine::AllocateAndReadProperties));
  }
}

void CFiniteStateMachine::ReadVariables(CInputStream& in) {
  for (int i = 0; i < mVariables.capacity(); ++i) {
    in.ReadInt32(); // not used
    const CStringCRC32 name(in);
    const bool x4 = in.ReadBool();
    const float value = in.ReadReal32();
    mVariables.push_back(CFSMFloatVariable(name, x4, value));
  }
}

CFiniteStateMachine::~CFiniteStateMachine() {}

uint CFiniteStateMachine::ResType() { return 'FSMC'; }

const CFSMProperties CFiniteStateMachine::AllocateAndReadProperties(CInputStream& in) {
  const SPropertyLoader* const loader = FindPropertyLoader(in.ReadUint32());
  if (loader == nullptr) {
    for (int left = in.ReadUint16(); left != 0; --left) {
      in.ReadUint32();
      in.ReadBytes(nullptr, in.ReadUint16());
    }
    return CFSMProperties(nullptr);
  }
  SLdrAllocator allocator(&mMemory);
  SLdrFSMEditorData* const data = loader->mLoad(in, allocator);
  mProperties.emplace_back(rstl::move(allocator), data);
  return CFSMProperties(data);
}

const CFSMObject* CFiniteStateMachine::GetNodeForIndex(int index) const {
  const uint which = index & 0xffffff;
  switch (uint(index) >> 24) {
  case CFSMObject::kT_State:
    return &mStates[which];
  case CFSMObject::kT_Trigger:
    return &mTriggers[which];
  case CFSMObject::kT_Function:
    return &mFunctions[which];
  case CFSMObject::kT_SubFlow:
    return &mSubFlows[which];
  case CFSMObject::kT_EnterJunction:
    return &mEnterJunctions[which];
  case CFSMObject::kT_ExitJunction:
    return &mExitJunctions[which];
  case CFSMObject::kT_Event:
    return &mEvents[which];
  default:
    return nullptr;
  }
}

const CFactoryFnReturn FFiniteStateMachineFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                    IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CFiniteStateMachine* const object = NEW CFiniteStateMachine(in, tag.GetRequester());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CFiniteStateMachine >(object));
}

extern const SFactoryDefinition FFiniteStateMachineFactoryDef;
const SFactoryDefinition FFiniteStateMachineFactoryDef = {&FFiniteStateMachineFactory, 0, 'FSMC'};
