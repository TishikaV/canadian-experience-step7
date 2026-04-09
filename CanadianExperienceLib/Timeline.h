/**
 * @file Timeline.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_TIMELINE_H
#define CANADIANEXPERIENCE_TIMELINE_H

#include <vector>

class AnimChannel;

/**
 * This class implements a timeline that manages the animation
 *
 * A timeline consists of animation channels for different parts of our
 * actors, each with keyframes that set the position, orientation, etc
 * at that point in time.
 */
class Timeline
{
private:
    /// Number of frames in the animation
    int mNumFrames = 300;

    /// Frame rate in frames per second
    int mFrameRate = 30;

    /// Current animation time in seconds
    double mCurrentTime = 0;

    /// List of all animation channels
    std::vector<AnimChannel *> mChannels;

public:
    Timeline();

    Timeline(const Timeline &) = delete;
    void operator=(const Timeline &) = delete;

    int GetNumFrames() const {return mNumFrames;}
    void SetNumFrames(int numFrames) {mNumFrames = numFrames;}

    int GetFrameRate() const {return mFrameRate;}
    void SetFrameRate(int frameRate) {mFrameRate = frameRate;}

    double GetCurrentTime() const {return mCurrentTime;}
    void SetCurrentTime(double currentTime);

    double GetDuration() const { return static_cast<double>(mNumFrames) / mFrameRate; }
    int GetCurrentFrame() const { return static_cast<int>(mCurrentTime * mFrameRate); }

    void AddChannel(AnimChannel *channel);
};

#endif //CANADIANEXPERIENCE_TIMELINE_H
