#include <iostream>

bool checkIndexUsed(size_t index, const size_t* used_indices, size_t array_number) {
    for (size_t j = 0; j < array_number; j++) {
        if (used_indices[j] == index) {
            return true;
        }
    }
    return false;
}

void SumOfProduct(int** arrays, size_t* array_sizes, size_t array_quantity,
                  size_t array_number, long long product, long long& result,
                  size_t* used_indices) {
    for (size_t i = 0; i < array_sizes[array_number]; ++i) {
        bool isIndexUsed = checkIndexUsed(i, used_indices, array_number);
        if (array_number == 0) {
            used_indices[array_number] = i;
            SumOfProduct(arrays, array_sizes, array_quantity,
                array_number + 1, arrays[array_number][i], result, used_indices);
        } else if (array_number == array_quantity - 1 && !isIndexUsed) {
            result += arrays[array_number][i] * (product);
        } else if (!isIndexUsed) {
            used_indices[array_number] = i;
            SumOfProduct(arrays, array_sizes, array_quantity,
               array_number + 1, product * arrays[array_number][i], result, used_indices);
        }
    }
}

int main(int argc, char** argv) {
    size_t array_quantity = argc - 1;
    size_t* array_sizes = new size_t[array_quantity];
    int** arrays = new int* [array_quantity];
    for (size_t i = 1; i < array_quantity + 1; ++i) {
        size_t quantity_i = atoi(argv[i]);
        array_sizes[i - 1] = quantity_i;
        int* ptr = new int[quantity_i];
        arrays[i - 1] = ptr;
        for (size_t j = 0; j < quantity_i; j++) {
            std::cin >> ptr[j];
        }
    }
    long long result = 0;
    size_t* used_indices = new size_t[array_quantity];
    SumOfProduct(arrays, array_sizes, array_quantity,
            0, 0, result, used_indices);
    std::cout << result;
    for (size_t i = 0; i < array_quantity ; ++i) {
        delete[] arrays[i];
    }
    delete[] arrays;
    delete[] array_sizes;
    delete[] used_indices;
}
