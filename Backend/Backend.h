#ifndef NEURAL_NETWORK_C_BACKEND_H
#define NEURAL_NETWORK_C_BACKEND_H

#include <initializer_list>
#include "../Data/Tensors/Tensor.h"

#template <typename T>
concept Unmanaged = std::is_trivial_v<T> && std::is_standard_layout_v<T>;

namespace NeuralNetwork::BackendCore {
    class Backend {
    public:
        template<typename T>
        Tensor<T> createTensor(T value, std::initializer_list<int> shape);

        template<typename T>
        Tensor<T> createTensor(std::vector<T> value, std::initializer_list<int> shape);
    };
}

#endif
