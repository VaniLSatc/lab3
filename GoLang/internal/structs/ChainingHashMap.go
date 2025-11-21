package structs

import (
	"fmt"
	"hash/fnv"
	"strings"
)

type HashNode[K comparable, V any] struct {
	key   K
	value V
	next  *HashNode[K, V]
}

func NewHashNode[K comparable, V any](key K, value V) *HashNode[K, V] {
	return &HashNode[K, V]{
		key:   key,
		value: value,
		next:  nil,
	}
}

type ChainingHash[K comparable, V any] struct {
	buckets  []*HashNode[K, V]
	size     int
	capacity int
}

func NewChainingHash[K comparable, V any]() *ChainingHash[K, V] {
	capacity := 10
	return &ChainingHash[K, V]{
		buckets:  make([]*HashNode[K, V], capacity),
		size:     0,
		capacity: capacity,
	}
}

func NewChainingHashWithCapacity[K comparable, V any](cap int) *ChainingHash[K, V] {
	if cap <= 0 {
		cap = 10
	}
	return &ChainingHash[K, V]{
		buckets:  make([]*HashNode[K, V], cap),
		size:     0,
		capacity: cap,
	}
}

func (h *ChainingHash[K, V]) hashFunc(key K) uint32 {
	hasher := fnv.New32a()

	keyStr := fmt.Sprintf("%v", key)
	hasher.Write([]byte(keyStr))

	return hasher.Sum32() % uint32(h.capacity)
}

func (h *ChainingHash[K, V]) Put(key K, value V) bool {
	hash := h.hashFunc(key)
	curr := h.buckets[hash]

	for curr != nil {
		if curr.key == key {
			curr.value = value
			return true
		}
		curr = curr.next
	}

	newNode := NewHashNode(key, value)
	newNode.next = h.buckets[hash]
	h.buckets[hash] = newNode
	h.size++

	return true
}

func (h *ChainingHash[K, V]) Get(key K) (V, bool) {
	hash := h.hashFunc(key)
	curr := h.buckets[hash]

	for curr != nil {
		if curr.key == key {
			return curr.value, true
		}
		curr = curr.next
	}

	var zero V
	return zero, false
}

func (h *ChainingHash[K, V]) Remove(key K) bool {
	hash := h.hashFunc(key)
	curr := h.buckets[hash]
	var prev *HashNode[K, V] = nil

	for curr != nil {
		if curr.key == key {
			if prev == nil {
				h.buckets[hash] = curr.next
			} else {
				prev.next = curr.next
			}
			h.size--
			return true
		}
		prev = curr
		curr = curr.next
	}
	return false
}

func (h *ChainingHash[K, V]) Contains(key K) bool {
	_, found := h.Get(key)
	return found
}

func (h *ChainingHash[K, V]) Size() int {
	return h.size
}

func (h *ChainingHash[K, V]) IsEmpty() bool {
	return h.size == 0
}

func (h *ChainingHash[K, V]) Capacity() int {
	return h.capacity
}

func (h *ChainingHash[K, V]) Clear() {
	for i := 0; i < h.capacity; i++ {
		h.buckets[i] = nil
	}
	h.size = 0
}

func (h *ChainingHash[K, V]) Keys() []K {
	keys := make([]K, 0, h.size)
	for i := 0; i < h.capacity; i++ {
		curr := h.buckets[i]
		for curr != nil {
			keys = append(keys, curr.key)
			curr = curr.next
		}
	}
	return keys
}

func (h *ChainingHash[K, V]) Values() []V {
	values := make([]V, 0, h.size)
	for i := 0; i < h.capacity; i++ {
		curr := h.buckets[i]
		for curr != nil {
			values = append(values, curr.value)
			curr = curr.next
		}
	}
	return values
}

func (h *ChainingHash[K, V]) Print() {
	for i := 0; i < h.capacity; i++ {
		fmt.Printf("[%d]: ", i)
		curr := h.buckets[i]
		var pairs []string
		for curr != nil {
			pairs = append(pairs, fmt.Sprintf("{%v: %v}", curr.key, curr.value))
			curr = curr.next
		}
		if len(pairs) == 0 {
			fmt.Println("null")
		} else {
			fmt.Printf("%s -> null\n", strings.Join(pairs, " -> "))
		}
	}
}

func (h *ChainingHash[K, V]) String() string {
	var builder strings.Builder
	builder.WriteString(fmt.Sprintf("HashTable (size: %d, capacity: %d)\n", h.size, h.capacity))

	for i := 0; i < h.capacity; i++ {
		builder.WriteString(fmt.Sprintf("[%d]: ", i))
		curr := h.buckets[i]
		var pairs []string
		for curr != nil {
			pairs = append(pairs, fmt.Sprintf("{%v: %v}", curr.key, curr.value))
			curr = curr.next
		}
		if len(pairs) == 0 {
			builder.WriteString("null\n")
		} else {
			builder.WriteString(fmt.Sprintf("%s -> null\n", strings.Join(pairs, " -> ")))
		}
	}
	return builder.String()
}

func (h *ChainingHash[K, V]) LoadFactor() float64 {
	return float64(h.size) / float64(h.capacity)
}

func (h *ChainingHash[K, V]) Rehash(newCapacity int) {
	if newCapacity <= 0 {
		return
	}

	oldBuckets := h.buckets
	oldCapacity := h.capacity

	h.buckets = make([]*HashNode[K, V], newCapacity)
	h.capacity = newCapacity
	h.size = 0

	for i := 0; i < oldCapacity; i++ {
		curr := oldBuckets[i]
		for curr != nil {
			h.Put(curr.key, curr.value)
			curr = curr.next
		}
	}
}

func (h *ChainingHash[K, V]) AutoRehash(threshold float64) {
	if h.LoadFactor() > threshold {
		newCapacity := h.capacity * 2
		h.Rehash(newCapacity)
	}
}
