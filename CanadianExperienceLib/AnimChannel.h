/**
 * @file AnimChannel.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_ANIMCHANNEL_H
#define CANADIANEXPERIENCE_ANIMCHANNEL_H

#include <memory>
#include <string>
#include <vector>

class Timeline;

/**
 * Base class for animation channels
 *
 * This class provides basic functionality and a polymorphic
 * representation for animation channels.
 */
class AnimChannel
{
protected:
    class Keyframe;

private:
    /// Name of the channel
    std::wstring mName;

    /// All keyframes for this channel
    std::vector<std::shared_ptr<Keyframe>> mKeyframes;

    /// Current keyframe before or at current frame
    int mKeyframe1 = -1;

    /// Current keyframe after current frame
    int mKeyframe2 = -1;

    /// The timeline object
    Timeline *mTimeline = nullptr;

protected:
    /// Default constructor
    AnimChannel() { }

    /// Class that represents a keyframe
    class Keyframe
    {
    private:
        /// Channel this keyframe belongs to
        AnimChannel *mChannel;

        /// Frame for the keyframe
        int mFrame = 0;

    public:
        explicit Keyframe(AnimChannel *channel) : mChannel(channel) {}
        virtual ~Keyframe() = default;

        int GetFrame() const { return mFrame; }
        void SetFrame(int frame) { mFrame = frame; }

        virtual void UseAs1() = 0;
        virtual void UseAs2() = 0;
        virtual void UseOnly() = 0;

    protected:
        AnimChannel *GetChannel() const { return mChannel; }
    };

    void InsertKeyframe(std::shared_ptr<Keyframe> keyframe);
    virtual void Tween(double t) = 0;

public:
    virtual ~AnimChannel() = default;

    AnimChannel(const AnimChannel &) = delete;
    void operator=(const AnimChannel &) = delete;

    std::wstring GetName() const { return mName; }
    void SetName(const std::wstring &name) { mName = name; }

    Timeline *GetTimeline() const { return mTimeline; }
    void SetTimeline(Timeline *timeline) { mTimeline = timeline; }

    bool IsValid();
    void SetFrame(int currFrame);
    void DeleteKeyframe();
};

#endif //CANADIANEXPERIENCE_ANIMCHANNEL_H
