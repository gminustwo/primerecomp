#include "Kyoto/Graphics/CGraphicsCommand.hpp"

#include "Kyoto/Graphics/CGraphicsCommandPool.hpp"

CGraphicsCommand::CGraphicsCommand(EGraphicsCommand command) : mCommand(command) {}

CGraphicsCommand::~CGraphicsCommand() {}

bool CGraphicsCommand::IsAllocatedFromCommandPool() const {
  return CGraphicsCommandPool::GetInstance()->Contains(this);
}

void* CGraphicsCommand::operator new(size_t size, const char*, const char*) {
  return CGraphicsCommandPool::GetInstance()->Allocate(uint(size));
}

void* CGraphicsCommand::allocate(size_t size) {
  return CGraphicsCommandPool::GetInstance()->Allocate(uint(size));
}

void* CGraphicsCommand::operator new(size_t size, const char*, const char*, IAllocator::EHint) {
  return CGraphicsCommandPool::GetInstance()->Allocate(uint(size));
}

void CGraphicsCommand::operator delete(void* ptr, size_t) {
  CGraphicsCommandPool::GetInstance()->Deallocate(static_cast< const uchar* >(ptr));
}

void CGraphicsCommand::operator delete(void* ptr, const char*, const char*) {
  CGraphicsCommandPool::GetInstance()->Deallocate(static_cast< const uchar* >(ptr));
}

void CGraphicsCommand::deallocate(void* ptr) {
  CGraphicsCommandPool::GetInstance()->Deallocate(static_cast< const uchar* >(ptr));
}

void CGraphicsCommand::operator delete(void* ptr, const char*, const char*, IAllocator::EHint) {
  CGraphicsCommandPool::GetInstance()->Deallocate(static_cast< const uchar* >(ptr));
}
