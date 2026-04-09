/**
 * @file Timeline.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "Timeline.h"
#include "AnimChannel.h"

/**
 * Constructor
 */
Timeline::Timeline()
{
}

/**
 * Sets the current time
 *
 * Ensures all of the channels are
 * valid for that point in time.
 * @param currentTime The new time to set
 */
void Timeline::SetCurrentTime(double currentTime)
{
    mCurrentTime = currentTime;
    for (auto channel : mChannels)
    {
        channel->SetFrame(GetCurrentFrame());
    }
}

/**
 * Add a channel to the timeline.
 * @param channel Channel to add
 */
void Timeline::AddChannel(AnimChannel *channel)
{
    mChannels.push_back(channel);
    channel->SetTimeline(this);
}
