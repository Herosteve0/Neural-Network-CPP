#include "../../../include/network_formats/layers/BaseLayer.hpp"

namespace NeuralNetwork::Format::Layers {
    int BaseLayer::size() const {
        return neuron_count;
    }
}
