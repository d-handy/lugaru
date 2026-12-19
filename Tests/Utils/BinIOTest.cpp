#include "Utils/binio.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <memory>
#include <string>

namespace
{

struct FileCloser
{
    void operator()(FILE* file) const { std::fclose(file); }
};
using File = std::unique_ptr<FILE, FileCloser>;

File fileWithInt(int value)
{
    File file(std::tmpfile());
    if (file) {
        fpackf(file.get(), "Bi", value);
        if (std::fseek(file.get(), 0, SEEK_SET) != 0) {
            file.reset();
        }
    }
    return file;
}

TEST(FAtEnd, EmptyFileIsAtEnd)
{
    File file(std::tmpfile());
    ASSERT_NE(file, nullptr);
    EXPECT_NE(fatend(file.get()), 0);
}

TEST(FAtEnd, FileWithDataIsNotAtEnd)
{
    File file = fileWithInt(42);
    ASSERT_NE(file, nullptr);
    EXPECT_EQ(fatend(file.get()), 0);
}

// Animation files are read on after the check, so it must not consume a byte
TEST(FAtEnd, DoesNotConsumeData)
{
    File file = fileWithInt(0x01020304);
    ASSERT_NE(file, nullptr);
    ASSERT_EQ(fatend(file.get()), 0);
    int value = 0;
    funpackf(file.get(), "Bi", &value);
    EXPECT_EQ(value, 0x01020304);
    EXPECT_NE(fatend(file.get()), 0);
}

// funpackf reports a read error, so fatend must not hide it as the end of the file
TEST(FAtEnd, ReadErrorIsNotAtEnd)
{
    const std::string path = ::testing::TempDir() + "fatend_write_only";
    File file(std::fopen(path.c_str(), "wb"));
    ASSERT_NE(file, nullptr);
    EXPECT_EQ(fatend(file.get()), 0);
    file.reset();
    std::remove(path.c_str());
}

} // namespace
