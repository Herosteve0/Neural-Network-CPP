#ifndef NEURAL_NETWORK_C_BACKEND_H
#define NEURAL_NETWORK_C_BACKEND_H

#include <initializer_list>
#include "../data/tensors/Tensor.hpp"

namespace NeuralNetwork::BackendCore {
    class Backend {
    public:
        virtual ~Backend() = default;

        virtual Tensor<float> createTensor(float value, std::initializer_list<int> shape) = 0;
        virtual Tensor<float> createTensor(std::vector<float> value, std::initializer_list<int> shape) = 0;
    };
}

#endif
