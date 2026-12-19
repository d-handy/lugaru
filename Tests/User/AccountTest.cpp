#include "User/Account.hpp"

#include <gtest/gtest.h>

#include <string>

namespace
{

// Account keeps its accounts in static members, so every test leaves none behind
class AccountTest : public testing::Test
{
protected:
    void TearDown() override
    {
        while (Account::getNbAccounts() > 0) {
            Account::setActive(0);
            Account::destroyActive();
        }
    }
};

std::string stderrOfSetActive(int i)
{
    testing::internal::CaptureStderr();
    Account::setActive(i);
    return testing::internal::GetCapturedStderr();
}

// The accounts file stores -1 when no account is active
TEST_F(AccountTest, NoAccountIsNotAnError)
{
    EXPECT_EQ(stderrOfSetActive(-1), "");
    EXPECT_FALSE(Account::hasActive());
}

TEST_F(AccountTest, DeselectsActiveAccount)
{
    Account::add("rabbit");
    ASSERT_TRUE(Account::hasActive());
    EXPECT_EQ(stderrOfSetActive(-1), "");
    EXPECT_FALSE(Account::hasActive());
}

TEST_F(AccountTest, ReportsMissingAccount)
{
    Account::add("rabbit");
    EXPECT_NE(stderrOfSetActive(1), "");
    EXPECT_FALSE(Account::hasActive());
    EXPECT_NE(stderrOfSetActive(-2), "");
}

TEST_F(AccountTest, ActivatesExistingAccount)
{
    Account::add("rabbit");
    Account::add("wolf");
    EXPECT_EQ(stderrOfSetActive(0), "");
    ASSERT_TRUE(Account::hasActive());
    EXPECT_EQ(Account::active().getName(), "rabbit");
}

} // namespace
