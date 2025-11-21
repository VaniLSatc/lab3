package structs

import (
	"encoding/json"
	"fmt"
)

type Array struct {
	Data     []string `json:"data"`
	Size     int      `json:"size"`
	Capacity int      `json:"capacity,omitempty"`
}

func NewArray() *Array {
	return &Array{
		Data:     make([]string, 10),
		Size:     0,
		Capacity: 10,
	}
}

func NewArrayWithCapacity(cap int) *Array {
	return &Array{
		Data:     make([]string, cap),
		Size:     0,
		Capacity: cap,
	}
}

func (a *Array) doubleCapacity() {
	newCapacity := a.Capacity * 2
	if newCapacity == 0 {
		newCapacity = 1
	}

	newData := make([]string, newCapacity)
	copy(newData, a.Data[:a.Size])
	a.Data = newData
	a.Capacity = newCapacity
}

func (a *Array) Cap() int {
	return a.Capacity
}

func (a *Array) Length() int {
	return a.Size
}

func (a *Array) PushBack(value string) bool {
	if a.Size >= a.Capacity {
		a.doubleCapacity()
	}
	a.Data[a.Size] = value
	a.Size++
	return true
}

func (a *Array) PushByIndex(value string, index int) bool {
	if index > a.Size {
		return false
	}

	if a.Size >= a.Capacity {
		a.doubleCapacity()
	}

	for i := a.Size; i > index; i-- {
		a.Data[i] = a.Data[i-1]
	}

	a.Data[index] = value
	a.Size++
	return true
}

func (a *Array) GetByIndex(index int) string {
	if index >= a.Size || index < 0 {
		return ""
	}
	return a.Data[index]
}

func (a *Array) DeleteByIndex(index int) bool {
	if index >= a.Size {
		return false
	}

	for i := index; i < a.Size-1; i++ {
		a.Data[i] = a.Data[i+1]
	}
	a.Size--
	return true
}

func (a *Array) SwapByIndex(value string, index int) bool {
	if index >= a.Size {
		return false
	}
	a.Data[index] = value
	return true
}

func (a *Array) Print() {
	for i := 0; i < a.Size; i++ {
		fmt.Print(a.Data[i])
		if i < (a.Size - 1) {
			fmt.Print(" ")
		}
	}
	fmt.Println()
}

// MarshalJSON реализует интерфейс json.Marshaler
func (a *Array) MarshalJSON() ([]byte, error) {
	type Alias Array
	return json.Marshal(&struct {
		*Alias
		ActualData []string `json:"actual_data"`
	}{
		Alias:      (*Alias)(a),
		ActualData: a.Data[:a.Size],
	})
}

// UnmarshalJSON реализует интерфейс json.Unmarshaler
func (a *Array) UnmarshalJSON(data []byte) error {
	type Alias Array
	aux := &struct {
		*Alias
		ActualData []string `json:"actual_data"`
	}{
		Alias: (*Alias)(a),
	}

	if err := json.Unmarshal(data, &aux); err != nil {
		return err
	}

	a.Data = make([]string, a.Capacity)
	copy(a.Data, aux.ActualData)
	a.Size = len(aux.ActualData)

	return nil
}

// ToJSON сериализует массив в JSON строку
func (a *Array) ToJSON() (string, error) {
	bytes, err := json.Marshal(a)
	if err != nil {
		return "", err
	}
	return string(bytes), nil
}

// FromJSON десериализует JSON строку в массив
func (a *Array) FromJSON(jsonStr string) error {
	return json.Unmarshal([]byte(jsonStr), a)
}
