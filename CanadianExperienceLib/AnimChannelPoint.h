/**
 * @file AnimChannelPoint.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_ANIMCHANNELPOINT_H
#define CANADIANEXPERIENCE_ANIMCHANNELPOINT_H

#include "AnimChannel.h"

/**
 * Animation channel for wxPoint values.
 */
class AnimChannelPoint : public AnimChannel
{
private:
    /// Current point value
    wxPoint mPoint = wxPoint(0, 0);

protected:
    /**
     * Keyframe for point channels.
     */
    class KeyframePoint : public Keyframe
    {
    private:
        /// Channel this keyframe belongs to
        AnimChannelPoint *mChannel;

        /// Point value
        wxPoint mPoint = wxPoint(0, 0);

    public:
        KeyframePoint(AnimChannelPoint *channel, wxPoint point) :
            Keyframe(channel), mChannel(channel), mPoint(point) {}

        wxPoint GetPoint() const { return mPoint; }

        void UseAs1() override { mChannel->mPointKeyframe1 = this; }
        void UseAs2() override { mChannel->mPointKeyframe2 = this; }
        void UseOnly() override { mChannel->mPoint = mPoint; }
    };

private:
    /// First point keyframe
    KeyframePoint *mPointKeyframe1 = nullptr;

    /// Second point keyframe
    KeyframePoint *mPointKeyframe2 = nullptr;

    void Tween(double t) override;

public:
    AnimChannelPoint() = default;
    ~AnimChannelPoint() override = default;

    AnimChannelPoint(const AnimChannelPoint &) = delete;
    void operator=(const AnimChannelPoint &) = delete;

    wxPoint GetPoint() const { return mPoint; }
    void SetKeyframe(wxPoint point);
};

#endif //CANADIANEXPERIENCE_ANIMCHANNELPOINT_H
