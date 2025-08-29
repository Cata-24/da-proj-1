cmake_minimum_required(VERSION 3.30)
project(da_proj1)

set(CMAKE_CXX_STANDARD 20)

add_executable(da_proj1 main.cpp
        Model/graph.h
        Model/graph.cpp
        Model/vertex.h
        Model/edge.h
        startup.h
        View/interface.h
        Model/MutablePriorityQueue.h
        functions.h
        Model/structs.h
        View/filesIO.h
)
