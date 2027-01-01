#include "rstl/owned_memory.hpp"

rstl::memory_description rstl::calc_memory_size(const std::initializer_list< memory_description >& list) {
  memory_description all;
  for (const memory_description& one : list) {
    all += one;
  }
  return all;
}
