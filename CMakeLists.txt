cmake_minimum_required(VERSION 4.3)
project("Neural Network C++")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Neural_Network+C++
        main.cpp

        src/backend/CpuBackend.cpp

        src/data/tensors/Tensor.tpp
        src/data/tensors/CpuTensor.tpp
        src/data/MnistDataset.cpp
        src/data/DataStructs.cpp
        src/data/DataStructs.tpp
        src/data/Random.cpp

        src/network_formats/layers/BaseLayer.cpp
        src/network_formats/networks/Network.cpp

        src/system/NetworkStorer.cpp
)

target_include_directories(
        Neural_Network+C++ PRIVATE

        ${CMAKE_SOURCE_DIR}/include
)