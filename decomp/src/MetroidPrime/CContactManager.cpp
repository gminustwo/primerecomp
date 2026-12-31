#include "MetroidPrime/CContactManager.hpp"

CContactManager::CContactManager() {}

CContactManager::~CContactManager() {}

CContactResult CContactManager::ProcessContact(CStateManager& mgr, const CContactResult& a, const CContactResult& b) {
  return mProcessContact.Emit(mgr, a, b);
}
