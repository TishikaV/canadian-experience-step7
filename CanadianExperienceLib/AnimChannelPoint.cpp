/**
 * @file AnimChannelPoint.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "AnimChannelPoint.h"

/**
 * Set a keyframe from the current point value.
 * @param point Point to save
 */
void AnimChannelPoint::SetKeyframe(wxPoint point)
{
    InsertKeyframe(std::make_shared<KeyframePoint>(this, point));
}

/**
 * Compute a point that is an interpolation between two keyframes.
 * @param t Tween value
 */
void AnimChannelPoint::Tween(double t)
{
    auto a = mPointKeyframe1->GetPoint();
    auto b = mPointKeyframe2->GetPoint();
    mPoint = wxPoint(int(a.x + t * (b.x - a.x)),
            int(a.y + t * (b.y - a.y)));
}
