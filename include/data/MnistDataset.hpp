#ifndef NEURAL_NETWORK_C_MNISTDATASET_H
#define NEURAL_NETWORK_C_MNISTDATASET_H

#include <fstream>
#include <string>
#include <vector>
#include "DataStructs.hpp"

namespace NeuralNetwork::Data {
    class MnistDatasetReader {
        std::ifstream stream;
    public:
        /**
         * A reader for the Mnist Dataset files.
         * @param filePath the origin of the file.
         */
        explicit MnistDatasetReader(const std::string& filePath);
        ~MnistDatasetReader();

        /**
         * Returns whether the file is open.
         */
        bool isOpen() const;

        /**
         * Closes the stream.
         */
        void close();

        /**
         * Reads a single byte.
         */
        uint8_t readByte();

        /**
         * Reads an integer in Big Endian form.
         */
        int32_t readInt32();
    };

    enum MnistSets {
        MNIST_SET_TRAINING, MNIST_SET_TESTING
    };

    /**
     * Allows partial reading of the Mnist Dataset.
     */
    class MnistDataset {
        MnistDatasetReader _imageReader;
        MnistDatasetReader _labelReader;

        int size;
        int index;
        int rows, cols;

        const int IMAGE_MAGIC_NUMBER = 2051;
        const int LABEL_MAGIC_NUMBER = 2049;
    public:
        explicit MnistDataset(MnistSets setType, const std::string& filePath);
        ~MnistDataset();

        /**
         * Returns the whole training data in a vector.
         */
        static std::vector<MnistDataSample> loadAllTrainingData(const std::string& filePath);

        /**
         * Returns the whole testing data in a vector.
         */
        static std::vector<MnistDataSample> loadAllTestingData(const std::string& filePath);

        std::vector<MnistDataSample> readBatch(int batchSize);
    };
}

#endif