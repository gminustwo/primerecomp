#include "MetroidPrime/FSM/CFSMParameterData.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CFSMParameterData::CFSMParameterData(int stateId, const Parms& parms) : mStateId(stateId), mParms(parms) {}

CFSMParameterData::CFSMParameterData(CInputStream& in) : CFSMParameterData() {
  mStateId = in.ReadInt32();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    switch (in.ReadUint32()) {
    case CPASAnimParm::kPT_Int32:
      mParms[i] = CPASAnimParm::FromInt32(in.ReadInt32());
      break;
    case CPASAnimParm::kPT_UInt32:
      mParms[i] = CPASAnimParm::FromUint32(in.ReadUint32());
      break;
    case CPASAnimParm::kPT_Float:
      mParms[i] = CPASAnimParm::FromReal32(in.ReadReal32());
      break;
    case CPASAnimParm::kPT_Bool:
      mParms[i] = CPASAnimParm::FromBool(in.ReadInt32() != 0);
      break;
    case CPASAnimParm::kPT_Hash:
      mParms[i] = CPASAnimParm::FromHash(in.ReadUint32());
      break;
    case CPASAnimParm::kPT_Enum:
    default:
      mParms[i] = CPASAnimParm::FromEnum(in.ReadInt32());
      break;
    }
  }
}

CPASSearchResult CFSMParameterData::GetFirstAnimationId(const CChar& character, float time) const {
  return character.FindFirstPASAnimation(CPASAnimParmData(mStateId, mParms), time);
}

CPASSearchResult CFSMParameterData::GetAnimationId(const CChar& character, CRandom16& random) const {
  return character.FindBestPASAnimation(CPASAnimParmData(mStateId, mParms), random, -1);
}

// The game has it on its own as well.
__attribute__((used, optnone)) static void MakeDefault() { CFSMParameterData(); }
