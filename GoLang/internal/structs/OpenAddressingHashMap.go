package structs

import (
	"fmt"
	"hash/fnv"
	"strings"
)

type HashStatus int

const (
	EMPTY HashStatus = iota
	DELETED
	TAKEN
)

type HashEntry[K comparable, V any] struct {
	key    K
	value  V
	status HashStatus
}

func NewHashEntry[K comparable, V any]() *HashEntry[K, V] {
	return &HashEntry[K, V]{
		status: EMPTY,
	}
}

func NewHashEntryWithValues[K comparable, V any](key K, value V) *HashEntry[K, V] {
	return &HashEntry[K, V]{
		key:    key,
		value:  value,
		status: TAKEN,
	}
}

type OpenAddrHash[K comparable, V any] struct {
	buckets  []*HashEntry[K, V]
	size     int
	capacity int
}

func NewOpenAddrHash[K comparable, V any]() *OpenAddrHash[K, V] {
	capacity := 10
	buckets := make([]*HashEntry[K, V], capacity)
	for i := range buckets {
		buckets[i] = NewHashEntry[K, V]()
	}

	return &OpenAddrHash[K, V]{
		buckets:  buckets,
		size:     0,
		capacity: capacity,
	}
}

func NewOpenAddrHashWithCapacity[K comparable, V any](cap int) *OpenAddrHash[K, V] {
	if cap <= 0 {
		cap = 10
	}

	buckets := make([]*HashEntry[K, V], cap)
	for i := range buckets {
		buckets[i] = NewHashEntry[K, V]()
	}

	return &OpenAddrHash[K, V]{
		buckets:  buckets,
		size:     0,
		capacity: cap,
	}
}

func (h *OpenAddrHash[K, V]) hashFunc(key K) uint32 {
	hasher := fnv.New32a()
	keyStr := fmt.Sprintf("%v", key)
	hasher.Write([]byte(keyStr))
	return hasher.Sum32() % uint32(h.capacity)
}

func (h *OpenAddrHash[K, V]) Put(key K, value V) bool {
	if h.size >= h.capacity {
		fmt.Println("Хеш-таблица переполнена")
		return false
	}

	hash := h.hashFunc(key)
	deletedIndex := -1
	i := 0

	for i < h.capacity {
		index := (int(hash) + i) % h.capacity

		if h.buckets[index].status == EMPTY {
			h.buckets[index].key = key
			h.buckets[index].value = value
			h.buckets[index].status = TAKEN
			h.size++
			return true
		}

		if h.buckets[index].status == TAKEN && h.buckets[index].key == key {
			h.buckets[index].value = value
			return true
		}

		if deletedIndex == -1 && h.buckets[index].status == DELETED {
			deletedIndex = index
		}
		i++
	}

	if deletedIndex != -1 {
		h.buckets[deletedIndex].status = TAKEN
		h.buckets[deletedIndex].key = key
		h.buckets[deletedIndex].value = value
		h.size++
		return true
	}

	return false
}

func (h *OpenAddrHash[K, V]) Get(key K) (V, bool) {
	hash := h.hashFunc(key)
	i := 0

	for i < h.capacity {
		index := (int(hash) + i) % h.capacity

		if h.buckets[index].status == EMPTY {
			var zero V
			return zero, false
		}

		if h.buckets[index].status == DELETED {
			i++
			continue
		}

		if h.buckets[index].status == TAKEN && h.buckets[index].key == key {
			return h.buckets[index].value, true
		}
		i++
	}

	var zero V
	return zero, false
}

func (h *OpenAddrHash[K, V]) Remove(key K) bool {
	hash := h.hashFunc(key)
	i := 0

	for i < h.capacity {
		index := (int(hash) + i) % h.capacity

		if h.buckets[index].status == EMPTY {
			return false
		}

		if h.buckets[index].status == TAKEN && h.buckets[index].key == key {
			h.buckets[index].status = DELETED
			var zeroK K
			var zeroV V
			h.buckets[index].key = zeroK
			h.buckets[index].value = zeroV
			h.size--
			return true
		}
		i++
	}

	return false
}

func (h *OpenAddrHash[K, V]) Contains(key K) bool {
	_, found := h.Get(key)
	return found
}

func (h *OpenAddrHash[K, V]) Size() int {
	return h.size
}

func (h *OpenAddrHash[K, V]) Capacity() int {
	return h.capacity
}

func (h *OpenAddrHash[K, V]) IsEmpty() bool {
	return h.size == 0
}

func (h *OpenAddrHash[K, V]) IsFull() bool {
	return h.size >= h.capacity
}

func (h *OpenAddrHash[K, V]) LoadFactor() float64 {
	return float64(h.size) / float64(h.capacity)
}

func (h *OpenAddrHash[K, V]) Clear() {
	for i := 0; i < h.capacity; i++ {
		h.buckets[i].status = EMPTY
		var zeroK K
		var zeroV V
		h.buckets[i].key = zeroK
		h.buckets[i].value = zeroV
	}
	h.size = 0
}

func (h *OpenAddrHash[K, V]) Keys() []K {
	keys := make([]K, 0, h.size)
	for i := 0; i < h.capacity; i++ {
		if h.buckets[i].status == TAKEN {
			keys = append(keys, h.buckets[i].key)
		}
	}
	return keys
}

func (h *OpenAddrHash[K, V]) Values() []V {
	values := make([]V, 0, h.size)
	for i := 0; i < h.capacity; i++ {
		if h.buckets[i].status == TAKEN {
			values = append(values, h.buckets[i].value)
		}
	}
	return values
}

func (h *OpenAddrHash[K, V]) Print() {
	for i := 0; i < h.capacity; i++ {
		fmt.Printf("[%d]: ", i)

		switch h.buckets[i].status {
		case TAKEN:
			fmt.Printf("{%v: %v}\n", h.buckets[i].key, h.buckets[i].value)
		case DELETED:
			fmt.Println("DELETED")
		case EMPTY:
			fmt.Println("null")
		}
	}
	fmt.Println()
}

func (h *OpenAddrHash[K, V]) String() string {
	var builder strings.Builder
	builder.WriteString(fmt.Sprintf("OpenAddrHash (size: %d, capacity: %d, load factor: %.2f)\n",
		h.size, h.capacity, h.LoadFactor()))

	for i := 0; i < h.capacity; i++ {
		builder.WriteString(fmt.Sprintf("[%d]: ", i))

		switch h.buckets[i].status {
		case TAKEN:
			builder.WriteString(fmt.Sprintf("{%v: %v}\n", h.buckets[i].key, h.buckets[i].value))
		case DELETED:
			builder.WriteString("DELETED\n")
		case EMPTY:
			builder.WriteString("null\n")
		}
	}
	return builder.String()
}

func (h *OpenAddrHash[K, V]) Rehash(newCapacity int) {
	if newCapacity <= h.capacity {
		return
	}

	oldBuckets := h.buckets
	oldCapacity := h.capacity

	h.buckets = make([]*HashEntry[K, V], newCapacity)
	for i := range h.buckets {
		h.buckets[i] = NewHashEntry[K, V]()
	}
	h.capacity = newCapacity
	h.size = 0

	for i := 0; i < oldCapacity; i++ {
		if oldBuckets[i].status == TAKEN {
			h.Put(oldBuckets[i].key, oldBuckets[i].value)
		}
	}
}

func (h *OpenAddrHash[K, V]) AutoRehash(threshold float64) {
	if h.LoadFactor() > threshold {
		newCapacity := h.capacity * 2
		h.Rehash(newCapacity)
	}
}
