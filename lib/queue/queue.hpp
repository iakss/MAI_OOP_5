#pragma once

#include <iterator>
#include <memory_resource>
#include <type_traits>

namespace lib::queue {

template <typename T, typename Alloc = std::allocator<T>> class Queue {
private:
  class Node {
    friend class Queue;
    friend class Iterator;
    friend class ConstIterator;

  public:
    template <typename... Args> explicit Node(Args &&...args);

  private:
    Node *next_;
    T data_;
  };

public:
  template <bool is_const> class QueueIterator {
    friend class Queue;

  public:
    using value_type = std::conditional_t<is_const, const T, T>;
    using reference = value_type &;
    using pointer = value_type *;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::forward_iterator_tag;

    inline bool operator==(const QueueIterator &other) const noexcept;
    inline bool operator!=(const QueueIterator &other) const noexcept;
    inline reference operator*() const;
    QueueIterator<is_const> &operator++();
    QueueIterator<is_const> operator++(int);
    inline pointer operator->() const;

  public:
    QueueIterator() noexcept;
    explicit QueueIterator(Node *const cur) noexcept;

  private:
    using NodeType = std::conditional_t<is_const, const Node, Node>;
    NodeType *cur_;
  };

public:
  using Iterator = QueueIterator<false>;
  using ConstIterator = QueueIterator<true>;
  Queue();
  explicit Queue(const Alloc &alloc);
  explicit Queue(std::size_t count, const Alloc &alloc = Alloc());
  explicit Queue(std::size_t count, const T &value,
                 const Alloc &alloc = Alloc());

  template <std::forward_iterator Iter>
  Queue(Iter begin, Iter end, const Alloc &alloc = Alloc());

  Queue(const Queue &other);
  Queue &operator=(const Queue &other);
  Queue(Queue &&other) noexcept;
  Queue &operator=(Queue &&other) noexcept;

  Queue(const std::initializer_list<T> &values, const Alloc &alloc = Alloc());

  ~Queue();

  inline T &Front() noexcept;
  inline const T &Front() const noexcept;
  inline T &Back() noexcept;
  inline const T &Back() const noexcept;

  Iterator begin() noexcept;
  ConstIterator begin() const noexcept;
  Iterator end() noexcept;
  ConstIterator end() const noexcept;

  inline bool Empty() const noexcept;
  inline std::size_t Size() const noexcept;

  void Clear() noexcept;

  template <typename U> void Push(U &&value);

  template <typename... Args> void Emplace(Args &&...args);

  void Pop() noexcept;

private:
  std::size_t sz_;
  Node *head_;
  Node *tail_;

  using NodeAlloc =
      typename std::allocator_traits<Alloc>::template rebind_alloc<Node>;

  [[no_unique_address]]
  NodeAlloc alloc_;
};

namespace lib::pmr {
template <typename T>
using Queue = queue::Queue<T, std::pmr::polymorphic_allocator<T>>;
}
} // namespace lib::queue

#include "queue.ipp"
