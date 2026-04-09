/**
 * @file AnimChannelAngle.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_ANIMCHANNELANGLE_H
#define CANADIANEXPERIENCE_ANIMCHANNELANGLE_H

#include "AnimChannel.h"

/**
 * Animation channel for angles.
 */
class AnimChannelAngle : public AnimChannel
{
private:
    /// Current angle
    double mAngle = 0;

protected:
    /**
     * Keyframe for angle channels.
     */
    class KeyframeAngle : public Keyframe
    {
    private:
        /// Channel this keyframe belongs to
        AnimChannelAngle *mChannel;

        /// Angle value
        double mAngle = 0;

    public:
        KeyframeAngle(AnimChannelAngle *channel, double angle) :
            Keyframe(channel), mChannel(channel), mAngle(angle) {}

        double GetAngle() const { return mAngle; }

        void UseAs1() override { mChannel->mAngleKeyframe1 = this; }
        void UseAs2() override { mChannel->mAngleKeyframe2 = this; }
        void UseOnly() override { mChannel->mAngle = mAngle; }
    };

private:
    /// The first angle keyframe
    KeyframeAngle *mAngleKeyframe1 = nullptr;

    /// The second angle keyframe
    KeyframeAngle *mAngleKeyframe2 = nullptr;

    void Tween(double t) override;

public:
    AnimChannelAngle() = default;
    ~AnimChannelAngle() override = default;

    AnimChannelAngle(const AnimChannelAngle &) = delete;
    void operator=(const AnimChannelAngle &) = delete;

    double GetAngle() const { return mAngle; }
    void SetKeyframe(double angle);
};

#endif //CANADIANEXPERIENCE_ANIMCHANNELANGLE_H
