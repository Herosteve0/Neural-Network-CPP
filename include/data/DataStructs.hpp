#ifndef NEURAL_NETWORK_C_DATASTRUCTS_H
#define NEURAL_NETWORK_C_DATASTRUCTS_H

#include <span>
#include "Random.hpp"

namespace NeuralNetwork::Data {
    template <typename TSelf, typename TItem>
    class BatchBase {
        std::span<TItem> _data;
    protected:
        [[nodiscard]] virtual TSelf CreateBatch(std::span<TItem> data) const = 0;
    public:
        virtual ~BatchBase() = default;

        explicit BatchBase(std::span<TItem> data);

        /**
         * Returns the size of the batch.
         */
        [[nodiscard]] int GetSize() const;

        TItem operator[](int index) {
            return _data[index];
        }

        /**
         * Copies a slice of the batch to a new one.
         * @param index offset in the span.
         * @param length length to copy from offset.
         * @return a data batch that contains the subset of the elements.
         */
        TSelf GetSmallBatch(int index, int length) const;

        /**
         * Shuffles the elements around.
         */
        void Shuffle(Random random);
    };

    struct MnistDataSample {
        std::vector<float> Values;
        int Label;

        MnistDataSample() = default;
        MnistDataSample(const std::vector<float> &values, const int label) : Values(values), Label(label) {}
    };

    class DataBatch final : public BatchBase<DataBatch, MnistDataSample> {
    protected:
        [[nodiscard]] DataBatch CreateBatch(std::span<MnistDataSample> data) const override;
    public:
        explicit DataBatch(std::span<MnistDataSample> data);

        explicit DataBatch(MnistDataSample data);
    };

    struct MnistDataGuess {
        MnistDataSample Data;
        int Prediction{};

        MnistDataGuess() = default;
        MnistDataGuess(const MnistDataSample &data, const int prediction) : Data(data), Prediction(prediction) {};
    };

    class GuessBatch final : public BatchBase<GuessBatch, MnistDataGuess> {
    protected:
        [[nodiscard]] GuessBatch CreateBatch(std::span<MnistDataGuess> data) const override;
    public:
        explicit GuessBatch(std::span<MnistDataGuess> data);
        explicit GuessBatch(MnistDataGuess data);
    };
}

#include "../../src/data/DataStructs.tpp"

#endif