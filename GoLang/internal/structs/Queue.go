package structs

import (
	"fmt"
	"strings"
)

type QNode struct {
	data string
	next *QNode
}

func NewQNode() *QNode {
	return &QNode{
		data: "",
		next: nil,
	}
}

func NewQNodeWithValue(value string) *QNode {
	return &QNode{
		data: value,
		next: nil,
	}
}

type Queue struct {
	front *QNode
	rear  *QNode
	size  int
}

func NewQueue() *Queue {
	return &Queue{
		front: nil,
		rear:  nil,
		size:  0,
	}
}

func (q *Queue) Length() int {
	return q.size
}

func (q *Queue) Enqueue(value string) {
	newNode := NewQNodeWithValue(value)

	if q.rear == nil {
		q.front = newNode
		q.rear = newNode
	} else {
		q.rear.next = newNode
		q.rear = newNode
	}
	q.size++
}

func (q *Queue) Dequeue() string {
	if q.front == nil {
	}

	dequeuedElem := q.front.data

	q.front = q.front.next

	if q.front == nil {
		q.rear = nil
	}

	q.size--

	return dequeuedElem
}

func (q *Queue) Peek() string {
	if q.front == nil {
		return ""
	}
	return q.front.data
}

func (q *Queue) IsEmpty() bool {
	return q.front == nil
}

func (q *Queue) Clear() {
	for q.front != nil {
		q.Dequeue()
	}
}

func (q *Queue) Print() {
	if q.front == nil {
		fmt.Println("Очередь пустая")
		return
	}

	current := q.front
	var elements []string

	for current != nil {
		elements = append(elements, current.data)
		current = current.next
	}

	fmt.Println(strings.Join(elements, " "))
}

func (q *Queue) String() string {
	if q.front == nil {
		return "Очередь пустая"
	}

	current := q.front
	var elements []string

	for current != nil {
		elements = append(elements, current.data)
		current = current.next
	}

	return "front -> " + strings.Join(elements, " -> ") + " -> rear"
}
