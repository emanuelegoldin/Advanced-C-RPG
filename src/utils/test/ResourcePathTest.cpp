#define CATCH_CONFIG_MAIN

#include <filesystem>

#include <catch2/catch_test_macros.hpp>

#include <ResourcePath.h>

TEST_CASE("ResourcePath: Create empty", "[ResourcePath]") {
    const std::filesystem::path empty_path;
    ResourcePath path(empty_path);

    const std::filesystem::path expected_path = ResourcePath::default_resource_prefix / empty_path;
    REQUIRE(path.path() == expected_path);
}

TEST_CASE("ResourcePath: Create prefixed", "[ResourcePath]") {
    const std::filesystem::path foo = "foo";
    const std::filesystem::path test = "test.txt";
    ResourcePath path(test, foo);
    
    const std::filesystem::path expected_path = foo / test;
    REQUIRE(path.path() == expected_path);
}

TEST_CASE("ResourcePath: Const access is possible", "[ResourcePath]") {
    const ResourcePath const_path("test.txt");
    const std::filesystem::path expected_path = ResourcePath::default_resource_prefix / "test.txt";
    REQUIRE(const_path.path() == expected_path);
}

TEST_CASE("ResourcePath: Modification is possible", "[ResourcePath]") {
    const std::filesystem::path foo = "foo";
    const std::filesystem::path bar = "bar";
    const std::filesystem::path test = "test.txt";

    ResourcePath path(bar, foo);
    path.path() = path.path() / test;

    const std::filesystem::path expected_path = foo / bar / test;
    REQUIRE(path.path() == expected_path);
}
