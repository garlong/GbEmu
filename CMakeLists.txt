cmake_minimum_required(VERSION 3.23)
project(DmgEmu CXX)

add_executable(DmgEmu)
target_compile_features(DmgEmu PRIVATE cxx_std_23)
target_sources(DmgEmu
    PRIVATE
        src/main.cpp src/Console.cpp src/Timer.cpp
        src/Cpu/Common.cpp src/Cpu/Cpu.cpp src/Cpu/Decoder.cpp src/Cpu/Executor.cpp
        src/Memory/Bus.cpp src/Memory/Cartridge.cpp

    PUBLIC
        FILE_SET HEADERS
        FILES
            src/Console.hpp src/Timer.hpp
            src/Cpu/Common.hpp src/Cpu/Cpu.hpp src/Cpu/Decoder.hpp src/Cpu/Executor.hpp
            src/Memory/Bus.hpp src/Memory/Cartridge.hpp src/Memory/Mmu.hpp
)