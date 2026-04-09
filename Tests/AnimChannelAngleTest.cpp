/**
 * @file AnimChannelAngleTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"

#include <AnimChannelAngle.h>

TEST(AnimChannelAngleTest, Name)
{
    AnimChannelAngle channel;

    channel.SetName(L"Harold:Head Top");
    ASSERT_EQ(std::wstring(L"Harold:Head Top"), channel.GetName());
}
