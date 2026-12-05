#include "MnistDataset.h"

#include <filesystem>
#include <iostream>

#include "../System/NetworkStorer.h"


namespace NeuralNetwork::Data {
    MnistDatasetReader::MnistDatasetReader(const std::string &filePath) {
        stream = std::ifstream(filePath, std::ios::in | std::ios::binary);

        if (!stream)
            throw std::runtime_error("Failed to open file in: " + filePath);
    }
    MnistDatasetReader::~MnistDatasetReader() {
        stream.close();
    }

    bool MnistDatasetReader::isOpen() const {
        return stream.is_open();
    }
    void MnistDatasetReader::close() {
        stream.close();
    }

    uint8_t MnistDatasetReader::readByte() {
        uint8_t value;
        stream.read(reinterpret_cast<char*>(&value), sizeof(uint8_t));
        return value;
    }
    int MnistDatasetReader::readInt32() {
        int value = 0;
        for (int i = 0; i < 4; i++) {
            value += readByte() << 8*(3 - i);
        }
        return value;
    }

    const std::string Filepath = System::getFilePath() + "MnistDataset\\";

    std::vector<MnistDataSample> MnistDataset::loadAllTrainingData() {
        MnistDataset dataset = MnistDataset(MNIST_SET_TRAINING);
        return dataset.readBatch(dataset.size);
    }
    std::vector<MnistDataSample> MnistDataset::loadAllTestingData() {
        MnistDataset dataset = MnistDataset(MNIST_SET_TESTING);
        return dataset.readBatch(dataset.size);
    }

    MnistDataset::MnistDataset(MnistSets setType) :
        _imageReader(Filepath + (setType == MNIST_SET_TRAINING ? "train" : "t10k") + "-images.idx3-ubyte"),
        _labelReader(Filepath + (setType == MNIST_SET_TRAINING ? "train" : "t10k") + "-labels.idx1-ubyte") {

        int imageMagicNumber = _imageReader.readInt32();
        if (imageMagicNumber != IMAGE_MAGIC_NUMBER)
            throw std::runtime_error("Wrong image magic number. Expected " + std::to_string(IMAGE_MAGIC_NUMBER) + ", got " + std::to_string(imageMagicNumber));

        int labelMagicNumber = _labelReader.readInt32();
        if (labelMagicNumber != LABEL_MAGIC_NUMBER)
            throw std::runtime_error("Wrong label magic number. Expected " + std::to_string(LABEL_MAGIC_NUMBER) + ", got " + std::to_string(labelMagicNumber));

        int sizeImage = _imageReader.readInt32();
        int sizeLabel = _labelReader.readInt32();

        if (sizeImage != sizeLabel)
            throw std::runtime_error("Mnist Dataset image and label size not matching. Check for file corruption.");

        size = sizeImage;
        index = 0;
        rows = _imageReader.readInt32();
        cols = _imageReader.readInt32();
    }

    MnistDataset::~MnistDataset() {
        _imageReader.close();
        _labelReader.close();
    }

    std::vector<MnistDataSample> MnistDataset::readBatch(const int batchSize) {
        const int rSize = std::min(batchSize, size - index);
        if (rSize <= 0) return {};

        std::vector<MnistDataSample> r(rSize);

        for (int i = 0; i < rSize; i++) {
            std::array<float, 784> values = std::array<float, 784>();
            for (float & value : values) {
                value = static_cast<float>(_imageReader.readByte()) / 255;
            }

            const int label = _labelReader.readByte();

            r[i] = MnistDataSample(values, label);
        }

        index += rSize;
        if (index >= size) {
            _imageReader.close();
            _labelReader.close();
        }

        return r;
    }
}
