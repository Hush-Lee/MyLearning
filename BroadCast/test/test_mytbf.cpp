#include <gtest/gtest.h>

#include "../lib/mytbf.hpp"

#include <ctime>

TEST(MytbfTest, InitAndDestroy) {
	mytbf_t *tbf = mytbf_init(10, 100);
	ASSERT_NE(tbf, nullptr);
	EXPECT_EQ(mytbf_destroy(tbf), 0);
}

TEST(MytbfTest, FetchReturnsAvailableTokens) {
	mytbf_t *tbf = mytbf_init(10, 10);
	ASSERT_NE(tbf, nullptr);

	/* 等待令牌桶累积出令牌 */
	time_t start = time(nullptr);
	int got = 0;
	while (time(nullptr) - start <= 3) {
		got = mytbf_fetchtoken(tbf, 1);
		if (got > 0) {
			break;
		}
	}

	/* 修复后的 fetchtoken 应返回实际取到的数量, 而非恒为 0 */
	EXPECT_GT(got, 0);

	mytbf_destroy(tbf);
}

TEST(MytbfTest, ReturnTokenCapsAtBurst) {
	mytbf_t *tbf = mytbf_init(1, 10);
	ASSERT_NE(tbf, nullptr);

	/* 归还令牌不应超过 burst 上限 */
	EXPECT_EQ(mytbf_returntoken(tbf, 1000), 0);
	EXPECT_EQ(mytbf_returntoken(tbf, 1000), 0);

	mytbf_destroy(tbf);
}

TEST(MytbfTest, RejectsInvalidSize) {
	mytbf_t *tbf = mytbf_init(1, 10);
	ASSERT_NE(tbf, nullptr);

	EXPECT_LT(mytbf_fetchtoken(tbf, 0), 0);
	EXPECT_LT(mytbf_fetchtoken(tbf, -1), 0);
	EXPECT_LT(mytbf_returntoken(tbf, 0), 0);

	mytbf_destroy(tbf);
}
