#pragma once

#include "types.h"

// A few pointers for each thread. What they lead to is CThreadLocalStorageValues'.
class CThreadLocalStorage {
public:
  static void AddRef();
  static void DecRef();
  static void SetValue(int slot, void* value);
  static void* GetValue(int slot);

private:
  static void Initialize();
  static void Shutdown();
};
