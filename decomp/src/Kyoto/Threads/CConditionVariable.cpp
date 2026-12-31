#include "Kyoto/Threads/CConditionVariable.hpp"

#include "Kyoto/Threads/CMutex.hpp"

CConditionVariable::CConditionVariable() : mVariable() {
  nn::os::InitializeConditionVariable(&mVariable);
}

CConditionVariable::~CConditionVariable() { nn::os::FinalizeConditionVariable(&mVariable); }

void CConditionVariable::Wait(CMutex& mutex) {
  nn::os::WaitConditionVariable(&mVariable, &mutex.mMutex);
}

void CConditionVariable::Signal() { nn::os::SignalConditionVariable(&mVariable); }

void CConditionVariable::Broadcast() { nn::os::BroadcastConditionVariable(&mVariable); }
