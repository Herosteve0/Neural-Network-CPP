#include "BaseLayer.h"

namespace NeuralNetwork::Format::Layers {
    static float WeightScaler(const int previous_size) {
        return sqrt(6 / previous_size);
    }

    Tensor<float> BaseLayer::createDefaultBias(const int size, BackendCore::Backend backend) {
        return backend.createTensor<float>(0, {size});
    }

    Tensor<float> BaseLayer::createDefaultWeights(const int size, BackendCore::Backend backend, const int previous_size, Data::Random random) {
        const float value = WeightScaler(previous_size);

        int total_size = size * previous_size;

        std::vector<float> data(total_size);
        for (int i = 0; i < total_size; i++) {
            data[i] = value * (2 * random.Next() - 1);
        }

        return backend.createTensor<float>(0, (size, previous_size));
    }

    int BaseLayer::size() const {
        return neuron_count;
    }
}