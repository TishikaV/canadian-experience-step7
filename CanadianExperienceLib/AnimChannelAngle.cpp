/**
 * @file AnimChannelAngle.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "AnimChannelAngle.h"

/**
 * Set a keyframe from the current angle value.
 * @param angle Angle to save
 */
void AnimChannelAngle::SetKeyframe(double angle)
{
    InsertKeyframe(std::make_shared<KeyframeAngle>(this, angle));
}

/**
 * Compute an angle that is an interpolation between two keyframes.
 * @param t Tween value
 */
void AnimChannelAngle::Tween(double t)
{
    mAngle = mAngleKeyframe1->GetAngle() * (1 - t) +
            mAngleKeyframe2->GetAngle() * t;
}
