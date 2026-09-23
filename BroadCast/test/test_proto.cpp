#include <gtest/gtest.h>

#include "../include/proto.hpp"

TEST(ProtoTest, ChnidBoundaries) {
	EXPECT_EQ(LISTCHNID, 0);
	EXPECT_EQ(MINCHNID, 1);
	EXPECT_EQ(MAXCHNID, CHNNR);
}

TEST(ProtoTest, StructSizes) {
	/* chnid_t 是 uint8_t, 报文首字节必须是频道号 */
	EXPECT_EQ(sizeof(chnid_t), 1u);
	EXPECT_GE(sizeof(struct msg_channel_st), 2u);
	EXPECT_EQ(maxData(), MSG_CHANNEL_MAX - sizeof(chnid_t));
}

TEST(ProtoTest, MaxDataFitsChannelBuffer) {
	/* 频道号 + 数据不得超过 UDP 报文上限 */
	EXPECT_LE(sizeof(chnid_t) + static_cast<size_t>(maxData()),
	          MSG_CHANNEL_MAX);
}
