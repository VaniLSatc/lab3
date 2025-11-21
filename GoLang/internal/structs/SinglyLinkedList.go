package structs

import (
	"fmt"
	"strings"
)

type FNode struct {
	val  string
	next *FNode
}

func NewFNode(value string) *FNode {
	return &FNode{
		val:  value,
		next: nil,
	}
}

type SinglyLinkedList struct {
	head *FNode
}

func NewSinglyLinkedList() *SinglyLinkedList {
	return &SinglyLinkedList{
		head: nil,
	}
}

func (s *SinglyLinkedList) InsertAtHead(val string) {
	newNode := NewFNode(val)
	newNode.next = s.head
	s.head = newNode
}

func (s *SinglyLinkedList) InsertAtTail(val string) {
	newNode := NewFNode(val)

	if s.head == nil {
		s.head = newNode
		return
	}

	tmp := s.head
	for tmp.next != nil {
		tmp = tmp.next
	}
	tmp.next = newNode
}

func (s *SinglyLinkedList) InsertBefore(target string, val string) error {
	if s.head == nil {
		return fmt.Errorf("список пустой, вставка невозможна")
	}

	if s.head.val == target {
		s.InsertAtHead(val)
		return nil
	}

	curr := s.head
	for curr.next != nil && curr.next.val != target {
		curr = curr.next
	}

	if curr.next != nil && curr.next.val == target {
		newNode := NewFNode(val)
		newNode.next = curr.next
		curr.next = newNode
		return nil
	}

	return fmt.Errorf("заданное значение '%s' не найдено", target)
}

func (s *SinglyLinkedList) InsertAfter(target string, val string) error {
	if s.head == nil {
		return fmt.Errorf("список пустой, вставка невозможна")
	}

	curr := s.head
	for curr != nil && curr.val != target {
		curr = curr.next
	}

	if curr != nil && curr.val == target {
		newNode := NewFNode(val)
		newNode.next = curr.next
		curr.next = newNode
		return nil
	}

	return fmt.Errorf("заданное значение '%s' не найдено", target)
}

func (s *SinglyLinkedList) DeleteHead() error {
	if s.head == nil {
		return fmt.Errorf("список пуст")
	}

	s.head = s.head.next
	return nil
}

func (s *SinglyLinkedList) DeleteTail() error {
	if s.head == nil {
		return fmt.Errorf("список пуст")
	}

	if s.head.next == nil {
		s.head = nil
		return nil
	}

	curr := s.head
	for curr.next != nil && curr.next.next != nil {
		curr = curr.next
	}

	curr.next = nil
	return nil
}

func (s *SinglyLinkedList) DeleteBefore(target string) error {
	if s.head == nil || s.head.next == nil {
		return fmt.Errorf("недостаточно элементов для удаления")
	}

	if s.head.next.val == target {
		return s.DeleteHead()
	}

	curr := s.head
	for curr.next != nil && curr.next.next != nil && curr.next.next.val != target {
		curr = curr.next
	}

	if curr.next != nil && curr.next.next != nil && curr.next.next.val == target {
		curr.next = curr.next.next
		return nil
	}

	return fmt.Errorf("заданное значение '%s' не найдено", target)
}

func (s *SinglyLinkedList) DeleteAfter(target string) error {
	if s.head == nil {
		return fmt.Errorf("список пустой, удаление невозможно")
	}

	curr := s.head
	for curr != nil && curr.val != target {
		curr = curr.next
	}

	if curr != nil && curr.next != nil {
		curr.next = curr.next.next
		return nil
	}

	if curr != nil && curr.next == nil {
		return fmt.Errorf("нет элемента после '%s'", target)
	}

	return fmt.Errorf("заданное значение '%s' не найдено", target)
}

func (s *SinglyLinkedList) DeleteByValue(target string) error {
	if s.head == nil {
		return fmt.Errorf("список пуст")
	}

	if s.head.val == target {
		return s.DeleteHead()
	}

	curr := s.head
	for curr.next != nil && curr.next.val != target {
		curr = curr.next
	}

	if curr.next != nil && curr.next.val == target {
		curr.next = curr.next.next
		return nil
	}

	return fmt.Errorf("заданное значение '%s' отсутствует в списке", target)
}

func (s *SinglyLinkedList) SearchByValue(target string) int {
	if s.head == nil {
		return -1
	}

	curr := s.head
	targetIndex := 0

	for curr != nil {
		if curr.val == target {
			return targetIndex
		}
		curr = curr.next
		targetIndex++
	}
	return -1
}

func (s *SinglyLinkedList) Length() int {
	count := 0
	curr := s.head

	for curr != nil {
		count++
		curr = curr.next
	}
	return count
}

func (s *SinglyLinkedList) IsEmpty() bool {
	return s.head == nil
}

func (s *SinglyLinkedList) GetHead() string {
	if s.head == nil {
		return ""
	}
	return s.head.val
}

func (s *SinglyLinkedList) Print() {
	if s.head == nil {
		fmt.Println("Список пуст")
		return
	}

	var elements []string
	curr := s.head

	for curr != nil {
		elements = append(elements, curr.val)
		curr = curr.next
	}

	fmt.Println(strings.Join(elements, " "))
}

func (s *SinglyLinkedList) String() string {
	if s.head == nil {
		return "Список пуст"
	}

	var elements []string
	curr := s.head

	for curr != nil {
		elements = append(elements, curr.val)
		curr = curr.next
	}

	return "head -> " + strings.Join(elements, " -> ") + " -> tail"
}

func (s *SinglyLinkedList) ToSlice() []string {
	var result []string
	curr := s.head

	for curr != nil {
		result = append(result, curr.val)
		curr = curr.next
	}

	return result
}

func (s *SinglyLinkedList) Clear() {
	s.head = nil
}
