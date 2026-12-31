#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "MetroidPrime/Player/CGameState.hpp"

CSystemState::CSystemState() : mCurrentSaveGameSlot(0) {}

CSystemState::CSystemState(CInputBitStream& in, uint) : mCurrentSaveGameSlot(0) {
  in.ReadBits(32); // 'SYST'
  mCurrentSaveGameSlot = in.ReadBits(2);
  in.ReadBits(32); // 'SYND'
}

void CSystemState::PutTo(COutputBitStream& out) const {
  out.WriteBits('SYST', 32);
  out.WriteBits(mCurrentSaveGameSlot, 2);
  out.WriteBits('SYND', 32);
}

int CSystemState::GetCurrentSaveGameSlot() const { return mCurrentSaveGameSlot; }

void CSystemState::SetCurrentSaveGameSlot(int slot) { mCurrentSaveGameSlot = slot; }
