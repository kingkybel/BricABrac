add_executable(run_tests
    run_tests.cc
    anyutil_tests.cc
    bit_converter_tests.cc
    csvutil_tests.cc
    dateutil_tests.cc
    heap_tests.cc
    instance_pool_tests.cc
    limited_int_tests.cc
    logval_tests.cc
    matrix_tests.cc
    primes_tests.cc
    tinytea_tests.cc
)

target_link_libraries(run_tests
    gtest
    gtest_main
    gmp
    dkanyutil
    dkcsvutil
    dkdateutil
    dkfloatingpoint
    dkprimes
)
add_test(NAME run_tests COMMAND run_tests)
include(Dart)
