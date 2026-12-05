#ifndef NEURAL_NETWORK_C_RANDOM_H
#define NEURAL_NETWORK_C_RANDOM_H

#include <chrono>
#include <random>

namespace NeuralNetwork::Data {
    class Random {
        std::mt19937 generator;
    public:
        Random();
        explicit Random(unsigned int seed);

        /**
         * @return a random float from 0 to 1 exclusive.
         */
        float Next();

        /**
         * @return a random double from 0 to 1 exclusive.
         */
        double NextDouble();

        /**
         * @param range the exclusive range of values.
         * @return a random integer from 0 to the given range.
         */
        int NextInt(int range);

        /**
         * @param min the minimum inclusive limit.
         * @param max the maximum exclusive limit.
         * @return a random integer from min to max.
         */
        int NextInt(int min, int max);
    };
}

#endif
