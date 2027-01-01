#include "Kyoto/Threads/CMutex.hpp"

CMutex::CMutex(ERecursive recursive) : mMutex() { nn::os::InitializeMutex(&mMutex, recursive == kR_Yes, 0); }

CMutex::~CMutex() { nn::os::FinalizeMutex(&mMutex); }

void CMutex::Lock() { nn::os::LockMutex(&mMutex); }

void CMutex::Unlock() { nn::os::UnlockMutex(&mMutex); }

CLightMutex::CLightMutex(ERecursive recursive) : mMutex() { nn::os::InitializeMutex(&mMutex, recursive == kR_Yes, 0); }

CLightMutex::~CLightMutex() { nn::os::FinalizeMutex(&mMutex); }

void CLightMutex::Lock() { nn::os::LockMutex(&mMutex); }

void CLightMutex::Unlock() { nn::os::UnlockMutex(&mMutex); }

CNonRecursiveMutex::CNonRecursiveMutex() : mMutex() { nn::os::InitializeMutex(&mMutex, false, 0); }

CNonRecursiveMutex::~CNonRecursiveMutex() { nn::os::FinalizeMutex(&mMutex); }

void CNonRecursiveMutex::Lock() { nn::os::LockMutex(&mMutex); }

void CNonRecursiveMutex::Unlock() { nn::os::UnlockMutex(&mMutex); }

CBusyMutex::CBusyMutex() : mMutex() { nn::os::InitializeBusyMutex(&mMutex); }

CBusyMutex::~CBusyMutex() { nn::os::FinalizeBusyMutex(&mMutex); }

void CBusyMutex::Lock() { nn::os::LockBusyMutex(&mMutex); }

void CBusyMutex::Unlock() { nn::os::UnlockBusyMutex(&mMutex); }
