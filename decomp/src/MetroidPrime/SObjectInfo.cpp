#include "MetroidPrime/SObjectInfo.hpp"

void NGame::SObjectInfo::intrusive_dec_ref(SObjectInfo* info) {
  if (__atomic_fetch_sub(&info->mRefCount, 1, __ATOMIC_ACQ_REL) == 1) {
    delete info;
  }
}
