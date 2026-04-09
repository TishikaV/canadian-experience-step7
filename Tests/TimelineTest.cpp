/**
 * @file TimelineTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"

#include <AnimChannelAngle.h>
#include <Timeline.h>

TEST(TimelineTest, NumFrames)
{
    Timeline timeline;

    ASSERT_EQ(300, timeline.GetNumFrames());
    timeline.SetNumFrames(456);
    ASSERT_EQ(456, timeline.GetNumFrames());
}

TEST(TimelineTest, FrameRate)
{
    Timeline timeline;

    ASSERT_EQ(30, timeline.GetFrameRate());
    timeline.SetFrameRate(42);
    ASSERT_EQ(42, timeline.GetFrameRate());
}

TEST(TimelineTest, CurrentTime)
{
    Timeline timeline;

    ASSERT_NEAR(0.0, timeline.GetCurrentTime(), 0.00001);
    timeline.SetCurrentTime(1.234);
    ASSERT_NEAR(1.234, timeline.GetCurrentTime(), 0.00001);
}

TEST(TimelineTest, GetDuration)
{
    Timeline timeline;

    ASSERT_NEAR(10, timeline.GetDuration(), 0.0001);

    timeline.SetFrameRate(375);
    ASSERT_NEAR(300.0 / 375.0, timeline.GetDuration(), 0.0001);

    timeline.SetNumFrames(789);
    ASSERT_NEAR(789.0 / 375.0, timeline.GetDuration(), 0.0001);
}

TEST(TimelineTest, GetCurrentFrame)
{
    Timeline timeline;

    ASSERT_EQ(0, timeline.GetCurrentFrame());

    timeline.SetCurrentTime(9.27);
    ASSERT_EQ(278, timeline.GetCurrentFrame());
}

TEST(TimelineTest, Add)
{
    Timeline timeline;
    AnimChannelAngle channel;

    timeline.AddChannel(&channel);
    ASSERT_EQ(&timeline, channel.GetTimeline());
}
