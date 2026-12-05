#ifndef NEURAL_NETWORK_C_HIDDENLAYER_H
#define NEURAL_NETWORK_C_HIDDENLAYER_H

#include "BaseLayer.h"
#include "../../Data/Random.h"

namespace NeuralNetwork::Format::Layers {
    class HiddenLayer : public BaseLayer {
        BaseLayer* next_layer;

        Tensor<float> weights;
        Tensor<float> bias;

    public:
        virtual ~HiddenLayer();

        HiddenLayer(int size, BackendCore::Backend backend, int previousLength, BaseLayer* nextLayer, Data::Random random);
    };
}

#endif
