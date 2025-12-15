#include "memory_resource.hpp"

#include <stdexcept>

namespace lib::pmr {

PoolMemoryResource::PoolMemoryResource(std::size_t pool_size)
    : pool_size_(pool_size), allocated_size_(0) {
  pool_ = reinterpret_cast<char *>(std::malloc(pool_size_));
  if (pool_ == nullptr) {
    throw std::bad_alloc();
  }
}

void *PoolMemoryResource::do_allocate(std::size_t bytes,
                                      std::size_t alignment) {
  if (bytes == 0) {
    return nullptr;
  }

  std::size_t aligned_bytes = (bytes + alignment - 1) / alignment * alignment;
  std::size_t required = allocated_size_ + aligned_bytes;

  auto iter = freed_.lower_bound(aligned_bytes);
  char *ptr = nullptr;
  if (iter != freed_.end() && !(iter->second.empty())) {
    std::size_t sz = iter->first;
    auto &sz_queue = iter->second;
    ptr = sz_queue.front();
    sz_queue.pop();
    if (sz_queue.size() == 0) {
      freed_.erase(iter);
    }
    if (std::size_t delta_sz = sz - aligned_bytes; delta_sz > 0) {
      freed_[delta_sz].push(ptr + aligned_bytes);
    }
  } else {
    ptr = pool_ + allocated_size_;
    std::size_t free_space = pool_size_ - allocated_size_;
    char *aligned_ptr = reinterpret_cast<char *>(std::align(
        alignment, aligned_bytes, reinterpret_cast<void *&>(ptr), free_space));
    if (aligned_ptr == nullptr) {
      throw std::runtime_error("Out of memory!\n");
    }

    ptr = aligned_ptr;
  }
  allocated_size_ += (ptr - pool_) + aligned_bytes - allocated_size_;
  allocated_[ptr] = aligned_bytes;
  return ptr;
}

void PoolMemoryResource::do_deallocate(void *ptr, std::size_t bytes,
                                       std::size_t alignment) {
  if (ptr == nullptr || bytes == 0) {
    return;
  }

  std::size_t aligned_bytes = (bytes + alignment - 1) / alignment * alignment;

  char *char_ptr = reinterpret_cast<char *>(ptr);
  auto iter = allocated_.find(char_ptr);
  if (iter != allocated_.end() && iter->second == aligned_bytes) {
    allocated_.erase(iter);
    allocated_size_ -= aligned_bytes;
    freed_[aligned_bytes].push(char_ptr);
  }
}

bool PoolMemoryResource::do_is_equal(
    const std::pmr::memory_resource &other) const noexcept {
  return this == &other;
}

PoolMemoryResource::~PoolMemoryResource() {
  std::free(reinterpret_cast<void *>(pool_));
  pool_ = nullptr;
}

bool operator==(const PoolMemoryResource &first,
                const PoolMemoryResource &second) noexcept {
  if (&first == &second) {
    return true;
  }
  return false;
}
} // namespace lib::pmr
