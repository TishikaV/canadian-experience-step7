/**
 * @file Drawable.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "Drawable.h"
#include "Actor.h"
#include "Timeline.h"

using namespace std;

/**
 * Constructor
 * @param name The drawable name
 */
Drawable::Drawable(const std::wstring& name) : mName(name)
{
}

/**
 * Add a child drawable to this drawable
 * @param child The child to add
 */
void Drawable::AddChild(const shared_ptr<Drawable>& child)
{
    mChildren.push_back(child);
    child->mParent = this;
    child->SetActor(mActor);
}

/**
 * Place this drawable relative to its parent
 *
 * This works hierarchically from top item down.
 * @param offset Parent offset
 * @param rotate Parent rotation
 */
void Drawable::Place(wxPoint offset, double rotate)
{
    mPlacedPosition = offset + RotatePoint(mPosition, rotate);
    mPlacedRotation = rotate + mRotation;

    for (auto& child : mChildren)
    {
        child->Place(mPlacedPosition, mPlacedRotation);
    }
}

/**
 * Rotate a point by a given angle.
 * @param point The point to rotate
 * @param angle An angle in radians
 * @return Rotated point
 */
wxPoint Drawable::RotatePoint(wxPoint point, double angle)
{
    auto x = point.x * cos(angle) + point.y * sin(angle);
    auto y = -point.x * sin(angle) + point.y * cos(angle);
    return wxPoint((int)round(x), (int)round(y));
}

/**
 * Move this drawable some amount
 * @param delta The amount to move
 */
void Drawable::Move(wxPoint delta)
{
    if (mParent != nullptr)
    {
        mPosition = mPosition + RotatePoint(delta, -mParent->mPlacedRotation);
    }
    else
    {
        mPosition = mPosition + delta;
    }
}

/**
 * Set the actor using this drawable
 * @param actor Actor using this drawable
 */
void Drawable::SetActor(Actor* actor)
{
    mActor = actor;
    if (actor != nullptr)
    {
        mChannel.SetName(actor->GetName() + L":" + mName);
    }

    for (auto& child : mChildren)
    {
        child->SetActor(actor);
    }
}

/**
 * Add the channels for this drawable to a timeline
 * @param timeline The timeline class.
 */
void Drawable::SetTimeline(Timeline *timeline)
{
    timeline->AddChannel(&mChannel);

    for (auto& child : mChildren)
    {
        child->SetTimeline(timeline);
    }
}

/**
 * Set a keyframe based on the current position.
 */
void Drawable::SetKeyframe()
{
    mChannel.SetKeyframe(mRotation);
}

/**
 * Get a keyframe update from the animation system.
 */
void Drawable::GetKeyframe()
{
    if (mChannel.IsValid())
    {
        mRotation = mChannel.GetAngle();
    }
}

/**
 * Delete the current keyframe if present.
 */
void Drawable::DeleteKeyframe()
{
    mChannel.DeleteKeyframe();
}
