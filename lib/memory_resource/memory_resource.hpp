#pragma once

#include <map>
#include <memory_resource>
#include <queue>

namespace lib::pmr {

class PoolMemoryResource : public std::pmr::memory_resource {
public:
  explicit PoolMemoryResource(std::size_t pool_size);
  ~PoolMemoryResource();

  PoolMemoryResource(const PoolMemoryResource &) = delete;
  PoolMemoryResource &operator=(const PoolMemoryResource &) = delete;

private:
  void *do_allocate(std::size_t bytes, std::size_t alignment) final;
  void do_deallocate(void *ptr, std::size_t bytes, std::size_t alignment) final;
  bool do_is_equal(const std::pmr::memory_resource &other) const noexcept final;

  friend bool operator==(const PoolMemoryResource &first,
                         const PoolMemoryResource &second) noexcept;

private:
  std::size_t pool_size_;
  char *pool_;
  std::size_t allocated_size_;
  std::map<char *, std::size_t> allocated_;
  // Я надеюсь, что внутри std::map можно использовать не std::map, потому что
  // хранить что-то вроде std::map<std::size_t, std::map<char *, bool>> - это
  // идиотизм.
  std::map<std::size_t, std::queue<char *>> freed_;
};
} // namespace lib::pmr
