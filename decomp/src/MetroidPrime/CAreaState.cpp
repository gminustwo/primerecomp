#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/CUniverseStateManager.hpp"

CAreaState::CAreaState(const CGuid& id) : mId(id), x10_(-1) {}

CAreaState::CAreaState(const CAreaInfo& info) : mId(info.GetId()), x10_(info.GetX28()) {}

CAreaState::CAreaState(CInputBitStream& in, uint version) : mId(in.Stream()), x10_(in.Stream().ReadInt32()) {
  ReadEnvironmentVars(in.Stream());
  if (version < 25) {
    in.Stream().ReadUint32();
  }
}

void CAreaState::ReadEnvironmentVars(CInputStream& in) {
  const ushort count = in.ReadUint16();
  rstl::vector< CEnvironmentVariableManager::SEnvironmentVar > vars;
  vars.resize(count, CEnvironmentVariableManager::SEnvironmentVar());
  for (CEnvironmentVariableManager::SEnvironmentVar& var : vars) {
    var.mId = CGuid(in);
    var.mValue = in.ReadInt32();
  }
  mEnvironmentVars.SetVariables(vars);
}

CAreaState::~CAreaState() {}

void CAreaState::PutTo(COutputBitStream& out) const {
  mId.PutTo(out.Stream());
  out.Stream().WriteInt32(x10_);
  WriteEnvironmentVars(out.Stream());
}

void CAreaState::WriteEnvironmentVars(COutputStream& out) const {
  const rstl::vector< CEnvironmentVariableManager::SEnvironmentVar >& vars = mEnvironmentVars.GetVariables();
  out.WriteUint16(vars.size());
  for (int i = 0; i < vars.size(); ++i) {
    vars[i].mId.PutTo(out);
    out.WriteInt32(vars[i].mValue);
  }
}
