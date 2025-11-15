cmake_minimum_required(VERSION 3.16)

# Falls im Top-Level noch nicht geschehen:
if(NOT CMAKE_CUDA_COMPILER)
    enable_language(CUDA)
endif()

find_package(CUDAToolkit REQUIRED)

set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)

# ---------------------------------------------------------
# Architekturflags für CMake 3.16 (ohne CUDA_ARCHITECTURES)
# ---------------------------------------------------------
# Default: Blackwell (sm_100) + PTX (compute_100).
# Kann im CMake-GUI / Commandline überschrieben werden.
set(ASXP_CUDA_ARCH_FLAGS
    "-gencode=arch=compute_120,code=sm_120"
    "-gencode=arch=compute_120,code=compute_120"
    CACHE STRING "NVCC -gencode Flags für CUDA (z.B. compute_90/sm_90 etc.)"
)

# Flags setzen (CMake 3.16 kennt noch keine CUDA_ARCHITECTURES)
foreach(flag ${ASXP_CUDA_ARCH_FLAGS})
    set(CMAKE_CUDA_FLAGS "${CMAKE_CUDA_FLAGS} ${flag}")
endforeach()

# Rekursion / Device-Funktionen: relocatable device code
set(CMAKE_CUDA_FLAGS "${CMAKE_CUDA_FLAGS} -rdc=true")

set(CUDA_SRC
    pimage.cu
    # weitere .cu Dateien hier ergänzen
)

add_library(asxp_cuda STATIC ${CUDA_SRC})

target_include_directories(asxp_cuda
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE
        ${CUDAToolkit_INCLUDE_DIRS}
)

# Separable Compilation (entspricht -rdc=true target-spezifisch)
set_target_properties(asxp_cuda PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
)

# NVCC-spezifische Compile-Optionen
target_compile_options(asxp_cuda
    PRIVATE
        $<$<COMPILE_LANGUAGE:CUDA>:--expt-relaxed-constexpr --expt-extended-lambda -lineinfo>
        $<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:CUDA>>:--use_fast_math>
        # Für Debug:
        # $<$<AND:$<CONFIG:Debug>,$<COMPILE_LANGUAGE:CUDA>>:-G>
)

# Gemeinsame Definition
target_compile_definitions(asxp_cuda PUBLIC USE_CUDA=1)

# Host-C++ Features
target_compile_features(asxp_cuda PRIVATE cxx_std_17)

# CUDA-Libs: Runtime + Driver
target_link_libraries(asxp_cuda
    PUBLIC
        CUDA::cudart      # Runtime-API (cudaMalloc, cudaMemcpy, ...)
        CUDA::cuda_driver # Driver-API (falls du irgendwo cu* verwendest)
)
