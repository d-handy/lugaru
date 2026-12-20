add_executable(lugaru_tests
    Graphic/DecalTest.cpp
    Graphic/TextTest.cpp
    Math/XYZTest.cpp
    Menu/MenuTest.cpp
    User/AccountTest.cpp
    User/ScreenSizeTest.cpp
    User/SettingsTest.cpp
    Utils/BinIOTest.cpp
    Utils/InputTest.cpp
    Utils/MouseModeTest.cpp
)
target_link_libraries(lugaru_tests PRIVATE lugaru_core GTest::gtest_main)

include(GoogleTest)
# Registers every test of the executable as a separate CTest test
gtest_discover_tests(lugaru_tests)
