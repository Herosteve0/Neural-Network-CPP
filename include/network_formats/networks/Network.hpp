#ifndef NEURAL_NETWORK_C_NETWORK_H
#define NEURAL_NETWORK_C_NETWORK_H

#include <vector>

#include "../../backend/Backend.hpp"
#include "../../data/Random.hpp"
#include "../layers/BaseLayer.hpp"

namespace NeuralNetwork::Format {
    class Network {
        std::vector<Layers::BaseLayer*> layers;
        BackendCore::Backend* backend;
    public:
        Network(std::vector<int> layers, BackendCore::Backend* backend, Data::Random* random) : backend(backend) {}
        Network(std::vector<int> layers, BackendCore::Backend* backend) : backend(backend) {}

        BackendCore::Backend* getBackend() const;

        int size() const;
        std::vector<int> layerSizes() const;
    };

    class NetworkInstance {
        Network* network;
        float accuracy;
    public:
        NetworkInstance(Network& network, const float accuracy) : network(&network), accuracy(accuracy) {}

        Network* getNetwork() const;
        float getAccary() const;
    };
}

#endif
