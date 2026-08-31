cmake_minimum_required(VERSION 3.20)
project(RelayForge VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(RELAYFORGE_ENABLE_SANITIZERS "Enable ASan/UBSan" OFF)
if(RELAYFORGE_ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()
add_library(relayforge
  src/core/crc32.cpp
  src/protocol/frame_codec.cpp
  src/ingress/buffer_pool.cpp
  src/routing/router.cpp
  src/storage/wal_writer.cpp
  src/storage/checkpoint_store.cpp
  src/runtime/worker_pool.cpp
  src/telemetry/metrics.cpp
  src/trace/trace_reader.cpp
  src/service/gateway.cpp
)
target_include_directories(relayforge PUBLIC include)
target_compile_options(relayforge PRIVATE -Wall -Wextra -Wpedantic)
find_package(Threads REQUIRED)
target_link_libraries(relayforge PUBLIC Threads::Threads)

add_executable(relayforge-server apps/relayforge_server.cpp)
target_link_libraries(relayforge-server PRIVATE relayforge)
add_executable(trace-inspect tools/trace_inspect.cpp)
target_link_libraries(trace-inspect PRIVATE relayforge)
add_executable(stress-replay tools/stress_replay.cpp)
target_link_libraries(stress-replay PRIVATE relayforge)
add_executable(benchmark-ingest benchmarks/benchmark_ingest.cpp)
target_link_libraries(benchmark-ingest PRIVATE relayforge)

enable_testing()
function(add_rf_test name src)
  add_executable(${name} ${src})
  target_link_libraries(${name} PRIVATE relayforge)
  add_test(NAME ${name} COMMAND ${name})
endfunction()
add_rf_test(test_protocol tests/unit/test_protocol.cpp)
add_rf_test(test_routing tests/unit/test_routing.cpp)
add_rf_test(test_buffer_pool tests/unit/test_buffer_pool.cpp)
add_rf_test(test_wal tests/unit/test_wal.cpp)
add_rf_test(test_sync_pipeline tests/integration/test_sync_pipeline.cpp)
add_rf_test(stress_buffer_reuse tests/stress/stress_buffer_reuse.cpp)
set_tests_properties(stress_buffer_reuse PROPERTIES LABELS "stress;rca")
