/**
 * @file AnimChannel.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "AnimChannel.h"
#include "Timeline.h"

using namespace std;

/**
 * Determine how we should insert a keyframe into our keyframe list.
 * @param keyframe The keyframe to insert
 */
void AnimChannel::InsertKeyframe(shared_ptr<Keyframe> keyframe)
{
    int currFrame = mTimeline->GetCurrentFrame();
    keyframe->SetFrame(currFrame);

    enum { Append, Replace, Insert } action;

    if (mKeyframe1 < 0)
    {
        action = mKeyframe2 >= 0 ? Insert : Append;
    }
    else if (mKeyframe2 < 0)
    {
        action = mKeyframes[mKeyframe1]->GetFrame() == currFrame ? Replace : Append;
    }
    else if (mKeyframes[mKeyframe1]->GetFrame() == currFrame)
    {
        action = Replace;
    }
    else
    {
        action = Insert;
    }

    switch (action)
    {
    case Append:
        mKeyframes.push_back(keyframe);
        mKeyframe1 = static_cast<int>(mKeyframes.size()) - 1;
        mKeyframe2 = -1;
        break;

    case Replace:
        mKeyframes[mKeyframe1] = keyframe;
        break;

    case Insert:
        if (mKeyframe1 < 0)
        {
            mKeyframes.insert(mKeyframes.begin(), keyframe);
            mKeyframe1 = 0;
            mKeyframe2 = mKeyframes.size() > 1 ? 1 : -1;
        }
        else
        {
            auto insertAt = mKeyframe2 >= 0 ? mKeyframe2 : static_cast<int>(mKeyframes.size());
            mKeyframes.insert(mKeyframes.begin() + insertAt, keyframe);
            mKeyframe1 = insertAt;
            mKeyframe2 = mKeyframe1 + 1 < static_cast<int>(mKeyframes.size()) ? mKeyframe1 + 1 : -1;
        }
        break;
    }
}

/**
 * Is the channel valid, meaning has keyframes?
 * @return true if the channel is valid
 */
bool AnimChannel::IsValid()
{
    return mKeyframe1 >= 0 || mKeyframe2 >= 0;
}

/**
 * Ensure the keyframe indices are valid for the current time.
 * @param currFrame The frame we are on.
 */
void AnimChannel::SetFrame(int currFrame)
{
    while (mKeyframe2 >= 0 && mKeyframes[mKeyframe2]->GetFrame() <= currFrame)
    {
        mKeyframe1 = mKeyframe2;
        mKeyframe2++;
        if (mKeyframe2 >= static_cast<int>(mKeyframes.size()))
        {
            mKeyframe2 = -1;
        }
    }

    while (mKeyframe1 >= 0 && mKeyframes[mKeyframe1]->GetFrame() > currFrame)
    {
        mKeyframe2 = mKeyframe1;
        mKeyframe1--;
    }

    if (mKeyframe1 >= 0 && mKeyframe2 >= 0)
    {
        mKeyframes[mKeyframe1]->UseAs1();
        mKeyframes[mKeyframe2]->UseAs2();

        double frameRate = GetTimeline()->GetFrameRate();
        double time1 = mKeyframes[mKeyframe1]->GetFrame() / frameRate;
        double time2 = mKeyframes[mKeyframe2]->GetFrame() / frameRate;
        double t = (GetTimeline()->GetCurrentTime() - time1) / (time2 - time1);
        Tween(t);
    }
    else if (mKeyframe1 >= 0)
    {
        mKeyframes[mKeyframe1]->UseOnly();
    }
    else if (mKeyframe2 >= 0)
    {
        mKeyframes[mKeyframe2]->UseOnly();
    }
}

/**
 * Delete a keyframe at the current frame if present.
 */
void AnimChannel::DeleteKeyframe()
{
    if (mKeyframe1 < 0 || mKeyframe1 >= static_cast<int>(mKeyframes.size()))
    {
        return;
    }

    auto currFrame = mTimeline->GetCurrentFrame();
    if (mKeyframes[mKeyframe1]->GetFrame() != currFrame)
    {
        return;
    }

    mKeyframes.erase(mKeyframes.begin() + mKeyframe1);

    if (mKeyframe2 < 0)
    {
        mKeyframe1--;
        mKeyframe2 = -1;
    }
    else
    {
        mKeyframe1--;
        mKeyframe2--;
    }
}
