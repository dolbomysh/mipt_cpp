#include <cstring>
#include <iostream>

struct Element {
  char* value;
  Element* ptr;
  size_t size;
};

void Push(Element** back, size_t& stack_size) {
  char current_char;
  char space;
  int scanf_return_1;
  int scanf_return_2;

  size_t size = 10;
  char* value = new char[size];

  scanf_return_2 = scanf("%c", &space);
  scanf_return_1 = scanf("%c", &current_char);
  ++scanf_return_1;
  ++scanf_return_2;

  size_t index = 0;
  while (current_char != '\n') {
    if (index < size) {
      value[index] = current_char;
      index += 1;

    } else {
      char* temp = new char[2 * size];
      memcpy(temp, value, size);
      size *= 2;
      delete[] value;
      value = temp;
      value[index] = current_char;
      index += 1;
    }
    scanf_return_1 = scanf("%c", &current_char);
    ++scanf_return_1;
  }
  if (index > 0) {
    Element* element = new Element;
    element->value = new char[index];
    element->size = index;
    memcpy(element->value, value, index);
    element->ptr = *back;
    *back = element;
  }
  delete[] value;
  stack_size += 1;
}

void Back(Element** back) {
  for (size_t i = 0; i < (*back)->size; ++i) {
    std::cout << (*back)->value[i];
  }
}

void Pop(Element** back, size_t& stack_size) {
  for (size_t i = 0; i < (*back)->size; ++i) {
    std::cout << (*back)->value[i];
  }
  std::cout << std::endl;
  stack_size -= 1;
  Element* temp = *back;
  *back = (*back)->ptr;
  delete[] temp->value;
  delete temp;
}

void Clear(Element** back, size_t& stack_size) {
  while (*back != nullptr) {
    Element* temp = *back;
    *back = (*back)->ptr;
    delete[] temp->value;
    delete temp;
  }
  stack_size = 0;
}

int main() {
  Element* back = nullptr;
  size_t stack_size = 0;
  char command[6];
  std::cin >> command;
  while (strcmp(command, "exit") != 0) {
    if (strcmp(command, "push") == 0) {
      Push(&back, stack_size);
      std::cout << "ok" << std::endl;
    } else if (strcmp(command, "size") == 0) {
      std::cout << stack_size << std::endl;
    } else if (strcmp(command, "pop") == 0) {
      if (stack_size == 0) {
        std::cout << "error" << std::endl;
      } else {
        Pop(&back, stack_size);
      }
    } else if (strcmp(command, "back") == 0) {
      if (stack_size == 0) {
        std::cout << "error" << std::endl;
      } else {
        Back(&back);
        std::cout << std::endl;
      }
    } else if (strcmp(command, "clear") == 0) {
      Clear(&back, stack_size);
      std::cout << "ok" << std::endl;
    }
    std::cin >> command;
  }
  Clear(&back, stack_size);
  delete back;
  std::cout << "bye";
}