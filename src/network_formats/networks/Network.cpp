#include "../../../include/network_formats/networks/Network.hpp"

namespace NeuralNetwork::Format {

    BackendCore::Backend* Network::getBackend() const {
        return backend;
    }

    int Network::size() const {
        return layers.size();
    }

    std::vector<int> Network::layerSizes() const {
        std::vector<int> r = std::vector<int>(layers.size());
        for (int i = 0; i < r.size(); ++i) {
            r[i] = layers[i]->size();
        }
        return r;
    }

    // --------------------------------------------

    Network* NetworkInstance::getNetwork() const {
        return network;
    }

    float NetworkInstance::getAccary() const {
        return accuracy;
    }
}
