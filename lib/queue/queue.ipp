#include "queue.hpp"

namespace lib::queue {

template <typename T, typename Alloc>
template <typename... Args>
Queue<T, Alloc>::Node::Node(Args &&...args)
    : next_(nullptr), data_(std::forward<Args>(args)...) {}

template <typename T, typename Alloc>
template <bool is_const>
Queue<T, Alloc>::QueueIterator<is_const>::QueueIterator() noexcept
    : cur_(nullptr) {}

template <typename T, typename Alloc>
template <bool is_const>
Queue<T, Alloc>::QueueIterator<is_const>::QueueIterator(
    Node *const cur) noexcept
    : cur_(cur) {}

template <typename T, typename Alloc>
template <bool is_const>
inline bool Queue<T, Alloc>::QueueIterator<is_const>::operator==(
    const QueueIterator<is_const> &other) const noexcept {
  return this->cur_ == other.cur_;
}

template <typename T, typename Alloc>
template <bool is_const>
inline bool Queue<T, Alloc>::QueueIterator<is_const>::operator!=(
    const QueueIterator<is_const> &other) const noexcept {
  return this->cur_ != other.cur_;
}

template <typename T, typename Alloc>
template <bool is_const>
inline Queue<T, Alloc>::QueueIterator<is_const>::reference
Queue<T, Alloc>::QueueIterator<is_const>::operator*() const {
  return cur_->data_;
}

template <typename T, typename Alloc>
template <bool is_const>
Queue<T, Alloc>::QueueIterator<is_const> &
Queue<T, Alloc>::QueueIterator<is_const>::operator++() {
  cur_ = cur_->next_;
  return *this;
}

template <typename T, typename Alloc>
template <bool is_const>
Queue<T, Alloc>::QueueIterator<is_const>
Queue<T, Alloc>::QueueIterator<is_const>::operator++(int) {
  QueueIterator<is_const> temp = *this;
  ++(*this);
  return temp;
}

template <typename T, typename Alloc>
template <bool is_const>
inline Queue<T, Alloc>::QueueIterator<is_const>::pointer
Queue<T, Alloc>::QueueIterator<is_const>::operator->() const {
  return &(cur_->data_);
}

template <typename T, typename Alloc>
Queue<T, Alloc>::Queue() : Queue(Alloc()) {}

template <typename T, typename Alloc>
Queue<T, Alloc>::Queue(const Alloc &alloc)
    : sz_(0), head_(nullptr), tail_(nullptr), alloc_(alloc) {}

template <typename T, typename Alloc>
Queue<T, Alloc>::Queue(std::size_t count, const T &value, const Alloc &alloc)
    : sz_(0), head_(nullptr), tail_(nullptr), alloc_(alloc) {
  for (std::size_t i = 0; i < count; ++i) {
    Push(value);
  }
}

template <typename T, typename Alloc>
template <std::forward_iterator Iter>
Queue<T, Alloc>::Queue(Iter begin, Iter end, const Alloc &alloc)
    : sz_(0), head_(nullptr), tail_(nullptr), alloc_(alloc) {
  while (begin != end) {
    Push(*begin);
    ++begin;
  }
}

template <typename T, typename Alloc>
Queue<T, Alloc>::Queue(const Queue &other)
    : Queue(
          other.begin(), other.end(),
          std::allocator_traits<
              NodeAlloc>::select_on_container_copy_construction(other.alloc_)) {
}

template <typename T, typename Alloc>
Queue<T, Alloc> &Queue<T, Alloc>::operator=(const Queue &other) {
  if (this != &other) {
    Clear();
    if constexpr (std::allocator_traits<NodeAlloc>::
                      propagate_on_container_copy_assignment::value) {
      alloc_ = other.alloc_;
    }
    for (auto &x : other) {
      Push(x);
    }
  }
  return *this;
}

template <typename T, typename Alloc>
Queue<T, Alloc>::Queue(Queue &&other) noexcept
    : sz_(other.sz_), head_(other.head_), tail_(other.tail_),
      alloc_(std::move(other.alloc_)) {
  other.sz_ = 0;
  other.head_ = nullptr;
  other.tail_ = nullptr;
}

template <typename T, typename Alloc>
Queue<T, Alloc> &Queue<T, Alloc>::operator=(Queue &&other) noexcept {
  if (this == &other) {
    return *this;
  }

  Clear();
  if constexpr (std::allocator_traits<
                    NodeAlloc>::propagate_on_container_move_assignment::value) {
    sz_ = other.sz_;
    head_ = other.head_;
    tail_ = other.tail_;
    alloc_ = other.alloc_;
    other.sz_ = 0;
    other.head_ = nullptr;
    other.tail_ = nullptr;
  } else if (alloc_ == other.alloc_) {
    sz_ = other.sz_;
    head_ = other.head_;
    tail_ = other.tail_;
    other.sz_ = 0;
    other.head_ = nullptr;
    other.tail_ = nullptr;
  } else {
    for (auto &x : other) {
      Push(std::move(x));
    }
  }
  return *this;
}

template <typename T, typename Alloc>
Queue<T, Alloc>::Queue(const std::initializer_list<T> &values,
                       const Alloc &alloc)
    : Queue(values.begin(), values.end(), alloc) {}

template <typename T, typename Alloc>
inline T &Queue<T, Alloc>::Front() noexcept {
  return head_->data_;
}

template <typename T, typename Alloc>
inline const T &Queue<T, Alloc>::Front() const noexcept {
  return head_->data_;
}

template <typename T, typename Alloc>
inline T &Queue<T, Alloc>::Back() noexcept {
  return tail_->data_;
}

template <typename T, typename Alloc>
inline T const &Queue<T, Alloc>::Back() const noexcept {
  return tail_->data_;
}

template <typename T, typename Alloc>
Queue<T, Alloc>::Iterator Queue<T, Alloc>::begin() noexcept {
  return Iterator(head_);
}

template <typename T, typename Alloc>
Queue<T, Alloc>::ConstIterator Queue<T, Alloc>::begin() const noexcept {
  return ConstIterator(head_);
}

template <typename T, typename Alloc>
Queue<T, Alloc>::Iterator Queue<T, Alloc>::end() noexcept {
  return Iterator(nullptr);
}

template <typename T, typename Alloc>
Queue<T, Alloc>::ConstIterator Queue<T, Alloc>::end() const noexcept {
  return ConstIterator(nullptr);
}

template <typename T, typename Alloc>
inline bool Queue<T, Alloc>::Empty() const noexcept {
  return sz_ == 0;
}

template <typename T, typename Alloc>
inline std::size_t Queue<T, Alloc>::Size() const noexcept {
  return sz_;
}

template <typename T, typename Alloc> void Queue<T, Alloc>::Clear() noexcept {
  while (sz_) {
    Pop();
  }
}

template <typename T, typename Alloc>
template <typename U>
void Queue<T, Alloc>::Push(U &&value) {
  Emplace(std::forward<U>(value));
}

template <typename T, typename Alloc>
template <typename... Args>
void Queue<T, Alloc>::Emplace(Args &&...args) {
  Node *new_node = std::allocator_traits<NodeAlloc>::allocate(alloc_, 1);
  std::allocator_traits<NodeAlloc>::construct(alloc_, new_node,
                                              std::forward<Args>(args)...);
  if (Empty()) {
    head_ = tail_ = new_node;
  } else {
    tail_->next_ = new_node;
    tail_ = new_node;
  }
  ++sz_;
}

template <typename T, typename Alloc> void Queue<T, Alloc>::Pop() noexcept {
  Node *old_head = head_;
  head_ = head_->next_;
  if (head_ == nullptr) {
    tail_ = nullptr;
  }
  std::allocator_traits<NodeAlloc>::destroy(alloc_, old_head);
  std::allocator_traits<NodeAlloc>::deallocate(alloc_, old_head, 1);
  --sz_;
}

template <typename T, typename Alloc> Queue<T, Alloc>::~Queue() { Clear(); }
} // namespace lib::queue
