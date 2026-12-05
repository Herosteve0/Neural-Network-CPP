#ifndef NEURAL_NETWORK_C_CPUBACKEND_H
#define NEURAL_NETWORK_C_CPUBACKEND_H

#include "Backend.hpp"

namespace NeuralNetwork::BackendCore {
    class CpuBackend : public Backend {
    public:
        ~CpuBackend() override;

        Tensor<float> createTensor(float value, std::initializer_list<int> shape) override;
        Tensor<float> createTensor(std::vector<float> value, std::initializer_list<int> shape) override;
    };
}

#endif
