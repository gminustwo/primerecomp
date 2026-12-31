// The console's part of the class: a file of its own, as the order of the game's code shows. The file's name is a guess.
#include "Kyoto/Threads/CThreadLocalStorage.hpp"

#include "nn/os.hpp"

static nn::os::TlsSlot sSlots[3];

void CThreadLocalStorage::Initialize() {
  for (nn::os::TlsSlot& slot : sSlots) {
    nn::os::AllocateTlsSlot(&slot, nullptr);
  }
}

void CThreadLocalStorage::Shutdown() {
  for (const nn::os::TlsSlot& slot : sSlots) {
    nn::os::FreeTlsSlot(slot);
  }
}

void CThreadLocalStorage::SetValue(int slot, void* value) { nn::os::SetTlsValue(sSlots[slot], ulong(value)); }

void* CThreadLocalStorage::GetValue(int slot) { return reinterpret_cast< void* >(nn::os::GetTlsValue(sSlots[slot])); }
