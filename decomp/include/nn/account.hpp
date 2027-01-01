#pragma once

#include "nn/os.hpp"
#include "types.h"

// The console's users, as far as the engine uses them.
namespace nn {
namespace account {

struct Uid { ulong x0_[2]; };
struct UserHandle { ulong x0_[3]; };

struct UserSelectionSettings {
  char x0_[0xa0]; // all zero here; the length is a guess
};

void Initialize();
Result ShowUserSelector(Uid* user, const UserSelectionSettings& settings);
Result ListAllUsers(int* count, Uid* users, int maxCount);
Result OpenUser(UserHandle* handle, const Uid& user);
bool TryOpenPreselectedUser(UserHandle* handle);
Result GetUserId(Uid* user, const UserHandle& handle);
void CloseUser(const UserHandle& handle);

} // namespace account
} // namespace nn
