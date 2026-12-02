cmake_minimum_required(VERSION 3.16)
project(CacheSimulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(CacheSimulator
    src/main.cpp
    src/CacheEntry.cpp
    src/BackingStore.cpp
    src/LRU.cpp
    src/LFU.cpp
    src/FIFO.cpp
    src/CacheStatistics.cpp
    src/PolicyFactory.cpp
    src/Cache.cpp
)

target_include_directories(CacheSimulator PRIVATE include)
