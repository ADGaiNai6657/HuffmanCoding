cmake_minimum_required(VERSION 4.2)
project(HuffmanCoding)

set(CMAKE_CXX_STANDARD 20)

add_executable(HuffmanCoding
    main.cpp
    encoder/Encoder.cpp
    decoder/Decoder.cpp
)
target_include_directories(HuffmanCoding PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(HuffmanCoding PRIVATE
    HUFFMAN_DATASET="${CMAKE_CURRENT_SOURCE_DIR}/Dataset/Pride and Prejudice.txt"
)
