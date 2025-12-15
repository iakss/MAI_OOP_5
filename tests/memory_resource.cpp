#include "memory_resource.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace test_memory_resource {

void test_basic_allocation() {
  std::cout << "Test 1: Basic allocation... ";

  lib::pmr::PoolMemoryResource pool(1024);

  // Test single allocation
  void *ptr1 = pool.allocate(64, 8);
  assert(ptr1 != nullptr);

  // Test multiple allocations
  void *ptr2 = pool.allocate(128, 8);
  void *ptr3 = pool.allocate(256, 8);
  assert(ptr2 != nullptr);
  assert(ptr3 != nullptr);

  pool.deallocate(ptr1, 64, 8);
  pool.deallocate(ptr2, 128, 8);
  pool.deallocate(ptr3, 256, 8);

  std::cout << "PASSED\n";
}

void test_alignment() {
  std::cout << "Test 2: Alignment handling... ";

  lib::pmr::PoolMemoryResource pool(1024);

  // Test different alignments
  void *ptr1 = pool.allocate(1, 1);
  void *ptr2 = pool.allocate(1, 2);
  void *ptr3 = pool.allocate(1, 4);
  void *ptr4 = pool.allocate(1, 8);
  void *ptr5 = pool.allocate(1, 16);

  // assert(ptr1 != nullptr);
  assert(ptr2 != nullptr);
  assert(ptr3 != nullptr);
  assert(ptr4 != nullptr);
  assert(ptr5 != nullptr);

  // Check alignment
  assert(reinterpret_cast<uintptr_t>(ptr2) % 2 == 0);
  assert(reinterpret_cast<uintptr_t>(ptr4) % 8 == 0);
  assert(reinterpret_cast<uintptr_t>(ptr5) % 16 == 0);

  std::cout << "PASSED\n";
}

void test_reuse_freed_memory() {
  std::cout << "Test 3: Reuse of freed memory... ";

  lib::pmr::PoolMemoryResource pool(1024);

  // Allocate and remember pointer
  void *ptr1 = pool.allocate(100, 8);
  std::size_t initial_pos = reinterpret_cast<std::size_t>(ptr1);

  pool.deallocate(ptr1, 100, 8);

  // Allocate same size - should reuse freed block
  void *ptr2 = pool.allocate(100, 8);
  assert(ptr2 != nullptr);

  // Should be at same position if exact fit
  assert(reinterpret_cast<std::size_t>(ptr2) == initial_pos);

  pool.deallocate(ptr2, 100, 8);

  std::cout << "PASSED\n";
}

void test_out_of_memory() {
  std::cout << "Test 4: Out of memory exception... ";

  lib::pmr::PoolMemoryResource pool(256);

  // Should succeed
  void *ptr1 = pool.allocate(128, 8);
  assert(ptr1 != nullptr);

  // Should also succeed
  void *ptr2 = pool.allocate(128, 8);
  assert(ptr2 != nullptr);

  // Should throw
  bool exception_thrown = false;
  try {
    pool.allocate(1, 1); // No more space
  } catch (const std::runtime_error &) {
    exception_thrown = true;
  } catch (...) {
    exception_thrown = true;
  }

  assert(exception_thrown);

  pool.deallocate(ptr1, 128, 8);
  pool.deallocate(ptr2, 128, 8);

  std::cout << "PASSED\n";
}

void test_zero_allocation() {
  std::cout << "Test 5: Zero-sized allocation... ";

  lib::pmr::PoolMemoryResource pool(1024);

  void *ptr = pool.allocate(0, 1);
  assert(ptr == nullptr);

  pool.deallocate(nullptr, 0, 1); // Should handle gracefully

  std::cout << "PASSED\n";
}

void test_is_equal() {
  std::cout << "Test 6: is_equal comparison... ";

  lib::pmr::PoolMemoryResource pool1(1024);
  lib::pmr::PoolMemoryResource pool2(1024);

  assert(pool1 == pool1);    // Same object
  assert(!(pool1 == pool2)); // Different objects

  const std::pmr::memory_resource &base1 = pool1;
  const std::pmr::memory_resource &base2 = pool2;

  assert(base1.is_equal(base1));
  assert(!base1.is_equal(base2));

  std::cout << "PASSED\n";
}

void test_fragmentation_handling() {
  std::cout << "Test 7: Fragmentation handling... ";

  lib::pmr::PoolMemoryResource pool(1024);

  // Allocate blocks of different sizes
  void *blocks[5];
  for (int i = 0; i < 5; ++i) {
    blocks[i] = pool.allocate(64 * (i + 1), 8);
    assert(blocks[i] != nullptr);
  }

  // Free some blocks in non-contiguous order
  pool.deallocate(blocks[1], 128, 8);
  pool.deallocate(blocks[3], 256, 8);

  // Allocate blocks that should fit in freed spaces
  void *new_small = pool.allocate(64, 8);   // Should fit where blocks[1] was
  void *new_medium = pool.allocate(128, 8); // Should fit where blocks[3] was

  assert(new_small != nullptr);
  assert(new_medium != nullptr);

  // Cleanup
  pool.deallocate(blocks[0], 64, 8);
  pool.deallocate(blocks[2], 192, 8);
  pool.deallocate(blocks[4], 320, 8);
  pool.deallocate(new_small, 64, 8);
  pool.deallocate(new_medium, 128, 8);

  std::cout << "PASSED\n";
}

void run_all_tests() {
  std::cout << "=== Running PoolMemoryResource Tests ===\n";

  test_basic_allocation();
  test_alignment();
  test_reuse_freed_memory();
  test_out_of_memory();
  test_zero_allocation();
  test_is_equal();
  test_fragmentation_handling();

  std::cout << "\n=== All PoolMemoryResource tests PASSED ===\n";
}

} // namespace test_memory_resource

int main() {
  test_memory_resource::run_all_tests();
  return 0;
}
