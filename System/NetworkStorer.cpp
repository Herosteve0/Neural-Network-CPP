#include "NetworkStorer.h"

#include <filesystem>
#include <fstream>
#include "../Backend/Backend.h"

namespace NeuralNetwork::System {

    static std::string getFilePath() {
        std::string filepath = std::filesystem::current_path().string();
        const std::string suffix = "cmake-build-debug";

        if (filepath.ends_with(suffix)) {
            filepath.erase(filepath.length() - suffix.length());
        }

        return filepath;
    }
    const std::string Filepath = getFilePath();

    BinaryNetworkReader::BinaryNetworkReader(const std::string &filepath) : stream(Filepath + filepath){}
    BinaryNetworkReader::~BinaryNetworkReader() {
        close();
    }

    template<typename T>
    T BinaryNetworkReader::readValue() {
        T value;
        stream.read(reinterpret_cast<char*>(&value), sizeof(T));
        return value;
    }

    int BinaryNetworkReader::readInteger() {
        return readValue<int>();
    }
    float BinaryNetworkReader::readSingle() {
        return readValue<float>();
    }
    std::string BinaryNetworkReader::readString() {
        const uint8_t length = readValue<uint8_t>();
        std::string value;
        value.resize(length);
        stream.read(&value[0], length);
        return value;
    }

    void BinaryNetworkReader::close() {
        stream.close();
    }


    NetworkStorer::NetworkStorer(const std::string &filepath) {
        this->filepath = std::filesystem::current_path().append(filepath).string();
    }


    NetworkInstance NetworkStorer::Load(Backend backend) {
    }

    /**
     * Reads the accuracy from the loaded file.
     * @returns a float between 0 and 1 inclusive, representing the accuracy%. If file is invalid, returns 0.
     */
    float NetworkStorer::LoadAccuracy() const {
        if (!exists(std::filesystem::path(filepath))) return 0;

        BinaryNetworkReader reader(filepath);

        const std::string header = reader.readString();
        if (header != NETWORK_FILE_HEADER) return 0;

        const float accuracy = reader.readSingle();

        reader.close();
        return accuracy;
    }
}
