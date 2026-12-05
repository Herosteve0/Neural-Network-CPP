#include "HiddenLayer.h"

namespace NeuralNetwork::Format::Layers {

    HiddenLayer::HiddenLayer(
        const int size, const BackendCore::Backend backend, const int previousLength, BaseLayer* nextLayer, Data::Random random
    ) : BaseLayer(size, backend),
        next_layer(nextLayer),
        bias(createDefaultBias(size, this->backend)),
        weights(this->backend.createTensor<float>(0, {size}))
    {
        next_layer = nextLayer;
    }
}
