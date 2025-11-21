package structs

import (
	"fmt"
	"strings"
)

type SNode struct {
	val  string
	next *SNode
}

func NewSNode(value string) *SNode {
	return &SNode{
		val:  value,
		next: nil,
	}
}

type Stack struct {
	head *SNode
	size int
}

func NewStack() *Stack {
	return &Stack{
		head: nil,
		size: 0,
	}
}

func NewStackWithCapacity(capacity int) *Stack {
	return &Stack{
		head: nil,
		size: 0,
	}
}

func (s *Stack) Push(val string) {
	newNode := NewSNode(val)
	newNode.next = s.head
	s.head = newNode
	s.size++
}

func (s *Stack) Pop() string {
	if s.head == nil {
	}

	deleteNode := s.head
	poppedElem := deleteNode.val

	s.head = s.head.next
	s.size--

	return poppedElem
}

func (s *Stack) Top() string {
	if s.head == nil {
		return ""
	}
	return s.head.val
}

func (s *Stack) Size() int {
	return s.size
}

func (s *Stack) IsEmpty() bool {
	return s.head == nil
}

func (s *Stack) Print() {
	current := s.head
	var elements []string

	fmt.Print("top -> ")
	for current != nil {
		elements = append([]string{current.val}, elements...)
		current = current.next
	}

	fmt.Print(strings.Join(elements, " -> "))
	fmt.Println(" -> bottom")
}

func (s *Stack) String() string {
	if s.head == nil {
		return "top -> bottom"
	}

	current := s.head
	var elements []string

	for current != nil {
		elements = append([]string{current.val}, elements...)
		current = current.next
	}

	return "top -> " + strings.Join(elements, " -> ") + " -> bottom"
}
