#ifndef NEURAL_NETWORK_C_CPUBACKEND_H
#define NEURAL_NETWORK_C_CPUBACKEND_H

#include "Backend.h"

namespace NeuralNetwork::BackendCore {
    class CpuBackend : public Backend {
    public:
        template<typename T>
        Tensor<T> createTensor(T value, std::initializer_list<int> shape);

    };
}

#endif
