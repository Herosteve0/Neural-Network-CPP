#ifndef NEURAL_NETWORK_C_BASELAYER_H
#define NEURAL_NETWORK_C_BASELAYER_H

#include "../../data/tensors/Tensor.hpp"
#include "../../backend/Backend.hpp"

namespace NeuralNetwork::Format::Layers {

    using namespace NeuralNetwork::Data::Tensors;

    class BaseLayer {
    protected:
        int neuron_count;
        BackendCore::Backend* backend;
        ~BaseLayer() = default;
    public:
        BaseLayer(const int size, BackendCore::Backend* backend) : neuron_count(size), backend(backend) {};

        int size() const;

        virtual void Forward(Tensor<float> input, Tensor<float> valuesOut, Tensor<float> activationOut) = 0;

        virtual void Backward(Tensor<float> values, Tensor<float> delta, Tensor<float> deltaOut) = 0;

        virtual void BackPropagation(Tensor<float> delta, Tensor<float> activations, Tensor<float> weightDelta, Tensor<float> biasDelta) = 0;

        virtual void Adjust(Tensor<float> weightDelta, Tensor<float> biasDelta, float scale) = 0;
    };
}

#endif