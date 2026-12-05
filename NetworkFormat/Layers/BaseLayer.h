#ifndef NEURAL_NETWORK_C_BASELAYER_H
#define NEURAL_NETWORK_C_BASELAYER_H

#include "../../Backend/Backend.h"
#include "../../Data/Random.h"
#include "../../Data/Tensors/Tensor.h"

namespace NeuralNetwork::Format::Layers {

    using namespace NeuralNetwork::Data::Tensors;

    class BaseLayer {
    protected:
        int neuron_count;
        BackendCore::Backend backend;
        ~BaseLayer() = default;

        static Tensor<float> createDefaultBias(int size, BackendCore::Backend backend);
        static Tensor<float> createDefaultWeights(int size, BackendCore::Backend backend, Data::Random random);
    public:
        BaseLayer(const int size, const BackendCore::Backend backend) : neuron_count(size), backend(backend) {};

        int size() const;

        virtual void Forward(Tensor<float> input, Tensor<float> valuesOut, Tensor<float> activationOut);

        virtual void Backward(Tensor<float> values, Tensor<float> delta, Tensor<float> deltaOut);

        virtual void BackPropagation(Tensor<float> delta, Tensor<float> activations, Tensor<float> weightDelta, Tensor<float> biasDelta);

        virtual void Adjust(Tensor<float> weightDelta, Tensor<float> biasDelta, float scale);
    };
}

#endif