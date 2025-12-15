#include "queue.hpp"
#include "memory_resource.hpp"
#include <gtest/gtest.h>
#include <memory_resource>
#include <string>
#include <utility>
#include <vector>

// Тест на конструктор по умолчанию
TEST(QueueTest, DefaultConstructor) {
  lib::queue::Queue<int> queue;
  ASSERT_TRUE(queue.Empty());
  ASSERT_EQ(queue.Size(), 0);
  ASSERT_EQ(queue.begin(), queue.end());
}

// Тест на конструктор с аллокатором
TEST(QueueTest, ConstructorWithAllocator) {
  std::allocator<int> alloc;
  lib::queue::Queue<int, std::allocator<int>> queue(alloc);
  ASSERT_TRUE(queue.Empty());
  ASSERT_EQ(queue.Size(), 0);
  ASSERT_EQ(queue.begin(), queue.end());
}

// Тест на конструктор с начальным размером и значением
TEST(QueueTest, ConstructorWithSizeAndValue) {
  lib::queue::Queue<int> queue(5, 42);
  ASSERT_FALSE(queue.Empty());
  ASSERT_EQ(queue.Size(), 5);
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    ASSERT_EQ(*it, 42);
  }
}

// Тест на конструктор с начальным размером, значением и аллокатором
TEST(QueueTest, ConstructorWithSizeValueAndAllocator) {
  std::allocator<int> alloc;
  lib::queue::Queue<int, std::allocator<int>> queue(5, 42, alloc);
  ASSERT_FALSE(queue.Empty());
  ASSERT_EQ(queue.Size(), 5);
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    ASSERT_EQ(*it, 42);
  }
}

// Тест на конструктор с диапазоном
TEST(QueueTest, ConstructorWithRange) {
  std::vector<int> vec = {1, 2, 3, 4, 5};
  lib::queue::Queue<int> queue(vec.begin(), vec.end());
  ASSERT_FALSE(queue.Empty());
  ASSERT_EQ(queue.Size(), 5);
  int i = 1;
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на конструктор с диапазоном и аллокатором
TEST(QueueTest, ConstructorWithRangeAndAllocator) {
  std::vector<int> vec = {1, 2, 3, 4, 5};
  std::allocator<int> alloc;
  lib::queue::Queue<int, std::allocator<int>> queue(vec.begin(), vec.end(),
                                                    alloc);
  ASSERT_FALSE(queue.Empty());
  ASSERT_EQ(queue.Size(), 5);
  int i = 1;
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на конструктор копирования
TEST(QueueTest, CopyConstructor) {
  lib::queue::Queue<int> queue1;
  queue1.Push(1);
  queue1.Push(2);
  queue1.Push(3);

  lib::queue::Queue<int> queue2(queue1);
  ASSERT_FALSE(queue2.Empty());
  ASSERT_EQ(queue2.Size(), 3);
  int i = 1;
  for (auto it = queue2.begin(); it != queue2.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на оператор копирующего присваивания
TEST(QueueTest, CopyAssignmentOperator) {
  lib::queue::Queue<int> queue1;
  queue1.Push(1);
  queue1.Push(2);
  queue1.Push(3);

  lib::queue::Queue<int> queue2;
  queue2 = queue1;
  ASSERT_FALSE(queue2.Empty());
  ASSERT_EQ(queue2.Size(), 3);
  int i = 1;
  for (auto it = queue2.begin(); it != queue2.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на конструктор перемещения
TEST(QueueTest, MoveConstructor) {
  lib::queue::Queue<int> queue1;
  queue1.Push(1);
  queue1.Push(2);
  queue1.Push(3);

  lib::queue::Queue<int> queue2(std::move(queue1));
  ASSERT_FALSE(queue2.Empty());
  ASSERT_EQ(queue2.Size(), 3);
  ASSERT_TRUE(queue1.Empty());
  int i = 1;
  for (auto it = queue2.begin(); it != queue2.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на оператор перемещающего присваивания
TEST(QueueTest, MoveAssignmentOperator) {
  lib::queue::Queue<int> queue1;
  queue1.Push(1);
  queue1.Push(2);
  queue1.Push(3);

  lib::queue::Queue<int> queue2;
  queue2 = std::move(queue1);
  ASSERT_FALSE(queue2.Empty());
  ASSERT_EQ(queue2.Size(), 3);
  ASSERT_TRUE(queue1.Empty());
  int i = 1;
  for (auto it = queue2.begin(); it != queue2.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на конструктор с initializer_list
TEST(QueueTest, InitializerListConstructor) {
  lib::queue::Queue<int> queue({1, 2, 3, 4, 5});
  ASSERT_FALSE(queue.Empty());
  ASSERT_EQ(queue.Size(), 5);
  int i = 1;
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на конструктор с initializer_list и аллокатором
TEST(QueueTest, InitializerListConstructorWithAllocator) {
  std::allocator<int> alloc;
  lib::queue::Queue<int, std::allocator<int>> queue({1, 2, 3, 4, 5}, alloc);
  ASSERT_FALSE(queue.Empty());
  ASSERT_EQ(queue.Size(), 5);
  int i = 1;
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на метод Front
TEST(QueueTest, Front) {
  lib::queue::Queue<int> queue;
  queue.Push(1);
  queue.Push(2);
  ASSERT_EQ(queue.Front(), 1);
  queue.Pop();
  ASSERT_EQ(queue.Front(), 2);
}

// Тест на метод Back
TEST(QueueTest, Back) {
  lib::queue::Queue<int> queue;
  queue.Push(1);
  ASSERT_EQ(queue.Back(),
            1); // После добавления первого элемента Back() должен возвращать 1
  queue.Push(2);
  ASSERT_EQ(queue.Back(),
            2); // После добавления второго элемента Back() должен возвращать 2
  queue.Pop();
  ASSERT_EQ(queue.Back(),
            2); // После удаления первого элемента Back() должен возвращать 1
}

// Тест на метод Push
TEST(QueueTest, Push) {
  lib::queue::Queue<int> queue;
  queue.Push(1);
  queue.Push(2);
  ASSERT_EQ(queue.Front(), 1);
  ASSERT_EQ(queue.Back(), 2);
  ASSERT_EQ(queue.Size(), 2);
}

// Тест на метод Emplace
TEST(QueueTest, Emplace) {
  lib::queue::Queue<std::string> queue;
  queue.Emplace("hello");
  queue.Emplace("world");
  ASSERT_EQ(queue.Front(), "hello");
  ASSERT_EQ(queue.Back(), "world");
  ASSERT_EQ(queue.Size(), 2);
}

// Тест на метод Pop
TEST(QueueTest, Pop) {
  lib::queue::Queue<int> queue;
  queue.Push(1);
  queue.Push(2);
  queue.Pop();
  ASSERT_EQ(queue.Front(), 2);
  ASSERT_EQ(queue.Size(), 1);
  queue.Pop();
  ASSERT_TRUE(queue.Empty());
}

// Тест на метод Clear
TEST(QueueTest, Clear) {
  lib::queue::Queue<int> queue;
  queue.Push(1);
  queue.Push(2);
  queue.Clear();
  ASSERT_TRUE(queue.Empty());
  ASSERT_EQ(queue.Size(), 0);
}

// Тест на итераторы
TEST(QueueTest, Iterators) {
  lib::queue::Queue<int> queue;
  queue.Push(1);
  queue.Push(2);
  queue.Push(3);

  int i = 1;
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на работу со стандартным аллокатором
TEST(QueueTest, WithStandardAllocator) {
  std::allocator<int> alloc;
  lib::queue::Queue<int, std::allocator<int>> queue(alloc);
  queue.Push(1);
  queue.Push(2);
  ASSERT_EQ(queue.Front(), 1);
  ASSERT_EQ(queue.Back(), 2);
  ASSERT_EQ(queue.Size(), 2);
}

// Тест на работу с polymorphic_allocator и PoolMemoryResource
TEST(QueueTest, WithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue(alloc);
  ASSERT_TRUE(queue.Empty());
  ASSERT_EQ(queue.Size(), 0);
}

// Тест на добавление элементов с polymorphic_allocator и PoolMemoryResource
TEST(QueueTest, PushWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue(alloc);
  queue.Push(1);
  queue.Push(2);
  ASSERT_EQ(queue.Front(), 1);
  ASSERT_EQ(queue.Back(), 2);
  ASSERT_EQ(queue.Size(), 2);
}

// Тест на удаление элементов с polymorphic_allocator и PoolMemoryResource
TEST(QueueTest, PopWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue(alloc);
  queue.Push(1);
  queue.Push(2);
  queue.Pop();
  ASSERT_EQ(queue.Front(), 2);
  ASSERT_EQ(queue.Back(), 2);
  ASSERT_EQ(queue.Size(), 1);
  queue.Pop();
  ASSERT_TRUE(queue.Empty());
}

// Тест на итерацию с polymorphic_allocator и PoolMemoryResource
TEST(QueueTest, IteratorsWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue(alloc);
  queue.Push(1);
  queue.Push(2);
  queue.Push(3);

  int i = 1;
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на метод Clear с polymorphic_allocator и PoolMemoryResource
TEST(QueueTest, ClearWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue(alloc);
  queue.Push(1);
  queue.Push(2);
  queue.Clear();
  ASSERT_TRUE(queue.Empty());
  ASSERT_EQ(queue.Size(), 0);
}

// Тест на метод Emplace с polymorphic_allocator и PoolMemoryResource
TEST(QueueTest, EmplaceWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<std::string> alloc(&pool_resource);

  lib::queue::Queue<std::string, std::pmr::polymorphic_allocator<std::string>>
      queue(alloc);
  queue.Emplace("hello");
  queue.Emplace("world");
  ASSERT_EQ(queue.Front(), "hello");
  ASSERT_EQ(queue.Back(), "world");
  ASSERT_EQ(queue.Size(), 2);
}

// Тест на конструктор копирования с polymorphic_allocator и PoolMemoryResource
TEST(QueueTest, CopyConstructorWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue1(alloc);
  queue1.Push(1);
  queue1.Push(2);
  queue1.Push(3);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue2(queue1);
  ASSERT_FALSE(queue2.Empty());
  ASSERT_EQ(queue2.Size(), 3);
  int i = 1;
  for (auto it = queue2.begin(); it != queue2.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на оператор копирующего присваивания с polymorphic_allocator и
// PoolMemoryResource
TEST(QueueTest,
     CopyAssignmentOperatorWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue1(alloc);
  queue1.Push(1);
  queue1.Push(2);
  queue1.Push(3);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue2(alloc);
  queue2 = queue1;
  ASSERT_FALSE(queue2.Empty());
  ASSERT_EQ(queue2.Size(), 3);
  int i = 1;
  for (auto it = queue2.begin(); it != queue2.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на конструктор перемещения с polymorphic_allocator и PoolMemoryResource
TEST(QueueTest, MoveConstructorWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue1(alloc);
  queue1.Push(1);
  queue1.Push(2);
  queue1.Push(3);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue2(
      std::move(queue1));
  ASSERT_FALSE(queue2.Empty());
  ASSERT_EQ(queue2.Size(), 3);
  ASSERT_TRUE(queue1.Empty());
  int i = 1;
  for (auto it = queue2.begin(); it != queue2.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на оператор перемещающего присваивания с polymorphic_allocator и
// PoolMemoryResource
TEST(QueueTest,
     MoveAssignmentOperatorWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024);
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue1(alloc);
  queue1.Push(1);
  queue1.Push(2);
  queue1.Push(3);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue2(alloc);
  queue2 = std::move(queue1);
  ASSERT_FALSE(queue2.Empty());
  ASSERT_EQ(queue2.Size(), 3);
  ASSERT_TRUE(queue1.Empty());
  int i = 1;
  for (auto it = queue2.begin(); it != queue2.end(); ++it) {
    ASSERT_EQ(*it, i++);
  }
}

// Тест на работу с большим количеством элементов с polymorphic_allocator и
// PoolMemoryResource
TEST(QueueTest, LargeQueueWithPolymorphicAllocatorAndPoolMemoryResource) {
  lib::pmr::PoolMemoryResource pool_resource(1024 * 1024); // 1MB
  std::pmr::polymorphic_allocator<int> alloc(&pool_resource);

  lib::queue::Queue<int, std::pmr::polymorphic_allocator<int>> queue(alloc);
  const int size = 1000;
  for (int i = 0; i < size; ++i) {
    queue.Push(i);
  }
  ASSERT_EQ(queue.Size(), size);
  for (int i = 0; i < size; ++i) {
    ASSERT_EQ(queue.Front(), i);
    queue.Pop();
  }
  ASSERT_TRUE(queue.Empty());
}

// Тест на проверку корректности работы с большим количеством элементов
TEST(QueueTest, LargeQueue) {
  lib::queue::Queue<int> queue;
  const int size = 1000;
  for (int i = 0; i < size; ++i) {
    queue.Push(i);
  }
  ASSERT_EQ(queue.Size(), size);
  for (int i = 0; i < size; ++i) {
    ASSERT_EQ(queue.Front(), i);
    queue.Pop();
  }
  ASSERT_TRUE(queue.Empty());
}

// Тест на проверку работы с типами, требующими вызова конструктора и
// деструктора
TEST(QueueTest, ComplexType) {
  struct ComplexType {
    int x;
    std::string s;
    ComplexType(int x, const std::string &s) : x(x), s(s) {}
  };

  lib::queue::Queue<ComplexType> queue;
  queue.Emplace(1, "test1");
  queue.Emplace(2, "test2");
  ASSERT_EQ(queue.Front().x, 1);
  ASSERT_EQ(queue.Front().s, "test1");
  ASSERT_EQ(queue.Back().x, 2);
  ASSERT_EQ(queue.Back().s, "test2");
  ASSERT_EQ(queue.Size(), 2);
}
