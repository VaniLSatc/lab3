package structs

import (
	"fmt"
	"strings"
)

type TNode struct {
	val   int
	left  *TNode
	right *TNode
}

func NewTNode(value int) *TNode {
	return &TNode{
		val:   value,
		left:  nil,
		right: nil,
	}
}

func NewTNodeWithChildren(value int, leftPtr *TNode, rightPtr *TNode) *TNode {
	return &TNode{
		val:   value,
		left:  leftPtr,
		right: rightPtr,
	}
}

type Tree struct {
	root *TNode
}

func NewTree() *Tree {
	return &Tree{
		root: nil,
	}
}

func (t *Tree) searchElement(node *TNode, val int) *TNode {
	if node == nil {
		return nil
	}
	if node.val == val {
		return node
	}

	leftSearch := t.searchElement(node.left, val)
	if leftSearch != nil {
		return leftSearch
	}

	return t.searchElement(node.right, val)
}

func (t *Tree) fullBinaryCheck(node *TNode) bool {
	if node == nil {
		return true
	}
	if node.left == nil && node.right == nil {
		return true
	}

	if node.left != nil && node.right != nil {
		return t.fullBinaryCheck(node.left) && t.fullBinaryCheck(node.right)
	}
	return false
}

func (t *Tree) InsertNode(val int) bool {
	newNode := NewTNode(val)

	if t.root == nil {
		t.root = newNode
		return true
	}

	curr := t.root
	for curr != nil {
		if val > curr.val {
			if curr.right != nil {
				curr = curr.right
			} else {
				curr.right = newNode
				return true
			}
		} else if val < curr.val {
			if curr.left != nil {
				curr = curr.left
			} else {
				curr.left = newNode
				return true
			}
		} else {
			return false
		}
	}
	return false
}

func (t *Tree) SearchNode(val int) bool {
	foundNode := t.searchElement(t.root, val)
	return foundNode != nil
}

func (t *Tree) IsFullBinary() bool {
	return t.fullBinaryCheck(t.root)
}

func (t *Tree) PreOrder() []int {
	result := make([]int, 0)
	t.preorderTraverse(t.root, &result)
	return result
}

func (t *Tree) preorderTraverse(node *TNode, result *[]int) {
	if node == nil {
		return
	}
	*result = append(*result, node.val)
	t.preorderTraverse(node.left, result)
	t.preorderTraverse(node.right, result)
}

func (t *Tree) InOrder() []int {
	result := make([]int, 0)
	t.inorderTraverse(t.root, &result)
	return result
}

func (t *Tree) inorderTraverse(node *TNode, result *[]int) {
	if node == nil {
		return
	}
	t.inorderTraverse(node.left, result)
	*result = append(*result, node.val)
	t.inorderTraverse(node.right, result)
}

func (t *Tree) PostOrder() []int {
	result := make([]int, 0)
	t.postorderTraverse(t.root, &result)
	return result
}

func (t *Tree) postorderTraverse(node *TNode, result *[]int) {
	if node == nil {
		return
	}
	t.postorderTraverse(node.left, result)
	t.postorderTraverse(node.right, result)
	*result = append(*result, node.val)
}

func (t *Tree) LevelOrder() []int {
	if t.root == nil {
		return []int{}
	}

	result := make([]int, 0)
	queue := []*TNode{t.root}

	for len(queue) > 0 {
		node := queue[0]
		queue = queue[1:]

		result = append(result, node.val)

		if node.left != nil {
			queue = append(queue, node.left)
		}
		if node.right != nil {
			queue = append(queue, node.right)
		}
	}

	return result
}

func (t *Tree) Height() int {
	return t.calculateHeight(t.root)
}

func (t *Tree) calculateHeight(node *TNode) int {
	if node == nil {
		return 0
	}

	leftHeight := t.calculateHeight(node.left)
	rightHeight := t.calculateHeight(node.right)

	if leftHeight > rightHeight {
		return leftHeight + 1
	}
	return rightHeight + 1
}

func (t *Tree) Size() int {
	return t.countNodes(t.root)
}

func (t *Tree) countNodes(node *TNode) int {
	if node == nil {
		return 0
	}
	return 1 + t.countNodes(node.left) + t.countNodes(node.right)
}

func (t *Tree) IsEmpty() bool {
	return t.root == nil
}

func (t *Tree) GetRootValue() (int, bool) {
	if t.root == nil {
		return 0, false
	}
	return t.root.val, true
}

func (t *Tree) PrintPreOrder() {
	elements := t.PreOrder()
	fmt.Println("PreOrder:", strings.Trim(fmt.Sprint(elements), "[]"))
}

func (t *Tree) PrintInOrder() {
	elements := t.InOrder()
	fmt.Println("InOrder:", strings.Trim(fmt.Sprint(elements), "[]"))
}

func (t *Tree) PrintPostOrder() {
	elements := t.PostOrder()
	fmt.Println("PostOrder:", strings.Trim(fmt.Sprint(elements), "[]"))
}

func (t *Tree) PrintLevelOrder() {
	elements := t.LevelOrder()
	fmt.Println("LevelOrder:", strings.Trim(fmt.Sprint(elements), "[]"))
}

func (t *Tree) String() string {
	if t.root == nil {
		return "Дерево пустое"
	}

	elements := t.LevelOrder()
	return fmt.Sprintf("Дерево (обход по уровням): %v", elements)
}
