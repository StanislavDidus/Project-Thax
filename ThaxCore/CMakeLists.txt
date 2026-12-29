cmake_minimum_required(VERSION 4.2)

project(ThaxCore)

set(CMAKE_CXX_STANDARD 23)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Don't build shared libraries." FORCE)

add_subdirectory(externals)

set(HEADER_FILES
        src/CPU/CPU.hpp
        src/MemoryBus/Bus.hpp
        include/DMG/DMG.hpp
        include/DMG/Utils/Logger.hpp
        src/CPU/ControlUnit.hpp
        src/Utils/Math.hpp
        src/CPU/Registers/ByteRegister.hpp
        src/CPU/Registers/ByteRegisterPair.hpp
        src/CPU/Registers/TwoByteRegister.hpp
        src/CPU/Registers/ATwoByteRegister.hpp
        src/CPU/Registers/FlagRegister.hpp
        src/CPU/Registers/AByteRegister.hpp
        src/CPU/Registers/Address.hpp
        include/DMG/Info.hpp
        src/Miscellaneous/Timer.hpp
        src/Miscellaneous/Cartridge.hpp
        src/InternalGlobals.hpp
        src/MemoryBus/StandardBus.hpp
        src/MemoryBus/TestBus.hpp
        src/Miscellaneous/InterruptController.hpp
        src/Miscellaneous/SerialPort.hpp
        src/Miscellaneous/Joypad.hpp
        src/PPU/PPU.hpp
        src/PPU/Tile.hpp
        src/PPU/Tilemap.hpp
        src/PPU/Object.hpp
        src/PPU/PixelFetcher.hpp
        src/PPU/Registers/LCDCRegister.hpp
        include/DMG/ExternalGlobals.hpp
        src/PPU/Registers/STATRegister.hpp
        src/PPU/FIFO.hpp
        src/Precompiled.hpp
        src/PPU/Registers/PaletteRegister.hpp
        src/Miscellaneous/DMAController.hpp
        src/Miscellaneous/MBC/MBC.hpp
        src/Miscellaneous/MBC/MBC1.hpp
        src/Miscellaneous/MBC/NOMBC.hpp
        src/Miscellaneous/MBC/MBC2.hpp
        src/Utils/Byte.hpp
        src/Miscellaneous/MBC/MBC3.hpp
        src/Miscellaneous/MBC/MBC5.hpp
        include/DMG/Input.hpp
        src/StateLoader/StateLoader.hpp
        src/StateLoader/IOHelpers.hpp
        include/DMG/Utils/ConsoleSink.hpp
        include/DMG/Utils/DMGError.hpp
        include/DMG/Utils/Paths.hpp
        src/APU/APU.hpp
        include/DMG/Utils/Mixer.hpp
        src/APU/Channel.hpp
        src/APU/PulseChannel.hpp
        src/APU/WaveChannel.hpp
        src/APU/NoiseChannel.hpp
)

set(SOURCE_FILES
        src/Utils/Logger.cpp
        src/CPU/ControlUnit.cpp
        src/DMG.cpp
        src/CPU/CPU.cpp
        src/Miscellaneous/Timer.cpp
        src/Miscellaneous/Joypad.cpp
        src/Miscellaneous/InterruptController.cpp
        src/CPU/OpcodesImpl.cpp
        src/CPU/CBOpcodesImpl.cpp
        src/PPU/PPU.cpp
        src/PPU/Object.cpp
        src/PPU/Registers/LCDCRegister.cpp
        src/PPU/Registers/STATRegister.cpp
        src/PPU/FIFO.cpp
        src/PPU/PixelFetcher.cpp
        src/Precompiled.hpp
        src/PPU/Registers/PaletteRegister.cpp
        src/Miscellaneous/DMAController.cpp
        src/Miscellaneous/Cartridge.cpp
        src/Miscellaneous/MBC/MBC1.cpp
        src/Miscellaneous/MBC/NOMBC.cpp
        src/Miscellaneous/MBC/MBC.cpp
        src/Miscellaneous/MBC/MBC2.cpp
        src/Miscellaneous/MBC/MBC3.cpp
        src/Miscellaneous/MBC/MBC5.cpp
        src/MemoryBus/StandardBus.cpp
        src/MemoryBus/TestBus.cpp
        src/StateLoader/StateLoader.cpp
        src/Miscellaneous/SerialPort.cpp
        src/StateLoader/SaveState.cpp
        src/StateLoader/LoadState.cpp
        src/Utils/ConsoleSink.cpp
        src/Utils/Paths.cpp
        src/APU/APU.cpp
        src/APU/PulseChannel.cpp
        src/APU/WaveChannel.cpp
        src/APU/NoiseChannel.cpp
)

set(ALL_FILES
        ${HEADER_FILES}
        ${SOURCE_FILES}
)

add_library(ThaxCore ${ALL_FILES})

target_include_directories(ThaxCore
        PRIVATE src/
        PUBLIC include/
)

target_precompile_headers(ThaxCore
    PRIVATE src/Precompiled.hpp
)

target_link_libraries(ThaxCore PUBLIC spdlog::spdlog)