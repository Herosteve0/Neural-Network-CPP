#ifndef NEURAL_NETWORK_C_FILESTORER_H
#define NEURAL_NETWORK_C_FILESTORER_H

#include <fstream>
#include <string>
#include "../Backend/Backend.h"
#include "../NetworkFormat/Network.h"

using NeuralNetwork::BackendCore::Backend;
using NeuralNetwork::Format::NetworkInstance;

namespace NeuralNetwork::System {
    static std::string getFilePath();
    static const std::string NETWORK_FILE_HEADER = "NeuralNetworkEduProject";

    class BinaryNetworkReader {
        std::ifstream stream;
    public:
        explicit BinaryNetworkReader(const std::string &filepath);
        ~BinaryNetworkReader();

        template <typename T>
        T readValue();

        int readInteger();
        float readSingle();
        std::string readString();

        void close();
    };

    class NetworkStorer {
        std::string filepath;
    public:
        explicit NetworkStorer(const std::string &filepath);

        void Save(NetworkInstance instance);
        NetworkInstance Load(Backend backend);
        float LoadAccuracy() const;
    };
}

#endif
